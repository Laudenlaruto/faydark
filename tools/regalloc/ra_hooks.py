"""gdb script run inside Sony's ee-gcc 2.96 cc1/cc1plus (tools/regalloc/bin wrappers).

The compiler binary is not stripped and carries stabs debug info, so gdb sees
GCC's own data: the global allocator's `allocno` table and allocation order, the
local allocator's `qty` table, the tree of the function being compiled, and
`reg_renumber` (the final pseudo -> hard register assignment).

Driven by the JSON file named in $FAYDARK_RA:
  function      mangled name of the function to act on (others compile untouched)
  dump          where to write what the allocators saw and decided (JSON)
  global_first  pseudo numbers allocated first by global alloc, in this order
  global_last   ... and last
  local_first / local_last   the same for local (per basic block) allocation

Without knobs the output is exactly the normal compiler's: the hooks only read.
"""

import json
import os

import gdb

CFG = json.load(open(os.environ["FAYDARK_RA"]))
TARGET = CFG.get("function")
DUMP = {"function": TARGET, "vars": {}, "global": [], "local": [], "assignment": {}, "seen": False}
HARD = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
        "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]


def ev(expr):
    return gdb.parse_and_eval(expr)


def current_name():
    try:
        return ev("current_function_decl->decl.assembler_name->identifier.pointer").string()
    except gdb.error:
        return None


def is_target():
    return TARGET is not None and current_name() == TARGET


def var_names():
    """pseudo register number -> source name (parameters and block variables)."""
    names = {}

    def take(decl):
        while int(decl) != 0:
            try:
                rtl = decl["decl"]["rtl"]
                if int(rtl) != 0 and str(rtl["code"]) == "REG":
                    names[int(rtl["fld"][0]["rtint"])] = decl["decl"]["name"]["identifier"]["pointer"].string()
            except gdb.error:
                pass
            decl = decl["common"]["chain"]

    def block(b, depth=0):
        while int(b) != 0 and depth < 50:
            take(b["block"]["vars"])
            block(b["block"]["subblocks"], depth + 1)
            b = b["common"]["chain"]

    fn = ev("current_function_decl")
    take(fn["decl"]["arguments"])
    block(fn["decl"]["initial"])
    return names


def reorder(order, first, last):
    first = [r for r in first if r in order]
    last = [r for r in last if r in order and r not in first]
    middle = [r for r in order if r not in first and r not in last]
    return first + middle + last


class GlobalOrder(gdb.Breakpoint):
    """global.c: prune_preferences() runs right after allocno_order is sorted."""

    def stop(self):
        if not is_target():
            return False
        DUMP["seen"] = True
        DUMP["vars"] = {str(k): v for k, v in var_names().items()}
        n = int(ev("max_allocno"))
        idx = [int(ev(f"allocno_order[{i}]")) for i in range(n)]
        regs = [int(ev(f"allocno[{a}].reg")) for a in idx]
        for a, r in zip(idx, regs):
            al = ev(f"allocno[{a}]")
            DUMP["global"].append({"reg": r, "name": DUMP["vars"].get(str(r)), "n_refs": int(al["n_refs"]),
                                   "live_length": int(al["live_length"]), "calls_crossed": int(al["calls_crossed"]),
                                   "size": int(al["size"])})
        new = reorder(regs, CFG.get("global_first", []), CFG.get("global_last", []))
        if new != regs:
            by_reg = dict(zip(regs, idx))
            for i, r in enumerate(new):
                gdb.execute(f"set var allocno_order[{i}] = {by_reg[r]}", to_string=True)
        return False


def frame_args():
    """The current frame's argument values, in order."""
    frame = gdb.selected_frame()
    return [s.value(frame) for s in frame.block() if s.is_argument]


class QtyCompare(gdb.Breakpoint):
    """local-alloc.c: qty_compare_1 / qty_sugg_compare_1 (qsort comparators over quantity
    numbers) decide the local allocation order.
    For a pair involving a knob pseudo, the comparison's result is overridden on return."""

    def stop(self):
        first, last = CFG.get("local_first", []), CFG.get("local_last", [])
        if not (first or last) or not is_target():
            return False
        try:
            a = frame_args()
            q1 = int(a[0].cast(gdb.lookup_type("int").pointer()).dereference())
            q2 = int(a[1].cast(gdb.lookup_type("int").pointer()).dereference())
        except (gdb.error, IndexError):
            return False
        r1, r2 = int(ev(f"qty[{q1}].first_reg")), int(ev(f"qty[{q2}].first_reg"))

        def rank(r):
            return -1000 + first.index(r) if r in first else (1000 + last.index(r) if r in last else 0)

        if rank(r1) == rank(r2) == 0:
            return False
        ForceReturn(-1 if rank(r1) < rank(r2) else 1 if rank(r1) > rank(r2) else 0)
        return False


class ForceReturn(gdb.FinishBreakpoint):
    def __init__(self, value):
        super().__init__(gdb.newest_frame(), internal=True)
        self.value = value

    def stop(self):
        gdb.execute(f"set var $eax = {self.value}", to_string=True)
        return False


class Assignment(gdb.Breakpoint):
    """reload() starts once local and global allocation are done: record who got what."""

    def stop(self):
        if not is_target():
            return False
        n = int(ev("max_regno"))
        for r in range(n):
            h = int(ev(f"reg_renumber[{r}]"))
            if h >= 0:
                DUMP["assignment"][str(r)] = HARD[h] if h < len(HARD) else f"hard{h}"
        # local quantities, for the solver's local knobs
        if not DUMP["vars"]:
            DUMP["vars"] = {str(k): v for k, v in var_names().items()}
        return False


gdb.execute("set pagination off")
gdb.execute("set confirm off")
GlobalOrder("prune_preferences", internal=True)
for fn in ("qty_compare_1", "qty_sugg_compare_1"):
    try:
        QtyCompare(fn, internal=True)
    except gdb.error:
        pass
Assignment("reload", internal=True)

exit_code = [0]


def on_exit(event):
    exit_code[0] = getattr(event, "exit_code", 0) or 0


gdb.events.exited.connect(on_exit)
gdb.execute("run", to_string=True)
if CFG.get("dump"):
    with open(CFG["dump"], "w") as f:
        json.dump(DUMP, f, indent=1)
gdb.execute(f"quit {exit_code[0]}")
