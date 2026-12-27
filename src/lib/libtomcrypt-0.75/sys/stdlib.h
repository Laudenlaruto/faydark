#ifdef __cplusplus
extern "C" { int abs(int); long labs(long); /* EXTC_ */
#endif
#ifndef _STDLIB_H_
#define _STDLIB_H_
#include <stddef.h>
/* The game links with --wrap=malloc,calloc,free, so its objects call the __wrap_ versions. The C names stay
   malloc/calloc/free: GCC 2.96 knows malloc returns fresh memory by that name (gz_open's mode loop does not
   reload *p after storing to s->mode); renaming them with #define loses that. */
void *malloc(size_t) __asm__("__wrap_malloc");
void *calloc(size_t, size_t) __asm__("__wrap_calloc");
void free(void *) __asm__("__wrap_free");
void *realloc(void *, size_t) __asm__("__wrap_realloc");
void exit(int);
int atoi(const char *);
double atof(const char *);
long strtol(const char *, char **, int);
double strtod(const char *, char **);
#define getenv(name) NULL     /* no environment: retail xmlInitMemory has no getenv branch */
#endif

#ifdef __cplusplus
}
#endif
