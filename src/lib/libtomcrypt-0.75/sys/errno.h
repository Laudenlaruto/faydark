#ifdef __cplusplus
extern "C" { /* EXTC_ */
#endif
#ifndef _ERRNO_H_
#define _ERRNO_H_
int *__errno(void);
#define errno (*__errno())
#define ESPIPE 29     /* newlib's value: retail's destroy compares errno with 29 */
#endif

#ifdef __cplusplus
}
#endif
