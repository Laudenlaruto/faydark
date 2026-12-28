#include "bsafe.h"

/* A chooser with hardware in it: its last entry is a method of the type AM_FAUX_AIT, which carries what the others need */

typedef struct {
  char *name;
  unsigned int nameLen;
} DEVICE_NAME;

/* a method made by the chooser */
typedef struct {
  B_ALGORITHM_METHOD method;
  POINTER hardware;
  POINTER unknown14;
} HARDWARE_METHOD;

typedef struct {
  B_MEMORY_POOL pool;
  B_ALGORITHM_CHOOSER chooser;
  int *softwareIndex;
  DEVICE_NAME device;
  int (**hardware)();
  POINTER handle;
} HARDWARE_CTX;

int B_DestroyHardwareChooser(B_ALGORITHM_CHOOSER *chooser)
{
  B_ALGORITHM_CHOOSER list;
  HARDWARE_METHOD *method;
  HARDWARE_CTX *context;
  int (**hardware)();
  int count;

  if ((list = *chooser) == NULL)
    return;
  for (count = 0; list[count] != NULL; count++)
    ;
  method = (HARDWARE_METHOD *)list[count - 1];
  context = (HARDWARE_CTX *)method->hardware;
  if (method->method.type != &AM_FAUX_AIT)
    return;
  hardware = context->hardware;
  B_MemoryPoolDestructor(&context->pool);
  hardware[5](context->handle);
  T_free((POINTER)method->hardware);
  T_free((POINTER)method);
  *chooser = NULL;
}

int SetDeviceName(B_ALGORITHM *algorithm, B_ALGORITHM_INFO_TYPE *infoType, int encryptFlag, void *alga, B_ALGORITHM_CHOOSER chooser)
{
  int i, found;

  found = -1;
  for (i = 0; ; i++) {
    if (chooser[i] == NULL)
      return (0);
    if (found == -1 && chooser[i]->type == infoType && chooser[i]->encryptFlag == encryptFlag && chooser[i]->alga == alga)
      found = i;
    if (chooser[i]->type == &AM_FAUX_AIT)
      break;
  }
  if (found == -1)
    return (0);
  if (((HARDWARE_CTX *)((HARDWARE_METHOD *)chooser[i])->hardware)->softwareIndex[found] == 0)
    return (0);
  return (B_InfoCacheAddInfo(&algorithm->cache, &DEVICE_NAME_FLAG,
    (POINTER)&((HARDWARE_CTX *)((HARDWARE_METHOD *)((HARDWARE_METHOD *)chooser[found])->hardware)->hardware)->device));
}

int B_GetDevice(DEVICE_NAME *device, B_ALGORITHM *algorithm)
{
  DEVICE_NAME *found;

  device->name = "software";
  device->nameLen = 9;
  if (B_InfoCacheFindInfo(&algorithm->cache, (POINTER *)&found, &DEVICE_NAME_FLAG) != 0)
    return (0);
  device->name = found->name;
  device->nameLen = found->nameLen;
  return (0);
}

typedef struct {
  B_ALGORITHM_INFO_TYPE *type;
  int (*Query)();
} HARDWARE_ALGORITHM;

typedef struct {
  POINTER alga;
  HARDWARE_ALGORITHM *algorithm;
} HARDWARE_ALGA;

/* makes the method "index" of the chooser: the hardware's, or if it cannot be had ("status") the one of the software chooser */
int InstallNewAM(B_ALGORITHM_CHOOSER chooser, int count, int index, HARDWARE_METHOD *source, int status, B_ALGORITHM_CHOOSER software,
  POINTER unknown6, POINTER unknown7, POINTER unknown8, int *isHardware)
{
  HARDWARE_METHOD *last, *method;
  HARDWARE_CTX *context;
  HARDWARE_ALGORITHM *algorithm;
  B_ALGORITHM_INFO_TYPE *type;
  unsigned int size;
  int i;

  last = (HARDWARE_METHOD *)chooser[count - 2];
  context = (HARDWARE_CTX *)last->hardware;
  algorithm = ((HARDWARE_ALGA *)source->method.alga)->algorithm;
  type = algorithm->type;
  if (status != 0) {
    *isHardware = 0;
    if (software == NULL)
      return (status);
    for (i = 0; software[i] != NULL; i++) {
      if (software[i]->type == type) {
        chooser[index] = software[i];
        return (0);
      }
    }
    return (status);
  }
  if ((status = B_MemoryPoolAlloc(&context->pool, (POINTER *)&method, sizeof(*method))) != 0)
    return (status);
  method->method.encryptFlag = source->method.encryptFlag;
  method->unknown14 = source->unknown14;
  method->method.keyInfoType = source->method.keyInfoType;
  method->method.type = type;
  if ((status = algorithm->Query(&size)) != 0)
    return (status);
  if ((status = B_MemoryPoolAlloc(&context->pool, (POINTER *)&method->method.alga, size)) != 0)
    return (status);
  T_memcpy((POINTER)method->method.alga, ((HARDWARE_ALGA *)source->method.alga)->alga, size);
  method->hardware = (POINTER)last;
  chooser[index] = (B_ALGORITHM_METHOD *)method;
  *isHardware = 1;
  return (0);
}
