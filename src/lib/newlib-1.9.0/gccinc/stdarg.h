/* Stand-in for GCC 2.96's own stdarg.h (the toolchain does not ship it): the same __need___va_list protocol */
#ifndef __GNUC_VA_LIST
#define __GNUC_VA_LIST
typedef __builtin_va_list __gnuc_va_list;
#endif
#ifndef __need___va_list
#ifndef _STDARG_H
#define _STDARG_H
typedef __gnuc_va_list va_list;
#define va_start(v, l) __builtin_stdarg_start((v), l)
#define va_end(v)      __builtin_va_end(v)
#define va_arg(v, t)   __builtin_va_arg(v, t)
#endif
#endif
#undef __need___va_list
