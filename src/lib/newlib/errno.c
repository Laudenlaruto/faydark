/* main/errno: newlib's __errno (C library). */

/* struct _reent starts with _errno; the pointer is reached like retail (no gp). */
extern void *_impure_ptr[];

int *__errno(void) { return (int *)_impure_ptr[0]; }
