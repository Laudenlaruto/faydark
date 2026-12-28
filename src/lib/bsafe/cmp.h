/* The big numbers of BSAFE ("CMP"): decompiled, the names of types and members are chosen here */
#ifndef CMP_H
#define CMP_H

#include "bsafe.h"

typedef unsigned long CMPWord;          /* 64 bits */

#define CMP_WORD_SIZE 64

typedef struct {
  int space;
  int length;
  CMPWord *value;
} CMPInt;

#define CMP_ERR_ALLOC 256
#define CMP_ERR_NEGATIVE_RESULT 265

#define CMP_TOP_BIT ((CMPWord)1 << 63)

/* the length without the zero words at the top */
#define CMP_SET_LENGTH(number, len) \
  { \
    while ((number)->value[(len) - 1] == 0 && (len) > 1) \
      (len)--; \
    (number)->length = (len); \
  }
#define CMP_TRIM(number) \
  { \
    while ((number)->value[(number)->length - 1] == 0 && (number)->length > 1) \
      (number)->length--; \
  }

void CMP_Constructor(CMPInt *);
void CMP_Destructor(CMPInt *);
int CMP_realloc(int, CMPInt *);
int CMP_reallocNoCopy(int, CMPInt *);
void CMP_free(CMPInt *);
int CMP_RecomputeLength(int, CMPInt *);
void CMP_DivOneAndHalfWordsByWord(CMPWord, CMPWord, CMPWord, CMPWord *, CMPWord *);
void CMP_DivideTwoWordsByWord(CMPWord, CMPWord, CMPWord, CMPWord *, CMPWord *);
void CMP_VectorMultiply(CMPWord, CMPInt *, int, int, CMPInt *, int);
void CMP_AddInTrace(CMPInt *, CMPInt *);
int CMP_FullCMPWordModReduce(CMPInt *, CMPWord, CMPWord *);
int CMP_MontProduct(CMPInt *, CMPInt *, CMPInt *, CMPWord, CMPInt *);

#endif
