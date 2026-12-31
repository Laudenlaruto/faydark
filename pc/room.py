#!/usr/bin/env python3
"""Variables that the C code defines itself and that have less room in the port than on the PS2: there the linker puts them where the original has them, so a type that is too small goes
unnoticed. Compares the distance to the next variable in a program that pc/link.py made: pc/room.py build/pc/picture. What stands in front of a gap on purpose can turn up, too."""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main():
    ps2 = sorted({(int(m[2], 16), m[1]) for line in open(ROOT / "config" / "symbol_addrs.txt", errors="replace") if (m := re.match(r"(\S+) = 0x([0-9A-Fa-f]+);", line))})
    places = sorted({a for a, _ in ps2})
    after = dict(zip(places, places[1:]))
    room = {}
    for a, n in ps2:
        room[n] = after.get(a, a) - a
    own = set()                                 # what the game's own files define, not pc/data
    for line in subprocess.run(["nm", "-gU", "-A", str(ROOT / "build/pc/libgame.a")], capture_output=True, text=True).stdout.splitlines():
        if len(w := line.split()) >= 3 and w[-2] in "SDBC":
            own.add(w[-1])
    symbols = []
    for line in subprocess.run(["nm", "-n", sys.argv[1]], capture_output=True, text=True).stdout.splitlines():
        if len(w := line.split()) == 3 and w[1] not in "Uu":
            symbols.append((int(w[0], 16), w[1], w[2]))
    at = sorted({a for a, _, _ in symbols})
    behind = dict(zip(at, at[1:]))
    found = []
    for a, kind, name in symbols:
        plain = name[1:] if name.startswith("_") else name
        want = room.get(name) or room.get(plain) or 0
        here = behind.get(a, a) - a
        if name in own and kind not in "Tt" and here and want > here + 15:
            found.append((want, here, name, kind))
    for want, here, name, o in sorted(found, reverse=True):
        print(f"{name}: {here:#x} here, {want:#x} on the PS2 ({o})")


if __name__ == "__main__":
    main()
