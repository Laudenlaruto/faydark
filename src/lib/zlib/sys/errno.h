#ifndef _ERRNO_H_
#define _ERRNO_H_
int *__errno(void);
#define errno (*__errno())
#endif
