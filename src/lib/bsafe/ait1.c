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

int AI_RC5_64(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_RC5_64;
  return (0);
}

int AIT_RC5_64AddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, A_RC5_PARAMS *info)
{
  int status;
  A_RC5_PARAMS *params;

  if (info->version > 16 || info->rounds > 255 || info->wordSizeInBits != 64)
    return (BE_WRONG_ALGORITHM_INFO);
  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&params, sizeof(*params))) != 0)
    return (status);
  params->version = info->version;
  params->rounds = info->rounds;
  params->wordSizeInBits = info->wordSizeInBits;
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)params));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE RC5_64_V_TABLE = {AIT_RC5_64AddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_RC5_64 = {&RC5_64_V_TABLE, 0, 0};

int AI_AES_ECB(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_AES_ECB;
  return (0);
}

int AI_AES128_ECB(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_AES128_ECB;
  return (0);
}

int AI_AES192_ECB(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_AES192_ECB;
  return (0);
}

int AI_AES256_ECB(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_AES256_ECB;
  return (0);
}

int AIT_AESAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, POINTER info)
{
  int status;
  unsigned int *blockLen;

  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&blockLen, sizeof(*blockLen))) != 0)
    return (status);
  *blockLen = 16;
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)blockLen));
}

static AH_FEEDBACK_CIPHER *AIT_AESNewHandler(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm)
{
  POINTER blockLen;

  if (B_InfoCacheFindInfo(&algorithm->cache, &blockLen, infoType) != 0)
    return (NULL);
  return (AHFeedbackCipherConstructor(NULL, &algorithm->error, infoType, NULL, &AIT_ECB, blockLen, 0, 3));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE AES_V_TABLE = {AIT_AESAddInfo, (AH_HANDLER *(*)())AIT_AESNewHandler, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_AES_ECB = {&AES_V_TABLE, 0, 0};
B_ALGORITHM_INFO_TYPE AIT_AES128_ECB = {&AES_V_TABLE, 0, 0};
B_ALGORITHM_INFO_TYPE AIT_AES192_ECB = {&AES_V_TABLE, 0, 0};
B_ALGORITHM_INFO_TYPE AIT_AES256_ECB = {&AES_V_TABLE, 0, 0};

int AI_CBC(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_CBC;
  return (0);
}

int AIT_CBCAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, ITEM *info)
{
  int status;
  ITEM *iv;
  INIT_VECTOR_INFO *initVector;

  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&iv, sizeof(*iv))) != 0)
    return (status);
  if ((status = B_MemoryPoolAllocAndCopy(&algorithm->cache.pool, &iv->data, info->data, info->len)) != 0)
    return (status);
  iv->len = info->len;
  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&initVector, sizeof(*initVector))) != 0)
    return (status);
  initVector->iv = iv;
  initVector->ReInit = AHFeedbackCipherReInitIV;
  if ((status = B_InfoCacheAddInfo(&algorithm->cache, &AIT_INIT_VECTOR, (POINTER)initVector)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)iv));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE CBC_V_TABLE = {AIT_CBCAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_CBC = {&CBC_V_TABLE, 0, 0};

int AI_CBC_IV8(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_CBC_IV8;
  return (0);
}

int AIT_CBC_IV8AddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, POINTER info)
{
  if (!(algorithm->flags & B_FLAG_CBC_IV8))
    return (BE_ALGORITHM_NOT_SET);
  T_memcpy(((AH_CBC_IV8 *)algorithm->handler)->iv, info, 8);
  ((AH_CBC_IV8 *)algorithm->handler)->unknown30 = algorithm;
  return (0);
}

static B_ALGORITHM_INFO_TYPE_V_TABLE CBC_IV8_V_TABLE = {AIT_CBC_IV8AddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_CBC_IV8 = {&CBC_IV8_V_TABLE, 0, 0};

int AI_CFB(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_CFB;
  return (0);
}

int AIT_CFBAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, CFB_INFO *info)
{
  int status;
  CFB_INFO *params;
  INIT_VECTOR_INFO *initVector;

  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&params, sizeof(*params))) != 0)
    return (status);
  if ((status = B_MemoryPoolAllocAndCopy(&algorithm->cache.pool, &params->iv, info->iv, info->ivLen)) != 0)
    return (status);
  params->ivLen = info->ivLen;
  params->transferSize = info->transferSize;
  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&initVector, sizeof(*initVector))) != 0)
    return (status);
  initVector->iv = (ITEM *)params;
  initVector->ReInit = AHFeedbackCipherReInitIV;
  if ((status = B_InfoCacheAddInfo(&algorithm->cache, &AIT_INIT_VECTOR, (POINTER)initVector)) != 0)
    return (status);
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)params));
}

static B_ALGORITHM_INFO_TYPE_V_TABLE CFB_V_TABLE = {AIT_CFBAddInfo, NULL, B_AlgorithmInfoTypeMakeError};

B_ALGORITHM_INFO_TYPE AIT_CFB = {&CFB_V_TABLE, 0, 0};

AH_CHOOSE_ENCRYPT *AITChooseEncryptNewHandler(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm)
{
  POINTER params;

  if (B_InfoCacheFindInfo(&algorithm->cache, &params, infoType) != 0)
    return (NULL);
  return (AHChooseEncryptConstructor2(NULL, &algorithm->error, infoType, params));
}

B_ALGORITHM_INFO_TYPE_V_TABLE AITChooseEncryptNull_V_TABLE = {
  AITNullAddInfo, (AH_HANDLER *(*)())AITChooseEncryptNewHandler, B_AlgorithmInfoTypeMakeError
};
