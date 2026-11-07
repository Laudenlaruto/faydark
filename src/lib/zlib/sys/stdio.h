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
#endif
