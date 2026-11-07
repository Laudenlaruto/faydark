#ifndef _STRING_H_
#define _STRING_H_
#include <stddef.h>
void *memcpy(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
size_t strlen(const char *);
char *strerror(int);
#endif
