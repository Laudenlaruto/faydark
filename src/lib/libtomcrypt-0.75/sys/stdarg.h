#ifdef __cplusplus
extern "C" { /* EXTC_ */
#endif
#ifndef _STDARG_H
#define _STDARG_H
#if __GNUC__ == 2 && __GNUC_MINOR__ < 96
/* stand-in for the 2.9 compilers (only functions with variable arguments depend on it) */
typedef char *va_list;
#define va_start(v, l) ((v) = (char *)__builtin_next_arg(l))
#define va_end(v)
#define va_arg(v, t)   (*(t *)(((v) += 8) - 8))
#else
typedef __builtin_va_list va_list;
#define va_start(v, l) __builtin_stdarg_start((v), l)
#define va_end(v)      __builtin_va_end(v)
#define va_arg(v, t)   __builtin_va_arg(v, t)
#endif
#endif

#ifdef __cplusplus
}
#endif
