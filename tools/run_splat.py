#!/usr/bin/env python3
"""Run splat with a raised recursion limit.

spimdisasm's branch look-ahead recurses once per branch target, which overflows
Python's default limit on some of this game's very large functions.
"""
import sys
import threading

sys.setrecursionlimit(1_000_000)
threading.stack_size(512 * 1024 * 1024)


def run():
    from splat.__main__ import splat_main
    sys.argv = ["splat"] + sys.argv[1:]
    splat_main()


t = threading.Thread(target=run)
t.start()
t.join()
