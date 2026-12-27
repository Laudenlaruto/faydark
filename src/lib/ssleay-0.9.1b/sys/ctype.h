#ifndef _CTYPE_H_
#define _CTYPE_H_
/* newlib: the macros index _ctype_ + 1 */
extern const char _ctype_[];
#define _U 01
#define _L 02
#define _N 04
#define _S 010
#define _P 020
#define _C 040
#define _X 0100
#define _B 0200
#define isalpha(c) ((_ctype_ + 1)[(unsigned)(c)] & (_U | _L))
#define isupper(c) ((_ctype_ + 1)[(unsigned)(c)] & _U)
#define islower(c) ((_ctype_ + 1)[(unsigned)(c)] & _L)
#define isdigit(c) ((_ctype_ + 1)[(unsigned)(c)] & _N)
#define isxdigit(c) ((_ctype_ + 1)[(unsigned)(c)] & (_X | _N))
#define isspace(c) ((_ctype_ + 1)[(unsigned)(c)] & _S)
#define isalnum(c) ((_ctype_ + 1)[(unsigned)(c)] & (_U | _L | _N))
#define isprint(c) ((_ctype_ + 1)[(unsigned)(c)] & (_P | _U | _L | _N | _B))
#define iscntrl(c) ((_ctype_ + 1)[(unsigned)(c)] & _C)
/* newlib, with GNU C: macros on _ctype_ (retail encoding.c has no toupper calls) */
#define toupper(c) ({ __typeof__(c) __x = (c); islower(__x) ? (__x - 'a' + 'A') : __x; })
#define tolower(c) ({ __typeof__(c) __x = (c); isupper(__x) ? (__x - 'A' + 'a') : __x; })
#endif
