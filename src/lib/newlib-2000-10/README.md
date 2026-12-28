# newlib, snapshot of about October 2000

The game's newlib is a development snapshot between the releases 1.8.2 and 1.9.0. Two files differ from both.
They are here as 1.9.0's text (`../newlib-1.9.0`) with the lines put back that are younger than the snapshot;
each such line is 1.8.2's text or simply lacks an initializer, but for the one named last.

- `libc/stdio/vfprintf.c` (also `vfiprintf.c`, which is this file with `INTEGER_ONLY`): `expsize`, `xdigs` and the
  double argument are not initialized (the argument is a plain `double _double`), `exponent()` has
  `char expbuf[MAXEXP]`, and `%g`/`%e` test `_double || flags & ALT == 0`, all as in 1.8.2.
  The fraction of a number below 1 is printed `if (expt || ndig)`: 1.8.2 has no test there and 1.9.0 has
  `if(ndig)`. This text is read from retail's code.
- `libc/stdio/vfscanf.c`: `(n = fp->_r) < width` without the cast to int (`%*c`), and `leading_zeroes` and
  `exp_start` are not initialized.

Flags: those of `../newlib-1.9.0/libc/stdio`, plus `-Isrc/lib/newlib-1.9.0/libc/stdio` for the headers.

`strtod.c` is 1.9.0's, unchanged: it needs `FLT_ROUNDS` 0 in `../newlib-1.9.0/gccinc/float.h` (the EE rounds towards
zero), and so does libio's `floatconv.c`.
