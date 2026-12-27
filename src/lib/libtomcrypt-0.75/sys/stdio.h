#ifdef __cplusplus
extern "C" { /* EXTC_ */
#endif
#ifndef _STDIO_H_
#define _STDIO_H_
#include <stddef.h>
#include <stdarg.h>
/* newlibs __sFILE: what zlibs macros reach (_flags at 12) */
typedef struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
} FILE;
/* newlib's struct _reent: the standard streams (retail: lw _impure_ptr; lw 0xC for stderr) */
struct _reent {
    int _errno;
    FILE *_stdin;
    FILE *_stdout;
    FILE *_stderr;
};
extern struct _reent *_impure_ptr;
#define stdin  (_impure_ptr->_stdin)
#define stdout (_impure_ptr->_stdout)
#define stderr (_impure_ptr->_stderr)
#define __SEOF 0x0020
#define __SERR 0x0040
#define feof(p)   ((int)(((p)->_flags & __SEOF) != 0))
#define ferror(p) ((int)(((p)->_flags & __SERR) != 0))
#define EOF (-1)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
FILE *fopen(const char *, const char *);
FILE *fdopen(int, const char *);
int fclose(FILE *);
int fflush(FILE *);
size_t fread(void *, size_t, size_t, FILE *);
size_t fwrite(const void *, size_t, size_t, FILE *);
int fseek(FILE *, long, int);
long ftell(FILE *);
int fprintf(FILE *, const char *, ...);
int fputc(int, FILE *);
int sprintf(char *, const char *, ...);
int vsprintf(char *, const char *, va_list);
int vfprintf(FILE *, const char *, va_list);
int printf(const char *, ...);
int sscanf(const char *, const char *, ...);
int fputs(const char *, FILE *);
char *fgets(char *, int, FILE *);
int getc(FILE *);
int putchar(int);
void perror(const char *);
#endif

#ifdef __cplusplus
}
#endif
