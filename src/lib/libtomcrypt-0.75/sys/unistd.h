#ifdef __cplusplus
extern "C" { /* EXTC_ */
#endif
#ifndef _UNISTD_H_
#define _UNISTD_H_
/* The game build has no POSIX file layer: retail xmlFdRead returns 0, xmlFdClose does nothing and
   xmlParserGetDirectory strdups its buffer without calling getcwd, as these macros give. */
#define read(fd, buf, len) 0
#define write(fd, buf, len) 0
#define close(fd)
#define getcwd(buf, size) (buf)
#endif

#ifdef __cplusplus
}
#endif
