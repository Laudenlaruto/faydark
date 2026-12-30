#!/usr/bin/env python3
"""Run decomp-permuter on one C++ function that almost matches.

    tools/permute.py src/main/resource.cpp cdProcess__Fv [-j 8] [--stop-on-zero]

decomp-permuter randomly rewrites a function (temporaries, statement order,
declaration order, ...) and keeps variants that compile closer to the target.
It parses C, not C++, so the setup works around that:
  * the permuted file holds only the function, plus `PERM_PRETEND` typedefs so
    the parser knows the type names (they are removed before compiling);
  * compile.sh prepends the real C++ header(s) and compiles with ee-gcc 2.96 as C++;
  * the target is the function's retail asm, assembled on its own.
Results land in build/permute/<function>/output-*/ (best first); copy the
winning source back by hand and confirm with tools/match.py.

Start `tools/ee-cc-daemon start` first: compiles are ~35% faster.
"""

from __future__ import annotations

import argparse
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402

BIN = ROOT / "tools" / "binutils" / "bin" / "mips64r5900el-ps2-elf-"
PERMUTER = ROOT / "tools" / "ext" / "decomp-permuter" / "permuter.py"
from eecc import AS, DEFAULT_CFLAGS, GCC, file_flags  # noqa: E402
from permute_cxx import to_c  # noqa: E402
CFLAGS = os.environ.get("EE_CFLAGS", DEFAULT_CFLAGS)


def compile_setup(src: Path):
    """(gcc, assembler, flags, assembler flags) for one source file, as tools/eecc.py builds it: the global
    flags plus config/cflags.txt's (the Sony SDK's ee-gcc 2.9 at -G0, the engine's -mcheck-zero-division...).
    --source-path is left out (it only names the file as the original build did); relative -I/-include
    paths are made absolute, since the permuter compiles elsewhere."""
    flags = shlex.split(CFLAGS) + file_flags(src)
    compilers = [f.split("=", 1)[1] for f in flags if f.startswith("--compiler=")]
    assemblers = [f.split("=", 1)[1] for f in flags if f.startswith("--assembler=")] or compilers[-1:]
    flags = [f for f in flags if not f.startswith(("--compiler=", "--assembler=", "--source-path=", "--externs-behind"))]
    gcc = ROOT / "tools" / "compilers" / compilers[-1] / "bin" / "ee-gcc" if compilers else GCC
    assembler = ROOT / "tools" / "compilers" / assemblers[-1] / "ee" / "bin" / "as" if assemblers else AS
    out, absolute = [], False
    for f in flags:
        if absolute and not Path(f).is_absolute():
            f, absolute = str(ROOT / f), False
        elif f == "-include":
            absolute = True
        elif f.startswith("-I") and not Path(f[2:]).is_absolute():
            f = "-I" + str(ROOT / f[2:])
        out.append(f)
    gs = [f for f in out if re.fullmatch(r"-G\d+", f)]
    asflags = f"-G {gs[-1][2:]}" if gs and gs[-1] != "-G8" else ""
    asflags = " ".join([asflags] * bool(asflags) + [o for f in out if f.startswith("-Wa,") for o in f[4:].split(",")])
    out = [f for f in out if not f.startswith("-Wa,")]
    return gcc, assembler, out, asflags


# operator methods by the C name they get while permuting (tools/permute_cxx.py turns them back)
OPERATORS = {"()": "call", "[]": "index", "==": "eq", "!=": "ne", "+=": "addset", "-=": "subset", "*=": "mulset",
             "/=": "divset", "<=": "le", ">=": "ge", "+": "add", "-": "sub", "*": "mul", "/": "div", "=": "set",
             "<": "lt", ">": "gt"}


def param_key(params: str) -> list[str]:
    """Parameter types without names, `const` or spaces (`const VIVect3 &p` -> `VIVect3&`), to tell overloads apart."""
    params = params.strip()
    if params in ("", "void"):
        return []
    out = []
    for p in re.split(r",(?![^()]*\))", params):
        p = re.sub(r"=.*", "", p).replace("const", " ")
        arrays = p.count("[")  # arrays are pointers
        words = re.findall(r"[A-Za-z_][\w:]*|[*&]", re.sub(r"\[[^\]]*\]", "", p))
        if len(words) > 1 and re.match(r"[A-Za-z_]", words[-1]) and words[-1] not in BUILTIN_TYPE_WORDS:
            words = words[:-1]  # the parameter's name
        out.append("".join(words) + "*" * arrays)
    return out


BUILTIN_TYPE_WORDS = {"int", "char", "short", "long", "float", "double", "unsigned", "signed", "void", "bool"}


def extract_function(src: str, name: str, args=None) -> str:
    """Source text of the definition of `name` (plain or Class::method); among overloads, the one whose
    parameter types are `args` (the demangled ones)."""
    # only a return type may precede the name (not `if (!name(...)) {` at a call site)
    found = list(re.finditer(rf"^[\w:*&<> \t]*\b{re.escape(name)}\s*\(([^;{{]*)\)\s*(?:const\s*)?\{{", src, re.M))
    if not found:
        raise SystemExit(f"could not find the definition of {name}")
    m = found[0]

    def params(f):  # up to the `)` that closes the list, not a base's in `X::X(...) : Base(...)`
        i = src.index("(", f.start() + f.group(0).index(name) + len(name))
        depth = 0
        for j in range(i, f.end()):
            depth += {"(": 1, ")": -1}.get(src[j], 0)
            if depth == 0:
                return src[i + 1:j]
        return f.group(1)

    if len(found) > 1 and args is not None:
        want = param_key(", ".join(args))
        same = [f for f in found if param_key(params(f)) == want] or \
            [f for f in found if len(param_key(params(f))) == len(want)]
        if not same:
            raise SystemExit(f"no definition of {name} takes ({', '.join(args)})")
        m = same[0]
    i = m.end()
    depth = 1
    while depth:
        c = src[i]
        depth += c == "{"
        depth -= c == "}"
        i += 1
    return src[m.start():i]


def find_asm(sym: str):
    for f in sorted((ROOT / "asm").rglob("*.s")):
        text = f.read_text(errors="replace")
        m = re.search(rf"^glabel {re.escape(sym)}\n.*?^endlabel {re.escape(sym)}\n", text, re.M | re.S)
        if m:
            return m.group(0)
    raise SystemExit(f"{sym} not found in asm/ (already decompiled into the build?)")


def top_level_includes(text: str) -> list[str]:
    """The `#include "..."` names outside braces: one inside a struct body is part of the struct
    (libmpeg.c's mpeg_struct.inc, the members two structs share), not a header."""
    text = re.sub(r"/\*.*?\*/", "", re.sub(r"//[^\n]*", "", text), flags=re.S)
    out, depth = [], 0
    for line in text.splitlines():
        m = re.match(r'\s*#\s*include\s+"([^"]+)"', line)
        if m:
            if depth == 0:
                out.append(m.group(1))
        elif not line.lstrip().startswith("#"):
            depth += line.count("{") - line.count("}")
    return out


def inline_nested_includes(text: str, base: Path) -> str:
    """The text of each `#include "..."` inside braces in place of the line (the struct members
    libmpeg.c's mpeg_struct.inc holds): the file's own declarations drop preprocessor lines."""
    out, depth = [], 0
    for line in text.splitlines():
        m = re.match(r'\s*#\s*include\s+"([^"]+)"', line)
        if m and depth > 0 and (base / m.group(1)).exists():
            out.append((base / m.group(1)).read_text())
            continue
        if not line.lstrip().startswith("#"):
            depth += line.count("{") - line.count("}")
        out.append(line)
    return "\n".join(out) + "\n"


def local_headers(text: str, base: Path, seen=None) -> list:
    """Every `#include "..."` header, recursively, each after the headers it includes."""
    seen = set() if seen is None else seen
    out = []
    for name in top_level_includes(text):
        h = (base / name).resolve()
        if h in seen or not h.exists():
            continue
        seen.add(h)
        out += local_headers(h.read_text(), h.parent, seen) + [h]
    return out


def file_scope_declarations(src: str, inline_bodies: bool = False) -> str:
    """The source file's own top-level declarations (prototypes, externs, types
    declared next to the functions that use them), without function bodies.

    inline_bodies: keep the whole definition of inline (and static inline)
    functions, which later functions inline: for the real compile, where a
    prototype alone would turn them into calls. Off for the permuter's C parser.
    Preprocessor directives are dropped, multi-line macros included; with
    inline_bodies the file's #define/#undef lines come first (a function body
    uses them: libcdvd.c's UNCACHED), the parser does not need them."""
    src = re.sub(r"//[^\n]*", "", src)
    src = re.sub(r"/\*.*?\*/", "", src, flags=re.S)
    macros = re.findall(r"(?m)^[ \t]*#[ \t]*(?:define|undef)\b(?:[^\n]*\\\n)*[^\n]*$", src) if inline_bodies else []
    src = re.sub(r"(?m)^[ \t]*#(?:[^\n]*\\\n)*[^\n]*$", "", src)
    src = re.sub(r'extern\s+"C"\s*\{|namespace\s+\w+\s*\{', "", src)  # wrappers: keep their contents
    out, stmt, depth = [], "", 0
    for ch in src:
        stmt += ch
        if ch == "{":
            depth += 1
        elif ch == "}" and depth == 0:
            stmt = stmt[:-1]  # the close of a wrapper whose `{` was removed above (`extern "C" { ... }`)
        elif ch == "}":
            depth -= 1
            # a type definition has no parameter list before its `{` (a function
            # returning `struct X *` does)
            if depth == 0 and "(" in stmt[:stmt.index("{")]:
                # end of a function body: keep a prototype of a plain function (later
                # functions may call it); a class method's is already in its class
                head = stmt[:stmt.index("{")].strip()
                m = re.search(r"([\w:~]+)\s*\([^()]*\)\s*$", head)
                if inline_bodies and re.match(r"(static\s+)?inline\b", head):
                    out.append(stmt.strip())
                # a method's name has `::` (`f(item::description *)` is a plain function); the name is the one
                # before the first `(`, not a base class in `X::X() : Base(...)`
                elif (m and (name := re.match(r"[^(]*?([\w:~]+)\s*\(", head)) and "::" not in name.group(1)
                      and "operator" not in head
                      and not head.startswith(("if", "for", "while", "switch"))):
                    # default arguments belong to one declaration only
                    out.append(re.sub(r"\s*=\s*[^,()]+(?=[,)])", "", head) + ";")
                stmt = ""
            depth = max(depth, 0)
        elif ch == ";" and depth == 0:
            if stmt.strip() and stmt.strip() != ";":
                out.append(stmt.strip())
            stmt = ""
    return "\n".join(macros + out) + "\n"


def refs_to_pointers(text: str) -> str:
    """C++ references (`CCompress &c`, `const Point3 &`) as pointers: the C parser only needs the types."""
    return re.sub(r"(?<=[\w>])\s*&(?!&)(?=\s*(?:\w|[,)]))", " *", text)


def c_declarations(headers) -> str:
    """A C-parsable approximation of C++ headers, for PERM_PRETEND only:
    keeps structs, globals and prototypes so the permuter knows every type;
    drops extern "C" wrappers, inline function bodies, macros and class methods."""
    out = []
    for h in headers:
        text = h.read_text()
        text = re.sub(r"//[^\n]*", "", text)
        text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
        lines = text.splitlines()
        i = 0
        depth_class = 0  # nested structs inside classes are fine in C (they're hoisted)
        while i < len(lines):
            line = lines[i]
            st = line.strip()
            i += 1
            if (not st or st.startswith("#") or st == 'extern "C" {' or re.match(r"namespace\s+\w+\s*\{", st)
                    or (st == "}" and not depth_class)):
                # macros (incl. multi-line) are skipped
                while line.rstrip().endswith("\\") and i < len(lines):
                    line = lines[i]
                    i += 1
                continue
            if st.startswith("inline "):
                # skip the whole body: stop once braces have opened and balanced
                opened = "{" in line
                depth = line.count("{") - line.count("}")
                while (not opened or depth > 0) and i < len(lines):
                    line = lines[i]
                    i += 1
                    opened = opened or "{" in line
                    depth += line.count("{") - line.count("}")
                continue
            m = re.match(r"(class|struct)\s+(\w+)\s*(?::[^{]*)?\{", st)  # bases are dropped
            if m and st.count("{") == st.count("}"):
                out.append(f"struct {m.group(2)};")  # a one-line class (`class X : public Y {};`)
                continue
            if m:
                depth_class += 1
                out.append(f"struct {m.group(2)} {{")
                continue
            # an anonymous struct or union member (`struct { ... } pages[3];`): its `}` closes it, not the class
            a = re.match(r"(struct|union)\s*\{\s*$", st)
            if a and depth_class:
                depth_class += 1
                out.append(f"{a.group(1)} {{")
                continue
            if depth_class:
                if st.startswith("}") and st.endswith(";"):  # `};` or `} member[16];`
                    depth_class -= 1
                    out.append(st)
                elif st.endswith(":"):
                    pass  # access specifiers
                elif "(" in st:
                    # a method: drop it (with its continuation lines), and its body if it has one here
                    parens = st.count("(") - st.count(")")
                    while parens > 0 and i < len(lines):
                        st += " " + lines[i].strip()
                        parens += lines[i].count("(") - lines[i].count(")")
                        i += 1
                    nxt = lines[i].strip() if i < len(lines) else ""
                    if st.count("}") > st.count("{"):
                        # the class ends on the method's line (`Point3(...) { ... }};`)
                        depth_class -= 1
                        out.append("};")
                    elif "{" in st or nxt.startswith("{"):
                        depth = st.count("{") - st.count("}")
                        opened = "{" in st
                        while (not opened or depth > 0) and i < len(lines):
                            line = lines[i]
                            i += 1
                            opened = opened or "{" in line
                            depth += line.count("{") - line.count("}")
                        if depth < 0:  # ... or on the last line of its body
                            depth_class -= 1
                            out.append("};")
                else:
                    out.append(st)
                continue
            if re.match(r"[^;{]*\boperator\b", st) and "(" in st:
                # `VIVect3 operator*(const VIVect3 &, ...)`: drop it with its continuation lines and body
                parens = st.count("(") - st.count(")")
                while parens > 0 and i < len(lines):
                    st += " " + lines[i].strip()
                    parens += lines[i].count("(") - lines[i].count(")")
                    i += 1
                nxt = lines[i].strip() if i < len(lines) else ""
                if "{" in st or nxt.startswith("{"):
                    depth, opened = st.count("{") - st.count("}"), "{" in st
                    while (not opened or depth > 0) and i < len(lines):
                        opened = opened or "{" in lines[i]
                        depth += lines[i].count("{") - lines[i].count("}")
                        i += 1
                continue
            out.append(st)
    text = "\n".join(out)
    text = re.sub(r"\bclass\s+(\w+)\s*;", r"struct \1;", text)  # forward declarations
    text = text.replace("::", "__QQ__")  # qualified names, as in the function body (typedef'd in PERM_PRETEND)
    text = re.sub(r'extern\s+"C"\s+', "", text)  # one-line extern "C" declarations
    text = re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)", "", text)  # GCC attributes: real compile keeps them
    text = refs_to_pointers(text)
    text = re.sub(r"\bbool\b", "int", text)
    text = re.sub(r"\(\s*\)", "(void)", text)
    text = re.sub(r",\s*int\)", ", int _unused)", text)  # unnamed trailing params are fine in C too
    return text


def file_scope_variables(decls: str) -> set:
    """Names declared as variables outside any struct (`extern PadInfo pad;`, `int x[4];`)."""
    found, depth = set(), 0
    for line in decls.splitlines():
        if (depth == 0 and "(" not in line and not line.lstrip().startswith("typedef")
                and not re.match(r"\s*(?:struct|union|enum|class)\s+\w+\s*;", line)):  # `struct Point3;`
            m = re.match(r"\s*(?:extern\s+|static\s+|const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+|union\s+)*"
                         r"\w+[\s*]+(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;", line)
            if m:
                found.add(m.group(1))
        depth += line.count("{") - line.count("}")
    return found


def used_macros(func: str, texts) -> str:
    """The #define lines (from the .cpp and its headers) of the macros the function uses, and of the
    macros those use: placed before PERM_PRETEND, the permuter's cpp pass expands them for the C parser
    (`MSG_WRITE(signed char, 0)`, statement macros like GET_DATA_FOR_LIST)."""
    defs = {}
    for text in texts:
        for m in re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)(?:[^\n]*\\\n)*[^\n]*$", text):
            if not re.search(r"::|\b(?:static_cast|reinterpret_cast|template|new|delete)\b", m.group(0)):  # C++ in C
                defs.setdefault(m.group(1), m.group(0).strip())
    want, todo = [], [func]
    while todo:
        text = todo.pop()
        for name in re.findall(r"\b[A-Za-z_]\w*\b", text):
            if name in defs and name not in want and not name.endswith("_H"):
                want.append(name)
                todo.append(defs[name].split(None, 2)[-1])
    return "".join(defs[n] + "\n" for n in reversed(want))


def type_names(headers):
    names = set()
    for h in headers:
        for m in re.finditer(r"^\s*(?:struct|class|union)\s+(\w+)", h.read_text(), re.M):
            names.add(m.group(1))
    return sorted(names)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src", type=Path)
    ap.add_argument("symbol", help="mangled name, e.g. cdProcess__Fv")
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("--setup-only", action="store_true")
    ap.add_argument("--stop-on-zero", action="store_true")
    args = ap.parse_args()

    src_path = args.src.resolve()
    src = src_path.read_text()
    d = demangle(args.symbol)
    fn_name = d.name if d.kind != "c" else args.symbol
    hints = ROOT / "src" / "perm" / f"{re.sub(r'[^\w.]', '_', args.symbol)[:120]}.cpp"
    if hints.exists():  # the draft with PERM_ macros around the spots to search (src/perm/README.md)
        func = re.sub(r"^\s*//[^\n]*\n", "", hints.read_text(), flags=re.M).strip() + "\n"
        print(f"using PERM_ hints from {hints.relative_to(ROOT)}")
    else:
        func = extract_function(src, f"{d.cls}::{fn_name}" if d.cls else fn_name, getattr(d, "args", None))
    headers = local_headers(src, src_path.parent)

    out = ROOT / "build" / "permute" / args.symbol
    out.mkdir(parents=True, exist_ok=True)
    # declarations made in the .cpp itself, for PERM_PRETEND (the real compile has the whole file's prelude)
    # the .cpp's own declarations: prototypes for the C parser, inline bodies for the real compile
    own = inline_nested_includes(src, src_path.parent)
    (out / "file_decls_c.h").write_text(refs_to_pointers(file_scope_declarations(own)))
    (out / "file_decls.h").write_text(file_scope_declarations(own, inline_bodies=True))
    headers = headers + [out / "file_decls_c.h"]

    # C has no `X::y`: spell qualified names X__QQ__y for the parser; compile.sh
    # turns them back into `::` before compiling as C++.
    func = to_c(func)  # constructors, destructors, placement new (tools/permute_cxx.py)
    # a const method: C has no `) const`; compile.sh has permute_cxx.py put it back
    head_end = func.find("{")
    const_method = head_end > 0 and re.search(r"\)\s*const\s*$", func[:head_end]) is not None
    if const_method:
        func = re.sub(r"\)\s*const\s*$", ")\n", func[:head_end]) + func[head_end:]
    quals = sorted(set(re.findall(r"\b(\w+)::\w+", func)))
    # an operator method (`VIPlane::operator()`) gets a C name while permuting: __perm_op_call__ (permute_cxx.py)
    for sym, code in OPERATORS.items():
        func = re.sub(rf"\b(\w+)::operator\s*{re.escape(sym)}\s*(?=\()", rf"\1::__perm_op_{code}__", func, count=1)
        if fn_name == f"operator{sym}":
            fn_name = f"__perm_op_{code}__"
    func = re.sub(r"\b(\w+)::(?=\w)", r"\1__QQ__", func)  # `SkillTree::Node::Props` too
    names = type_names(headers)
    decls = c_declarations(headers)
    # a struct and a variable of the same name (`struct pad pad[4]`) are fine in C++; for the parser the
    # name stays the variable's
    # (`extern PadInfo pad;` and `struct pad` as well)
    clash = set(re.findall(r"\bstruct\s+(\w+)\s+\1\b", decls)) | (file_scope_variables(decls) & set(names))
    for t in clash:  # its uses as a type (`pad *p` in a prototype or the function) say `struct`
        as_type = rf"(?<![\w.>])(?<!struct )\b{re.escape(t)}\b(?=\s*\*|\s+[A-Za-z_])"
        decls = re.sub(as_type, f"struct {t}", decls)
        func = re.sub(as_type, f"struct {t}", func)
    typedefs = " ".join(f"typedef struct {t} {t};" for t in names if t not in clash) + " typedef int bool;"
    # C++ in the function the parser can't read; tools/permute_cxx.py turns it back:
    #   `T &x` (parameters)  -> `T__PERMREF x`, a typedef of T (member access stays `.`)
    #   `T x(args);`         -> `T x = __perm_ctor__(args);` (a constructor call: ListSafeIterator it(&list, 0))
    brace = func.find("{") if "{" in func else len(func)
    head, body = func[:brace], func[brace:]
    ref = r"\b(\w+)\s*&(?!&)\s*(?=\w)"
    refs = sorted(set(re.findall(ref, head)))
    head = re.sub(ref, r"\1__PERMREF ", head)
    if names:
        tn = "|".join(re.escape(t) for t in sorted(names, key=len, reverse=True))
        kw = r"(?!(?:for|if|while|switch|return|sizeof|do|else|case)\b)"
        body = re.sub(rf"(?<=[;{{}}(\s])((?:{tn})\s+{kw}\w+)\s*\((?!\s*\))", r"\1 = __perm_ctor__(", body)
        #   `T(args)` (a temporary) -> `__perm_tmp__T(args)`, declared `struct T __perm_tmp__T();`
        body = re.sub(rf"(?<![\w.>:~])(?<!struct )(?<!new )\b({tn})(?=\s*\()", r"__perm_tmp__\1", body)
    temps = sorted(set(re.findall(r"\b__perm_tmp__(\w+)", body)))
    #   `delete p;`          -> `__perm_delete__(p);`
    body = re.sub(r"\bdelete\s+(?!\[)([^;]+);", r"__perm_delete__(\1);", body)
    #   `for (int i = 0; ...)` -> `int i;` at the top of the body and `for (i = 0; ...)`: the permuter's
    #   randomizer fails on declarations in a for (DeclList), and the compiled code is the same
    loop_vars = re.findall(r"\bfor\s*\(\s*((?:unsigned\s+|signed\s+|const\s+)*\w+(?:\s*\*+\s*|\s+))(\w+)\s*=", body)
    types: dict[str, set[str]] = {}
    for t, v in loop_vars:
        types.setdefault(v, set()).add(re.sub(r"\s+", " ", t).strip())
    hoist = {v: next(iter(ts)) for v, ts in types.items() if len(ts) == 1}
    if hoist and body.startswith("{"):
        body = re.sub(r"\bfor\s*\(\s*(?:unsigned\s+|signed\s+|const\s+)*\w+(?:\s*\*+\s*|\s+)(\w+)\s*=",
                      lambda m: f"for ({m.group(1)} =" if m.group(1) in hoist else m.group(0), body)
        decls_top = "".join(f"\n    {t}{'' if t.endswith('*') else ' '}{v};" for v, t in hoist.items())
        body = "{" + decls_top + body[1:]
    #   `typeid(T)` (a type) -> `__perm_typeid__((T *)0)`; `typeid(*o)` is already an expression
    body = re.sub(r"\btypeid\s*\(\s*(\w+)\s*\)",
                  lambda m: f"__perm_typeid__(({m.group(1)} *)0)" if m.group(1) in names else m.group(0), body)
    func = head + body
    ref_typedefs = "".join(
        f" typedef struct {t.split('__QQ__')[-1]} {t}__PERMREF;" if t.split("__QQ__")[-1] in names
        else f" typedef {t} {t}__PERMREF;" for t in refs)
    # qualified type names used by the function, and by the declarations (`item::description` in item.h)
    pairs = {(q, t) for q in quals for t in names} | set(re.findall(r"\b(\w+)__QQ__(\w+)", decls))
    typedefs += "".join(f" typedef struct {t} {q}__QQ__{t};" for q, t in sorted(pairs) if t in names and q != t)  # X::X is the constructor
    deep = {n for n in re.findall(r"\b\w+?__QQ__\w+__QQ__\w+\b", func) if n.split("__QQ__")[-1] in names}
    typedefs += "".join(f" typedef struct {n.split('__QQ__')[-1]} {n};" for n in sorted(deep))  # SkillTree::Node::Props
    # structs defined inside the function, used by bare name as C++ allows (the parser only)
    typedefs += "".join(f" typedef struct {t} {t};" for t in sorted(set(re.findall(r"\bstruct\s+(\w+)\s*\{", func)) - set(names)))
    ref_typedefs += "".join(f" struct {t} __perm_tmp__{t}();" for t in temps)
    decls = decls.replace(",", "(,)")  # commas must be escaped inside PERM macros
    macros = used_macros(func, [src] + [h.read_text() for h in headers])
    (out / "base.c").write_text(f"{macros}PERM_PRETEND({typedefs}\n{decls}\n{ref_typedefs})\n\n{func}\n")
    c_name = re.match(r"\s*void\s+(\w+)\s*\(|", func).group(1) or (f"{d.cls}__QQ__{fn_name}" if d.cls else fn_name)

    # the real compile only needs the file's own includes (they include the rest)
    direct = [(src_path.parent / h).resolve() for h in top_level_includes(src)]
    prelude = "".join(f'#include "{h}"\n' for h in direct + [out / "file_decls.h"])
    (out / "prelude.h").write_text(prelude)
    gcc, assembler, flags, asflags = compile_setup(src_path)
    # C sources (the Sony SDK, newlib...) compile as C; -fpermissive is C++ only
    ext = "c" if src_path.suffix == ".c" else "cpp"
    if ext == "cpp":
        flags.append("-fpermissive")
    flags = " ".join(shlex.quote(f) for f in flags).replace("'", "'\\''")
    const_arg = f" --const {shlex.quote(f'{d.cls}::{d.name}')}" if const_method else ""
    (out / "compile.sh").write_text(f"""#!/bin/sh
# $1: permuted C source, $3: output object
set -e
# the compiler runs in a container that only sees the repo, so build there
mkdir -p {ROOT}/build/permute/tmp
base="$(mktemp {ROOT}/build/permute/tmp/c.XXXXXX)"
# failed compiles are common while permuting: always clean up
trap 'rm -f "$base" "$base.{ext}" "$base.{ext}.s" "$base.body" "$base.o"' EXIT
{sys.executable} {ROOT}/tools/permute_cxx.py{const_arg} < "$1" > "$base.body"
cat "{out}/prelude.h" "$base.body" > "$base.{ext}"
# Same compiler, flags and steps as tools/eecc.py (the build; config/cflags.txt for this file): -S,
# trunc.w.s -> cvt.w.s (the R5900's CVT.W.S truncates; retail uses it), then the toolchain's ee-as.
# -fpermissive (C++): the permuter writes C, which C++ is stricter about (void* conversions)
# -DNONMATCHING: drafts are, and so are the class declarations they need (guarded in the headers too)
# `typeid(T)` makes GCC emit T's type-info function next to the candidate: its section is cut from the .s
{ROOT}/tools/ee-run sh -c '"$0" {flags} -DNONMATCHING -w -S "$1" -o "$1.s" && sed -i "s/^\\(\\s*\\)trunc\\.w\\.s/\\1cvt.w.s/; /^\\s*\\.section\\s*\\.gnu\\.linkonce\\.t\\.__tf/,/^\\s*\\.end\\s*__tf/d" "$1.s" && "$2" -EL -O2 -mabi=eabi {asflags} -o "$3" "$1.s"' \\
  "{gcc}" "$base.{ext}" "{assembler}" "$base.o"
mv "$base.o" "$3"
""")
    (out / "compile.sh").chmod(0o755)

    asm = find_asm(args.symbol)
    (out / "target.s").write_text(f""".include "macro.inc"
.set noat
.set noreorder
.section .text, "ax"
{asm}""")
    subprocess.check_call([f"{BIN}as", "-EL", "-march=r5900", "-mabi=eabi", "-G0", "-no-pad-sections",
                           f"-I{ROOT / 'include'}", "-o", str(out / "target.o"), str(out / "target.s")])

    (out / "settings.toml").write_text(f"""func_name = "{c_name}"
compiler_type = "gcc"
objdump_command = "{BIN}objdump -drz"
""")
    print(f"permuter directory: {out.relative_to(ROOT)}")
    if args.setup_only:
        return
    cmd = [sys.executable, str(PERMUTER), str(out), f"-j{args.j}", "--best-only"]
    if args.stop_on_zero:
        cmd.append("--stop-on-zero")
    subprocess.call(cmd, cwd=ROOT)


if __name__ == "__main__":
    main()
