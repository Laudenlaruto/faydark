#include "bsafe.h"

/* Algorithm info types: AI_<name> gives the type; its table says how information is added to an algorithm object, and which handler
 * the information asks for */

typedef struct {
  unsigned int version;
  unsigned int rounds;
  unsigned int wordSizeInBits;
  unsigned int unknownC;
} A_RC5_PARAMS;

typedef struct {
  ITEM *iv;
  int (*ReInit)();
} INIT_VECTOR_INFO;

typedef struct {
  unsigned char *iv;
  unsigned int ivLen;
  unsigned int transferSize;
} CFB_INFO;

int AI_DES(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_DES;
  return (0);
}

B_ALGORITHM_INFO_TYPE AIT_DES = {&AITChooseEncryptNull_V_TABLE, 0, 0};

int AI_DESX(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_DESX;
  return (0);
}

B_ALGORITHM_INFO_TYPE AIT_DESX = {&AITChooseEncryptNull_V_TABLE, 0, 0};

int AI_ECB(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_ECB;
  return (0);
}

static int AIT_ECBAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, POINTER info)
{
  int status;
  unsigned int *blockLen;

  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&blockLen, sizeof(*blockLen))) != 0)
    return (status);
  T_memcpy((POINTER)blockLen, info, sizeof(*blockLen));
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)blockLen));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE ECB_V_TABLE = {AIT_ECBAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_ECB = {&ECB_V_TABLE, 0, 0};

int AI_ECAcceleratorTable(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_ECAcceleratorTable;
  return (0);
}

int AIT_ECAcceleratorTableAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, ITEM *info)
{
  int status;
  POINTER old;
  ITEM **pointer, *table;

  if (B_InfoCacheFindInfo(&algorithm->cache, &old, &AIT_ECAcceleratorTable) != 0) {
    if (B_InfoCacheFindInfo(&algorithm->cache, (POINTER *)&pointer, &AIT_ECAcceleratorTablePointer) != 0)
      return (BE_ALGORITHM_NOT_SET);
    if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&table, sizeof(*table))) != 0)
      return (status);
    table->len = info->len;
    *pointer = table;
    if ((status = B_MemoryPoolAllocAndCopy(&algorithm->cache.pool, &table->data, info->data, table->len)) != 0)
      return (status);
    algorithm->flags &= ~B_FLAG_EC_TABLE;
    return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)table));
  }
  return (0);
}

static B_ALGORITHM_INFO_TYPE_V_TABLE EC_V_TABLE = {AIT_ECAcceleratorTableAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_ECAcceleratorTable = {&EC_V_TABLE, 0, 0};

B_ALGORITHM_INFO_TYPE AIT_ECAcceleratorTablePointer = {NULL, 0, 0};

int AI_DES_EDE(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_DES_EDE;
  return (0);
}

B_ALGORITHM_INFO_TYPE AIT_DES_EDE = {&AITChooseEncryptNull_V_TABLE, 0, 0};

int AI_GenericCrypt(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_GenericCrypt;
  return (0);
}

int AIT_GenericCryptAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, ITEM *info)
{
  int status;
  ITEM *item;

  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&item, sizeof(*item))) != 0)
    return (status);
  if ((status = B_MemoryPoolAllocAndCopy(&algorithm->cache.pool, &item->data, info->data, info->len)) != 0)
    return (status);
  item->len = info->len;
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)item));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE GenericCrypt_V_TABLE = {AIT_GenericCryptAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_GenericCrypt = {&GenericCrypt_V_TABLE, 0, 0};

int AI_CBC_INTER_LEAVED(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_CBC_INTER_LEAVED;
  return (0);
}

static B_ALGORITHM_INFO_TYPE_V_TABLE CBC_INTER_LEAVED_V_TABLE = {AIT_CBCAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_CBC_INTER_LEAVED = {&CBC_INTER_LEAVED_V_TABLE, 0, 0};

int B_AlgorithmInfoTypeMakeError()
{
  return (BE_WRONG_ALGORITHM_INFO);
}

int AITNullAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, POINTER info)
{
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, NULL));
}

int AI_OFB(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_OFB;
  return (0);
}

static B_ALGORITHM_INFO_TYPE_V_TABLE OFB_V_TABLE = {AIT_CBCAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_OFB = {&OFB_V_TABLE, 0, 0};

int AI_CFB_PIPELINED(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_CFB_PIPELINED;
  return (0);
}

static B_ALGORITHM_INFO_TYPE_V_TABLE CFB_PIPELINED_V_TABLE = {AIT_CFBAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_CFB_PIPELINED = {&CFB_PIPELINED_V_TABLE, 0, 0};

int AI_OFB_PIPELINED(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_OFB_PIPELINED;
  return (0);
}

static B_ALGORITHM_INFO_TYPE_V_TABLE OFB_PIPELINED_V_TABLE = {AIT_CBCAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_OFB_PIPELINED = {&OFB_PIPELINED_V_TABLE, 0, 0};

int AI_RC2(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_RC2;
  return (0);
}

int AIT_RC2AddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, unsigned int *info)
{
  int status;
  unsigned int *effectiveKeyBits;

  if (*info > 1024)
    return (BE_ALGORITHM_INFO);
  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&effectiveKeyBits, sizeof(*effectiveKeyBits))) != 0)
    return (status);
  *effectiveKeyBits = *info;
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)effectiveKeyBits));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE RC2_V_TABLE = {AIT_RC2AddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_RC2 = {&RC2_V_TABLE, 0, 0};

int AI_RC5(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_RC5;
  return (0);
}

int AIT_RC5AddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, A_RC5_PARAMS *info)
{
  int status;
  A_RC5_PARAMS *params;

  if (info->version > 16 || info->rounds > 255 || info->wordSizeInBits != 32)
    return (BE_WRONG_ALGORITHM_INFO);
  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&params, sizeof(*params))) != 0)
    return (status);
  params->version = info->version;
  params->rounds = info->rounds;
  params->wordSizeInBits = info->wordSizeInBits;
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)params));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE RC5_V_TABLE = {AIT_RC5AddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_RC5 = {&RC5_V_TABLE, 0, 0};

int AI_RC6(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_RC6;
  return (0);
}

int AIT_RC6AddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, unsigned int *info)
{
  int status;
  unsigned int rounds, *params;

  rounds = *info;
  if (rounds != 20)
    return (BE_WRONG_ALGORITHM_INFO);
  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&params, 8)) != 0)
    return (status);
  *params = rounds;
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)params));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE RC6_V_TABLE = {AIT_RC6AddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_RC6 = {&RC6_V_TABLE, 0, 0};

int AI_PKCS_RSAPublic(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_PKCS_RSAPublic;
  return (0);
}

AH_HANDLER *AIT_PKCS_RSAPublicNewHandler(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm)
{
  AH_RSA_ENCRYPTION *handler;

  handler = AH_RSAEncrypPublicConstructor(NULL, &algorithm->error);
  if (handler != NULL)
    handler->base.unknown2C = 241;
  return (&handler->base.handler);
}

static B_ALGORITHM_INFO_TYPE_V_TABLE PKCS_RSAPublic_V_TABLE = {AITNullAddInfo, AIT_PKCS_RSAPublicNewHandler, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_PKCS_RSAPublic = {&PKCS_RSAPublic_V_TABLE, 0, 0};

int AI_RSAPublic(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_RSAPublic;
  return (0);
}

B_ALGORITHM_INFO_TYPE AIT_RSAPublic = {&AITChooseEncryptNull_V_TABLE, 0, 0};

int AI_RESET_IV(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_RESET_IV;
  return (0);
}

int AIT_RESET_IVAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, ITEM *info)
{
  int status;
  INIT_VECTOR_INFO *initVector;

  if (!(algorithm->flags & B_FLAG_RESET_IV))
    return (BE_ALGORITHM_NOT_SET);
  if ((status = B_InfoCacheFindInfo(&algorithm->cache, (POINTER *)&initVector, &AIT_INIT_VECTOR)) != 0)
    return (status);
  return (initVector->ReInit(algorithm->handler, initVector->iv, info));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE RESET_IV_V_TABLE = {AIT_RESET_IVAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_RESET_IV = {&RESET_IV_V_TABLE, 0, 0};

B_ALGORITHM_INFO_TYPE AIT_INIT_VECTOR = {NULL, 0, 0};
