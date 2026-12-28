#include "cmp.h"

int CMP_ModExp(), CMP_ModExpCRT(), CMP_ModExpMultiPrimeCRT(), CMP_ModInvert(), CMP_ModularReduce(), CMP_ComputeGCD(), CMP_ModMultiply();

typedef int (*MODULAR_OPERATION)();

/* NULL means the function of the library */
void A_SetModularOperations(MODULAR_OPERATION *operations, MODULAR_OPERATION ModExp, MODULAR_OPERATION ModExpCRT,
  MODULAR_OPERATION ModExpMultiPrimeCRT, MODULAR_OPERATION ModInvert, MODULAR_OPERATION ModularReduce, MODULAR_OPERATION ComputeGCD,
  MODULAR_OPERATION ModMultiply)
{
  if (ModExp != NULL)
    operations[0] = ModExp;
  else
    operations[0] = CMP_ModExp;
  if (ModExpCRT != NULL)
    operations[1] = ModExpCRT;
  else
    operations[1] = CMP_ModExpCRT;
  if (ModExpMultiPrimeCRT != NULL)
    operations[2] = ModExpMultiPrimeCRT;
  else
    operations[2] = CMP_ModExpMultiPrimeCRT;
  if (ModInvert != NULL)
    operations[3] = ModInvert;
  else
    operations[3] = CMP_ModInvert;
  if (ModularReduce != NULL)
    operations[4] = ModularReduce;
  else
    operations[4] = CMP_ModularReduce;
  if (ComputeGCD != NULL)
    operations[5] = ComputeGCD;
  else
    operations[5] = CMP_ComputeGCD;
  if (ModMultiply != NULL)
    operations[6] = ModMultiply;
  else
    operations[6] = CMP_ModMultiply;
}

typedef struct {
  char *name;
  int id;
  B_ALGORITHM_INFO_TYPE *infoType;
  int unknownC;
} ATTRIBUTE;

/* names are compared without regard to case */
int GetInternalAttributes(ATTRIBUTE **attribute, ATTRIBUTE **list, unsigned char *name)
{
  unsigned int i;
  unsigned char c;
  unsigned char lowerName[48];

  for (i = 0; name[i] != 0; i++) {
    lowerName[i] = (name[i] >= 'A' && name[i] <= 'Z') ? name[i] + 32 : name[i];
  }
  lowerName[i] = 0;
  for (i = 0; list[i] != NULL; i++) {
    if (T_strcmp(list[i]->name, lowerName) == 0) {
      *attribute = list[i];
      return (0);
    }
  }
  return (BE_NOT_SUPPORTED);
}
