#ifndef _STDLIB_H_
#define _STDLIB_H_
#include <stddef.h>
/* the game links with --wrap=malloc,calloc,free: its objects call the __wrap_ versions */
#define malloc __wrap_malloc
#define calloc __wrap_calloc
#define free   __wrap_free
void *malloc(size_t);
void *calloc(size_t, size_t);
void free(void *);
#endif
