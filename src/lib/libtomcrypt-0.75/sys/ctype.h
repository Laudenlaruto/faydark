#ifdef __cplusplus
extern "C" { /* EXTC_ */
#endif
#ifndef _CTYPE_H_
#define _CTYPE_H_
/* newlib: the macros index _ctype_ + 1 */
extern char _ctype_[];
#define _U 01
#define _L 02
#define _N 04
#define _S 010
#define _P 020
#define _C 040
#define _X 0100
#define _B 0200
#define isalpha(c) ((_ctype_ + 1)[(int)(c)] & (_U | _L))
#define isupper(c) ((_ctype_ + 1)[(int)(c)] & 1)
#define islower(c) ((_ctype_ + 1)[(int)(c)] & 2)
#define isdigit(c) ((_ctype_ + 1)[(int)(c)] & 4)
#define isxdigit(c) ((_ctype_ + 1)[(int)(c)] & (_X | _N))
#define isspace(c) ((_ctype_ + 1)[(int)(c)] & _S)
#define isalnum(c) ((_ctype_ + 1)[(int)(c)] & (_U | _L | _N))
#define isprint(c) ((_ctype_ + 1)[(int)(c)] & (_P | _U | _L | _N | _B))
#define iscntrl(c) ((_ctype_ + 1)[(int)(c)] & _C)
/* inline functions in the game (s_mp_tovalue shows it) */
inline int toupper(int c) { return islower(c) ? c - 'a' + 'A' : c; }
inline int tolower(int c) { return isupper(c) ? c - 'A' + 'a' : c; }
#endif

#ifdef __cplusplus
}
#endif
