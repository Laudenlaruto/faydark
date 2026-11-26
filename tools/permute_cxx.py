"""C++ the permuter's C parser can't read, spelled as C, and back.

    to_c(function)   one C++ function definition -> permuter C
    to_cpp(text)     permuter C -> C++ (compile.sh pipes every candidate through `main`)

  X::y                    X__QQ__y
  X::~X                   X__QQ____tilde__X
  new (p) T(args)         __perm_new__T(p, args)
  X::X(...) : a(1), B(p)  void X__QQ__X(...) { __perm_init__a(1); __perm_init__B(p); ...
                          (the permuter may move or edit the init calls; they go back to the
                          initializer list in the order they are found)
  ctor/dtor               get `void` (C needs a return type), dropped again
  T &x (parameters)       T__PERMREF x          (written by tools/permute.py, which knows the types)
  T x(args);              T x = __perm_ctor__(args);
  delete p;               __perm_delete__(p);
  typeid(T)               __perm_typeid__((T *)0)
"""

from __future__ import annotations

import re
import sys


def close_paren(text: str, i: int) -> int:
    """Index just past the parenthesis that closes the one at text[i]."""
    depth = 0
    for j in range(i, len(text)):
        depth += {"(": 1, ")": -1}.get(text[j], 0)
        if depth == 0:
            return j + 1
    raise ValueError("unbalanced parentheses")


def split_top(text: str) -> list[str]:
    """Split at commas outside parentheses."""
    out, depth, cur = [], 0, ""
    for c in text:
        depth += {"(": 1, ")": -1}.get(c, 0)
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
    return [s.strip() for s in out + [cur] if s.strip()]


def placement_new(func: str) -> str:
    out, i = [], 0
    for m in re.finditer(r"\bnew\s*\(", func):
        if m.start() < i:
            continue
        j = close_paren(func, m.end() - 1)
        place = func[m.end():j - 1]
        t = re.match(r"\s*(\w+)\s*\(\s*(\))?", func[j:])
        if not t:
            continue
        out.append(func[i:m.start()] + f"__perm_new__{t.group(1)}({place}" + (")" if t.group(2) else ", "))
        i = j + t.end()
    return "".join(out) + func[i:]


def ctor_to_c(func: str) -> str:
    m = re.match(r"(\s*)(\w+)::(~?)(\w+)\s*\(", func)
    if not m or m.group(2) != m.group(4):
        return func
    end = close_paren(func, m.end() - 1)
    brace = func.index("{", end)
    inits = ""
    rest = func[end:brace].strip()
    if rest.startswith(":"):
        for item in split_top(rest[1:]):
            name = re.match(r"(\w+)\s*\(", item)
            if not name:
                raise ValueError(f"unexpected initializer {item!r}")
            inits += f" __perm_init__{name.group(1)}{item[name.end() - 1:]};"
    name = f"{m.group(2)}::{'__tilde__' if m.group(3) else ''}{m.group(2)}"
    return f"{m.group(1)}void {name}{func[m.end() - 1:end]}\n{{{inits}{func[brace + 1:]}"


def to_c(func: str) -> str:
    return placement_new(ctor_to_c(func))


def ctor_to_cpp(text: str) -> str:
    out, i = [], 0
    for m in re.finditer(r"\bvoid\s+((\w+)::(~?)(\w+))\s*\(", text):
        if m.start() < i or m.group(2) != m.group(4):
            continue
        end = close_paren(text, m.end() - 1)
        brace = text.index("{", end)
        depth, j = 1, brace + 1
        while depth:
            depth += {"{": 1, "}": -1}.get(text[j], 0)
            j += 1
        body = text[brace + 1:j - 1]
        inits = []
        for init in list(re.finditer(r"\b__perm_init__(\w+)\s*\(", body)):
            inits.append(init)
        items, k, new_body = [], 0, ""
        for init in inits:
            close = close_paren(body, init.end() - 1)
            semi = re.match(r"\s*;", body[close:])
            items.append(f"{init.group(1)}{body[init.end() - 1:close]}")
            new_body += body[k:init.start()]
            k = close + (semi.end() if semi else 0)
        new_body += body[k:]
        init_list = f" : {', '.join(items)}" if items else ""
        out.append(text[i:m.start()] + f"{m.group(1)}{text[m.end() - 1:end]}{init_list}\n{{{new_body}}}")
        i = j
    return "".join(out) + text[i:]


def new_to_cpp(text: str) -> str:
    while m := re.search(r"\b__perm_new__(\w+)\(", text):
        end = close_paren(text, m.end() - 1)
        args = split_top(text[m.end():end - 1])
        text = text[:m.start()] + f"new ({args[0]}) {m.group(1)}({', '.join(args[1:])})" + text[end:]
    return text


def to_cpp(text: str) -> str:
    # tools/permute.py's spellings: reference parameters, constructor-call declarations
    text = re.sub(r"\b(\w+)__PERMREF\b", r"\1 &", text)
    text = re.sub(r"\b(\w+)\s*=\s*__perm_ctor__\s*\(", r"\1(", text)
    text = re.sub(r"\b__perm_tmp__(\w+)\s*\(", r"\1(", text)
    ops = {"call": "()", "index": "[]", "eq": "==", "ne": "!=", "addset": "+=", "subset": "-=", "mulset": "*=",
           "divset": "/=", "le": "<=", "ge": ">=", "add": "+", "sub": "-", "mul": "*", "div": "/", "set": "=", "lt": "<",
           "gt": ">"}  # tools/permute.py's OPERATORS
    text = re.sub(r"__perm_op_([a-z]+)__", lambda m: "operator" + ops[m.group(1)], text)
    text = re.sub(r"\b__perm_typeid__\s*\(\s*\(\s*(\w+)\s*\*\s*\)\s*0\s*\)", r"typeid(\1)", text)
    while m := re.search(r"\b__perm_delete__\s*\(", text):
        end = close_paren(text, m.end() - 1)
        text = text[:m.start()] + f"delete ({text[m.end():end - 1]})" + text[end:]
    text = new_to_cpp(text.replace("__QQ__", "::").replace("::__tilde__", "::~"))
    return ctor_to_cpp(text)


def restore_const(text: str, name: str) -> str:
    """`) const` back after the parameters of the definition of `name` (`VIPlane::Project`): tools/permute.py
    drops it for the C parser (`--const NAME` in the permuter's compile.sh)."""
    m = re.search(rf"{re.escape(name)}\s*\(", text)
    if not m:
        return text
    end = close_paren(text, m.end() - 1)
    return text[:end] + " const" + text[end:]


if __name__ == "__main__":
    out = to_cpp(sys.stdin.read())
    if len(sys.argv) == 3 and sys.argv[1] == "--const":
        out = restore_const(out, sys.argv[2])
    sys.stdout.write(out)
