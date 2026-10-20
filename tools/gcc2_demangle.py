"""Demangler for the GNU v2 (GCC 2.x / EE-GCC 2.9x) C++ name mangling scheme.

Modern c++filt no longer understands this scheme (libiberty dropped it in 2019),
so this is a small self-contained re-implementation covering what appears in
Champions of Norrath: methods, ctors/dtors, operators, templates, qualified
names, vtables, type_info, static members, thunks and global ctors/dtors.

    >>> demangle("Add__10VIMatrix44RC10VIMatrix44T1").pretty
    'VIMatrix44::Add(VIMatrix44 const &, VIMatrix44 const &)'
"""

from __future__ import annotations

import re
from dataclasses import dataclass, field
from typing import List, Optional

BUILTINS = {
    "v": "void", "c": "char", "s": "short", "i": "int", "l": "long",
    "x": "long long", "f": "float", "d": "double", "r": "long double",
    "b": "bool", "w": "wchar_t", "e": "...", "q": "__int128",
}

OPERATORS = {
    "nw": "new", "dl": "delete", "vn": "new []", "vd": "delete []",
    "as": "=", "eq": "==", "ne": "!=", "lt": "<", "gt": ">", "le": "<=",
    "ge": ">=", "pl": "+", "mi": "-", "ml": "*", "dv": "/", "md": "%",
    "apl": "+=", "ami": "-=", "aml": "*=", "adv": "/=", "amd": "%=",
    "aad": "&=", "aor": "|=", "aer": "^=", "als": "<<=", "ars": ">>=",
    "ad": "&", "or": "|", "er": "^", "ls": "<<", "rs": ">>", "nt": "!",
    "co": "~", "aa": "&&", "oo": "||", "pp": "++", "mm": "--", "vc": "[]",
    "cl": "()", "rf": "->", "rm": "->*", "cm": ",", "cn": "?:",
    "mx": ">?", "mn": "<?",
}


class DemangleError(Exception):
    pass


@dataclass
class Demangled:
    raw: str
    kind: str  # c, func, method, ctor, dtor, operator, vtable, typeinfo_fn, typeinfo, static_member, global_ctor, global_dtor, thunk
    pretty: str
    cls: Optional[str] = None
    name: Optional[str] = None
    args: List[str] = field(default_factory=list)
    const: bool = False

    @property
    def is_mangled(self) -> bool:
        return self.kind != "c"


class _P:
    def __init__(self, s: str, pos: int = 0):
        self.s = s
        self.i = pos
        self.typevec: List[str] = []
        self.tparams: List[str] = []

    def peek(self, n: int = 1) -> str:
        return self.s[self.i:self.i + n]

    def eof(self) -> bool:
        return self.i >= len(self.s)

    def take(self, n: int = 1) -> str:
        if self.i + n > len(self.s):
            raise DemangleError("unexpected end")
        r = self.s[self.i:self.i + n]
        self.i += n
        return r

    def number(self) -> int:
        m = re.match(r"\d+", self.s[self.i:])
        if not m:
            raise DemangleError(f"expected number at {self.i}")
        self.i += len(m.group())
        return int(m.group())

    def small_count(self) -> int:
        """Counts in Q/N/T are one digit, or `_<n>_` when larger than 9."""
        if self.peek() == "_":
            self.take()
            n = self.number()
            if self.peek() == "_":
                self.take()
            return n
        c = self.take()
        if not c.isdigit():
            raise DemangleError("expected digit")
        return int(c)

    # --- names -------------------------------------------------------------
    def simple_name(self) -> str:
        n = self.number()
        if n <= 0 or self.i + n > len(self.s):
            raise DemangleError("bad length")
        return self.take(n)

    def template_name(self) -> str:
        self.take()  # 't'
        base = self.simple_name()
        nparams = self.small_count() if self.peek() != "_" else self.small_count()
        params = [self.template_param() for _ in range(nparams)]
        return f"{base}<{', '.join(params)}>"

    def template_param(self) -> str:
        if self.peek() == "Z":
            self.take()
            return self.type()
        # Non-type parameter: a type followed by a value.
        ty = self.type()
        if ty == "bool":
            return "true" if self.take() == "1" else "false"
        if ty.endswith("*") or ty.endswith("&"):
            # pointer/reference to a symbol: <len><mangled symbol>
            return "&" + self.simple_name()
        neg = False
        if self.peek() == "m":
            self.take()
            neg = True
        m = re.match(r"(\d)(\d*)_", self.s[self.i:])
        if m and m.group(2):
            self.i += len(m.group())
            v = m.group(1) + m.group(2)
        else:
            v = self.take()
            if not v.isdigit():
                raise DemangleError("bad template value")
        return ("-" if neg else "") + v

    def class_name(self) -> str:
        c = self.peek()
        if c == "Q":
            self.take()
            n = self.small_count()
            parts = []
            for _ in range(n):
                # a component following a template component is prefixed by '_'
                if parts and self.peek() == "_" and self.s[self.i + 1:self.i + 2].isdigit():
                    self.take()
                parts.append(self.class_name())
            return "::".join(parts)
        if c == "t":
            return self.template_name()
        if c.isdigit():
            return self.simple_name()
        raise DemangleError(f"expected class at {self.i}")

    # --- types -------------------------------------------------------------
    def type(self) -> str:
        quals = []
        while self.peek() in ("C", "V", "u") and not self.eof():
            quals.append({"C": "const", "V": "volatile", "u": "restrict"}[self.take()])
        q = (" " + " ".join(quals)) if quals else ""
        c = self.peek()
        if c == "":
            raise DemangleError("unexpected end in type")
        if c == "P":
            self.take()
            return self._ptr(self.type(), "*") + q
        if c == "R":
            self.take()
            return self._ptr(self.type(), "&") + q
        if c == "A":
            self.take()
            dim = self.number()
            if self.take() != "_":
                raise DemangleError("bad array")
            return f"{self.type()} [{dim}]" + q
        if c == "F":
            self.take()
            args = self.arglist(stop="_")
            self.take()  # '_'
            ret = self.type()
            return f"{ret} (*)({', '.join(args)})" + q
        if c == "M":
            self.take()
            cls = self.class_name()
            cv = ""
            if self.peek() == "C":
                self.take()
                cv = " const"
            if self.peek() == "F":
                self.take()
                args = self.arglist(stop="_")
                self.take()
                ret = self.type()
                return f"{ret} ({cls}::*)({', '.join(args)}){cv}" + q
            return f"{self.type()} {cls}::*" + q
        if c == "O":
            self.take()
            cls = self.class_name()
            self.take()  # '_'
            return f"{self.type()} {cls}::*" + q
        if c == "U":
            self.take()
            return "unsigned " + self._builtin() + q
        if c == "S":
            self.take()
            return "signed " + self._builtin() + q
        if c == "G":
            self.take()
            return self.class_name() + q
        if c in BUILTINS:
            return self._builtin() + q
        if c == "T":
            self.take()
            idx = self.small_count()
            if idx >= len(self.typevec):
                raise DemangleError("bad T index")
            return self.typevec[idx] + q
        if c == "X":
            # template parameter reference inside a template function: X<index><level>
            self.take()
            idx = int(self.take())
            self.take()
            if idx >= len(self.tparams):
                raise DemangleError("bad X index")
            return self.tparams[idx] + q
        if c.isdigit() or c in ("Q", "t"):
            return self.class_name() + q
        raise DemangleError(f"unknown type code {c!r} at {self.i}")

    @staticmethod
    def _ptr(inner: str, sym: str) -> str:
        if "(*)" in inner:
            return inner.replace("(*)", f"(*{sym})", 1) if sym == "*" else inner.replace("(*)", "(&)", 1)
        return f"{inner} {sym}" if not inner.endswith(("*", "&")) else f"{inner}{sym}"

    def _builtin(self) -> str:
        c = self.take()
        if c not in BUILTINS:
            raise DemangleError(f"bad builtin {c!r}")
        return BUILTINS[c]

    def arglist(self, stop: Optional[str] = None) -> List[str]:
        args: List[str] = []
        while not self.eof() and (stop is None or self.peek() != stop):
            c = self.peek()
            if c == "N":
                self.take()
                count = self.small_count()
                idx = self.small_count()
                if idx >= len(self.typevec):
                    raise DemangleError("bad N index")
                for _ in range(count):
                    args.append(self.typevec[idx])
                    self.typevec.append(self.typevec[idx])
                continue
            if c == "T":
                self.take()
                idx = self.small_count()
                if idx >= len(self.typevec):
                    raise DemangleError("bad T index")
                t = self.typevec[idx]
            else:
                t = self.type()
            args.append(t)
            self.typevec.append(t)
        if stop is not None and self.eof():
            raise DemangleError("unterminated arg list")
        return args


def _fmt_args(args: List[str]) -> str:
    if args == ["void"]:
        return "(void)"
    return "(" + ", ".join(args) + ")"


def _signature(s: str, pos: int):
    """Parse what follows `name__`. Returns (kind, cls, const, args)."""
    p = _P(s, pos)
    if p.peek() == "H":
        # template function: H<n><params>_[<class>]<args>_<return type>
        p.take()
        n = p.small_count()
        p.tparams = [p.template_param() for _ in range(n)]
        if p.take() != "_":
            raise DemangleError("bad H")
        cls = None
        const = False
        args = p.arglist(stop="_")
        p.take()
        p.type()  # return type (not shown, like c++filt)
        if not p.eof():
            raise DemangleError("H trailing")
        return "func", cls, const, args
    if p.peek() == "F":
        p.take()
        args = p.arglist()
        return "func", None, False, args
    const = False
    if p.peek() == "C":
        p.take()
        const = True
    cls = p.class_name()
    p.typevec.append(cls)
    args = p.arglist()
    return "method", cls, const, args


def _try_function(s: str) -> Optional[Demangled]:
    # Constructors: __<class><args>
    if s.startswith("__") and len(s) > 2 and (s[2].isdigit() or s[2] in "Qt"):
        try:
            p = _P(s, 2)
            cls = p.class_name()
            p.typevec.append(cls)
            args = p.arglist()
            short = cls.split("::")[-1].split("<")[0]
            return Demangled(s, "ctor", f"{cls}::{short}{_fmt_args(args)}", cls, short, args)
        except DemangleError:
            pass

    # Operators: __<op>__<sig>  and conversion operators __op<type>__<sig>
    if s.startswith("__"):
        m = re.match(r"__(a?[a-z]{2})__", s)
        if m and m.group(1) in OPERATORS:
            try:
                kind, cls, const, args = _signature(s, m.end())
                name = "operator" + (" " if OPERATORS[m.group(1)][0].isalpha() else "") + OPERATORS[m.group(1)]
                pre = f"{cls}::" if cls else ""
                return Demangled(s, "operator", f"{pre}{name}{_fmt_args(args)}{' const' if const else ''}", cls, name, args, const)
            except DemangleError:
                pass
        if s.startswith("__op"):
            try:
                p = _P(s, 4)
                ty = p.type()
                if p.take(2) == "__":
                    kind, cls, const, args = _signature(s, p.i)
                    name = f"operator {ty}"
                    pre = f"{cls}::" if cls else ""
                    return Demangled(s, "operator", f"{pre}{name}{_fmt_args(args)}{' const' if const else ''}", cls, name, args, const)
            except DemangleError:
                pass

    # Regular functions / methods: <name>__<sig>. Try every "__" split point.
    start = 1
    while True:
        k = s.find("__", start)
        if k < 0:
            return None
        if k > 0:
            try:
                kind, cls, const, args = _signature(s, k + 2)
                name = s[:k]
                pre = f"{cls}::" if cls else ""
                return Demangled(s, kind, f"{pre}{name}{_fmt_args(args)}{' const' if const else ''}", cls, name, args, const)
            except DemangleError:
                pass
        start = k + 1


def demangle(s: str) -> Demangled:
    try:
        # Destructors: _$_<class>  or  _._<class>
        if s.startswith(("_$_", "_._")):
            p = _P(s, 3)
            cls = p.class_name()
            if p.eof():
                short = cls.split("::")[-1].split("<")[0]
                return Demangled(s, "dtor", f"{cls}::~{short}()", cls, "~" + short)
        # Virtual tables: _vt$<class>[$<class>...]
        if s.startswith(("_vt$", "_vt.")):
            parts = re.split(r"[$.]", s[4:])
            names = []
            for part in parts:
                p = _P(part)
                names.append(p.class_name())
                if not p.eof():
                    raise DemangleError("vt trailing")
            cls = names[-1] if len(names) == 1 else names[0]
            return Demangled(s, "vtable", f"vtable for {' in '.join(names)}", cls)
        # type_info functions / nodes
        if s.startswith(("__tf", "__ti")):
            p = _P(s, 4)
            ty = p.type()
            if p.eof():
                kind = "typeinfo_fn" if s[3] == "f" else "typeinfo"
                label = "type_info function" if kind == "typeinfo_fn" else "type_info node"
                return Demangled(s, kind, f"{label} for {ty}", ty)
        # Global constructors/destructors for a translation unit.
        m = re.match(r"_GLOBAL_[$.]([ID])[$.](.*)", s)
        if m:
            inner = demangle(m.group(2))
            kind = "global_ctor" if m.group(1) == "I" else "global_dtor"
            what = "constructors" if kind == "global_ctor" else "destructors"
            return Demangled(s, kind, f"global {what} keyed to {inner.pretty}", inner.cls, inner.name)
        # Thunks: __thunk_<delta>_<mangled>
        m = re.match(r"__thunk_(\d+)_(.*)", s)
        if m:
            inner = demangle(m.group(2))
            return Demangled(s, "thunk", f"virtual function thunk (delta:-{m.group(1)}) for {inner.pretty}", inner.cls, inner.name, inner.args)
        # Static data members: _<class>$<member>
        if s.startswith("_") and len(s) > 1 and (s[1].isdigit() or s[1] in "Qt"):
            sep = max(s.rfind("$"), s.rfind("."))
            if sep > 1:
                p = _P(s[1:sep])
                cls = p.class_name()
                if p.eof():
                    member = s[sep + 1:]
                    return Demangled(s, "static_member", f"{cls}::{member}", cls, member)
        r = _try_function(s)
        if r is not None:
            return r
    except DemangleError:
        pass
    return Demangled(s, "c", s)


if __name__ == "__main__":
    import sys

    for line in sys.stdin if len(sys.argv) < 2 else sys.argv[1:]:
        line = line.strip()
        if line:
            print(demangle(line).pretty)
