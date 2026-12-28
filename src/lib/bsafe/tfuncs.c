#include "bsafe.h"

/* The functions a program gives to BSAFE: memory comes from the DNAS library's allocator, the rest is plain C */

void *__sce_dnas2_symbol80002(unsigned int);    /* malloc */
void __sce_dnas2_symbol80003(void *);           /* free */
void *__sce_dnas2_symbol80004(void *, unsigned int);  /* realloc */

static POINTER MemorySet(POINTER, int, unsigned int);
static POINTER MemoryCopy(POINTER, POINTER, unsigned int);
static int MemoryCompare(POINTER, POINTER, unsigned int);
static char *StringCopy(char *, char *);
static unsigned int StringLength(char *);
static int StringCompare(char *, char *);
static POINTER MemoryMove(POINTER, POINTER, unsigned int);

void T_memset(POINTER output, int value, unsigned int len)
{
  if (len != 0)
    MemorySet(output, value, len);
}

void T_memcpy(POINTER output, POINTER input, unsigned int len)
{
  if (len != 0)
    MemoryCopy(output, input, len);
}

void T_memmove(POINTER output, POINTER input, unsigned int len)
{
  if (len != 0)
    MemoryMove(output, input, len);
}

int T_memcmp(POINTER a, POINTER b, unsigned int len)
{
  if (len == 0)
    return (0);
  return (MemoryCompare(a, b, len));
}

POINTER T_malloc(unsigned int len)
{
  if (len == 0)
    len = 1;
  return ((POINTER)__sce_dnas2_symbol80002(len));
}

POINTER T_realloc(POINTER block, unsigned int len)
{
  POINTER result;

  if (block == NULL)
    return (T_malloc(len));
  if (len == 0)
    len = 1;
  if ((result = (POINTER)__sce_dnas2_symbol80004(block, len)) == NULL)
    __sce_dnas2_symbol80003(block);
  return (result);
}

void T_free(POINTER block)
{
  if (block != NULL)
    __sce_dnas2_symbol80003(block);
}

unsigned int T_strlen(char *string)
{
  return (StringLength(string));
}

void T_strcpy(char *output, char *input)
{
  StringCopy(output, input);
}

int T_strcmp(char *a, char *b)
{
  return (StringCompare(a, b));
}

static char *StringCopy(char *output, char *input)
{
  char *start = output;

  while ((*output++ = *input++) != 0)
    ;
  return (start);
}

static unsigned int StringLength(char *string)
{
  char *start = string;

  while (*string != 0)
    string++;
  return (string - start);
}

static int StringCompare(char *a, char *b)
{
  while (*a != 0 && *a == *b) {
    a++;
    b++;
  }
  return (*(unsigned char *)a - *(unsigned char *)b);
}

static POINTER MemorySet(POINTER output, int value, unsigned int len)
{
  POINTER p = output;

  while (len--)
    *p++ = (unsigned char)value;
  return (output);
}

static POINTER MemoryCopy(POINTER output, POINTER input, unsigned int len)
{
  POINTER start = output;

  while (len--)
    *output++ = *input++;
  return (start);
}

static int MemoryCompare(POINTER a, POINTER b, unsigned int len)
{
  while (len--) {
    if (*a != *b)
      return (*a - *b);
    a++;
    b++;
  }
  return (0);
}

static POINTER MemoryMove(POINTER output, POINTER input, unsigned int len)
{
  POINTER p = output;

  if (input < output && output < input + len) {
    input += len;
    p += len;
    while (len--)
      *--p = *--input;
  }
  else {
    while (len--)
      *p++ = *input++;
  }
  return (output);
}

/* does the program want to stop? */
int CheckSurrender(A_SURRENDER_CTX *surrender)
{
  if (surrender == NULL)
    return (0);
  return (surrender->Surrender(surrender->handle) != 0);
}
