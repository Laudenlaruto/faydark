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

/* what stands for a piece of hardware, given by its driver */
typedef struct {
  B_ALGORITHM_INFO_TYPE infoType;
  int (*Open)(POINTER *, POINTER);
  int (*GetDevice)(POINTER, DEVICE_NAME **);
  void (*Close)(POINTER);
} HARDWARE_TYPE;

typedef struct {
  B_MEMORY_POOL pool;
  B_ALGORITHM_CHOOSER chooser;
  int *softwareIndex;
  DEVICE_NAME device;
  HARDWARE_TYPE *hardware;
  POINTER handle;
} HARDWARE_CTX;

int B_DestroyHardwareChooser(B_ALGORITHM_CHOOSER *);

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

/* which of the software chooser's methods the hardware takes over: the table of its last entry, if that is a hardware method too */
static int CopySoftwareIndex(HARDWARE_METHOD *last, int count, B_ALGORITHM_CHOOSER software, HARDWARE_TYPE *type)
{
  int i, j, *index, *softwareIndex;

  index = ((HARDWARE_CTX *)last->hardware)->softwareIndex;
  index[count - 2] = -1;
  index[count - 1] = -1;
  i = 0;
  do {
    if (software[i] == NULL)
      return (0);
    if (software[i]->type == &AM_FAUX_AIT)
      break;
    i++;
  } while (1);
  softwareIndex = ((HARDWARE_CTX *)((HARDWARE_METHOD *)software[i])->hardware)->softwareIndex;
  i = 0;
  j = 0;
  while (softwareIndex[i] != -1) {
    if (softwareIndex[i] == 1)
      index[j] = softwareIndex[i];
    i++;
    j++;
    if (software[i]->type == &type->infoType)
      j++;
  }
  return (0);
}

/* an empty chooser with its last entry */
static int NewChooser(B_ALGORITHM_CHOOSER *chooser, int count, HARDWARE_TYPE *type, POINTER handle, DEVICE_NAME *device)
{
  HARDWARE_CTX *context;
  HARDWARE_METHOD *last;
  unsigned int size, lastSize;
  POINTER block;

  context = (HARDWARE_CTX *)T_malloc(sizeof(*context));
  if (context == NULL)
    return (BE_ALLOC);
  T_memset((POINTER)context, 0, sizeof(*context));
  B_MemoryPoolConstructor(&context->pool);
  size = count * sizeof(**chooser);
  lastSize = size + sizeof(*last) + 8;
  block = T_malloc(lastSize);
  if (block == NULL) {
    T_free((POINTER)context);
    return (BE_ALLOC);
  }
  T_memset(block, 0, lastSize);
  last = (HARDWARE_METHOD *)block;
  last->method.type = &AM_FAUX_AIT;
  last->hardware = (POINTER)context;
  last->unknown14 = NULL;
  /* the table softwareIndex stands behind the method, at a multiple of 8 */
  block = (POINTER)(last + 1);
  block = block - ((unsigned int)block & 7) + 8;
  context->handle = handle;
  context->hardware = type;
  context->softwareIndex = (int *)block;
  if (device != NULL)
    context->device = *device;
  if (B_MemoryPoolAlloc(&context->pool, (POINTER *)chooser, size) != 0) {
    T_free(last->hardware);
    T_free((POINTER)last);
    return (BE_ALLOC);
  }
  T_memset((POINTER)*chooser, 0xff, size);
  context->chooser = *chooser;
  (*chooser)[count - 2] = (B_ALGORITHM_METHOD *)last;
  (*chooser)[count - 1] = NULL;
  return (0);
}

/* how many entries the new chooser needs, without the "extra" ones that are given; 0 if it cannot be made */
static int CountMethods(B_ALGORITHM_CHOOSER software, B_ALGORITHM_CHOOSER extra, HARDWARE_TYPE *type, int *extraCount)
{
  int count, taken;

  count = 0;
  taken = 0;
  for (; *software != NULL; software++, count++) {
    if ((*software)->type == &type->infoType)
      taken++;
    if ((*software)->type == &AM_FAUX_AIT)
      break;
  }
  if (taken == 0)
    return (0);
  taken = taken + count + 2;
  count = 0;
  if (extra != NULL) {
    while (extra[count] != NULL)
      count++;
    if (extra[count - 1]->type == &AM_FAUX_AIT)
      return (0);
  }
  *extraCount = count;
  return (taken);
}

/* A new chooser: the methods of the software chooser, behind each one of the hardware's type the hardware's own (InstallNewAM), then the
 * "extra" ones. "GetType" gives the hardware's type and answers 2, "params" are for the hardware. If the hardware itself is missing
 * (BE_HARDWARE) the chooser is made all the same. */
int B_CreateHardwareChooser(B_ALGORITHM_CHOOSER software, B_ALGORITHM_CHOOSER *chooser, B_ALGORITHM_CHOOSER extra,
  int (*GetType)(HARDWARE_TYPE **), POINTER params)
{
  HARDWARE_TYPE *type;
  DEVICE_NAME *device;
  int extraCount;
  POINTER handle;
  int count, deviceStatus, status, i, j, *index;
  HARDWARE_METHOD *last;
  B_ALGORITHM_METHOD *method;

  extraCount = 0;
  handle = NULL;
  count = 0;
  type = NULL;
  deviceStatus = 0;
  device = NULL;
  if (chooser == NULL)
    return (BE_INPUT_DATA);
  if (*chooser != NULL)
    return (BE_INPUT_DATA);
  if (GetType(&type) != 2)
    return (BE_ALG_OPERATION_UNKNOWN);
  do {
    if ((status = type->infoType.vTable->AddInfo(type, NULL, params)) != 0)
      break;
    if ((status = type->Open(&handle, params)) != 0)
      break;
    if ((deviceStatus = type->GetDevice(handle, &device)) != 0 && deviceStatus != BE_HARDWARE) {
      status = deviceStatus;
      break;
    }
    status = BE_METHOD_NOT_IN_CHOOSER;
    if ((count = CountMethods(software, extra, type, &extraCount)) == 0)
      break;
    status = 0;
  } while (0);
  if (status != 0) {
    type->Close(handle);
    return (status);
  }
  do {
    if ((status = NewChooser(chooser, count + extraCount, type, handle, device)) != 0)
      break;
    last = (HARDWARE_METHOD *)(*chooser)[count + extraCount - 2];
    if ((status = CopySoftwareIndex(last, count + extraCount, software, type)) != 0)
      break;
    index = ((HARDWARE_CTX *)last->hardware)->softwareIndex;
    i = 0;
    j = 0;
    method = software[j];
    if (method != NULL && method->type != &AM_FAUX_AIT)
      while (1) {
        (*chooser)[i++] = software[j];
        if (method->type == &type->infoType) {
          if ((status = InstallNewAM(*chooser, count + extraCount, i, (HARDWARE_METHOD *)method, deviceStatus, extra, (POINTER)GetType,
            params, (POINTER)method->type, &index[i])) != 0)
            break;
          i++;
        }
        j++;
        if (software[j] == NULL)
          break;
        method = software[j];
        if (method->type == &AM_FAUX_AIT)
          break;
      }
    if (status != 0)
      break;
    for (j = 0; j < extraCount; j++)
      (*chooser)[i++] = extra[j];
  } while (0);
  if (status != 0) {
    B_DestroyHardwareChooser(chooser);
    *chooser = NULL;
    return (status);
  }
  return (0);
}

int B_DestroyHardwareChooser(B_ALGORITHM_CHOOSER *chooser)
{
  B_ALGORITHM_CHOOSER list;
  HARDWARE_METHOD *method;
  HARDWARE_CTX *context;
  HARDWARE_TYPE *hardware;
  int count;

  count = 0;
  if ((list = *chooser) == NULL)
    return;
  if ((method = (HARDWARE_METHOD *)list[count]) != NULL)
    while (list[++count] != NULL)
      ;
  method = (HARDWARE_METHOD *)list[count - 1];
  if (method->method.type == &AM_FAUX_AIT) {
    context = (HARDWARE_CTX *)method->hardware;
    hardware = context->hardware;
    B_MemoryPoolDestructor(&context->pool);
    hardware->Close(context->handle);
    T_free((POINTER)method->hardware);
    T_free((POINTER)method);
    *chooser = NULL;
  }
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
