/* The malloc the Linux C library had when the EE compilers were in use: Doug Lea's, with blocks aligned to 8 bytes.
 * glibc 2.26 and later align them to 16 on i386. ee-gcc 2.9-991111 reads behind the end of one of its own arrays
 * (loop.c: strength_reduce enlarges three of the four register arrays, not reg_single_usage, and combine_givs then looks
 * up the new registers in it), so what it generates depends on where the next block starts.
 * Built as a 32-bit preload library (build.sh); the allocator is newlib 1.9.0's mallocr.c, which is already in the tree. */
#include <stddef.h>
extern void *sbrk(int);
#define MORECORE(n) sbrk((int)(n))
#define MORECORE_CLEARS 0
#define HAVE_MMAP 0
#define USE_MEMCPY 1
#define HAVE_MEMCPY 1
#define malloc_getpagesize 4096
#define LACKS_UNISTD_H 1
#include "mallocr.c"
