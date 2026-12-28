#include "bsafe.h"

/* AI_FeedbackCipher: a block cipher, a feedback mode and a padding, chosen by their names */

typedef struct {
  char *name;
  int id;
  B_ALGORITHM_INFO_TYPE *infoType;
  int unknownC;
} ATTRIBUTE;

typedef struct {
  char *encryptionMethodName;
  POINTER encryptionParams;
  char *feedbackMethodName;
  POINTER feedbackParams;
  char *paddingMethodName;
  POINTER paddingParams;
} B_BLK_CIPHER_W_FEEDBACK_PARAMS;

typedef struct {
  char *encryptionMethodName;
  POINTER encryptionParams;
  char *feedbackMethodName;
  POINTER feedbackParams;
  char *paddingMethodName;
  POINTER paddingParams;
  B_ALGORITHM_INFO_TYPE *encryptionType;
  B_ALGORITHM_INFO_TYPE *feedbackType;
  int paddingId;
  int feedbackId;
} FEEDBACK_CIPHER_INFO;

int GetInternalAttributes(ATTRIBUTE **, ATTRIBUTE **, char *);

static ATTRIBUTE AES = {"aes", 10, &AIT_AES_ECB, 0};
static ATTRIBUTE DES_A = {"des", 1, &AIT_DES, 0};
static ATTRIBUTE DESX = {"desx", 6, &AIT_DESX, 0};
static ATTRIBUTE DES_EDE_A = {"des_ede", 5, &AIT_DES_EDE, 0};
static ATTRIBUTE RC5 = {"rc5", 2, &AIT_RC5, 0};
static ATTRIBUTE RC5_64 = {"rc5_64", 8, &AIT_RC5_64, 0};
static ATTRIBUTE RC6 = {"rc6", 9, &AIT_RC6, 0};
static ATTRIBUTE RC2 = {"rc2", 3, &AIT_RC2, 0};
static ATTRIBUTE GENCRYPT = {"gencrypt", 7, &AIT_GenericCrypt, 0};

static ATTRIBUTE *ENCRYPTION_METHODS[] = {
  &DES_A, &DES_EDE_A, &DESX, &RC5, &RC2, &RC5_64, &RC6, &AES, &GENCRYPT, NULL
};

static ATTRIBUTE CBC = {"cbc", 1, &AIT_CBC, 0};
static ATTRIBUTE CBC_INTERLEAVED = {"cbc_interleaved", 2, &AIT_CBC_INTER_LEAVED, 0};
static ATTRIBUTE ECB = {"ecb", 3, &AIT_ECB, 0};
static ATTRIBUTE OFB = {"ofb", 4, &AIT_OFB, 0};
static ATTRIBUTE OFB_PIPELINED = {"ofb_pipelined", 5, &AIT_OFB_PIPELINED, 0};
static ATTRIBUTE CFB = {"cfb", 6, &AIT_CFB, 0};
static ATTRIBUTE CFB_PIPELINED = {"cfb_pipelined", 7, &AIT_CFB_PIPELINED, 0};

static ATTRIBUTE *FEEDBACK_METHODS[] = {
  &CBC, &ECB, &CBC_INTERLEAVED, &CFB, &CFB_PIPELINED, &OFB, &OFB_PIPELINED, NULL
};

static ATTRIBUTE NOPAD = {"nopad", 0, NULL, 0};
static ATTRIBUTE PAD = {"pad", 1, NULL, 0};
static ATTRIBUTE STREAM = {"stream", 2, NULL, 0};

static ATTRIBUTE *PADDING_METHODS[] = {
  &NOPAD, &PAD, &STREAM, NULL
};

int AI_FeedbackCipher(B_ALGORITHM_INFO_TYPE **infoType)
{
  *infoType = &AIT_FeedbackCipher;
  return (0);
}

static int FeedbackCipherAddInfo(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm, B_BLK_CIPHER_W_FEEDBACK_PARAMS *params)
{
  int status;
  ATTRIBUTE *encryption, *feedback, *padding;
  FEEDBACK_CIPHER_INFO *info;

  if ((status = GetInternalAttributes(&encryption, ENCRYPTION_METHODS, params->encryptionMethodName)) != 0)
    return (status);
  if ((status = GetInternalAttributes(&feedback, FEEDBACK_METHODS, params->feedbackMethodName)) != 0)
    return (status);
  if ((status = GetInternalAttributes(&padding, PADDING_METHODS, params->paddingMethodName)) != 0)
    return (status);
  if (padding->id == 2 && feedback->id != 6 && feedback->id != 7)
    return (513);
  if ((status = B_MemoryPoolAlloc(&algorithm->cache.pool, (POINTER *)&info, sizeof(*info))) != 0)
    return (status);
  info->paddingId = padding->id;
  if ((status = B_MemoryPoolAllocAndCopy(&algorithm->cache.pool, (POINTER *)&info->encryptionMethodName, (POINTER)params->encryptionMethodName,
    T_strlen(params->encryptionMethodName) + 1)) != 0)
    return (status);
  info->encryptionType = encryption->infoType;
  if ((status = encryption->infoType->vTable->AddInfo(encryption->infoType, algorithm, params->encryptionParams)) != 0)
    return (status);
  if ((status = B_InfoCacheFindInfo(&algorithm->cache, &info->encryptionParams, encryption->infoType)) != 0)
    return (status);
  if ((status = B_MemoryPoolAllocAndCopy(&algorithm->cache.pool, (POINTER *)&info->feedbackMethodName, (POINTER)params->feedbackMethodName,
    T_strlen(params->feedbackMethodName) + 1)) != 0)
    return (status);
  info->feedbackId = feedback->id;
  info->feedbackType = feedback->infoType;
  if ((status = feedback->infoType->vTable->AddInfo(feedback->infoType, algorithm, params->feedbackParams)) != 0)
    return (status);
  if ((status = B_InfoCacheFindInfo(&algorithm->cache, &info->feedbackParams, feedback->infoType)) != 0)
    return (status);
  if ((status = B_MemoryPoolAllocAndCopy(&algorithm->cache.pool, (POINTER *)&info->paddingMethodName, (POINTER)params->paddingMethodName,
    T_strlen(params->paddingMethodName) + 1)) != 0)
    return (status);
  algorithm->flags |= 8;
  return (B_InfoCacheAddInfo(&algorithm->cache, infoType, (POINTER)info));
}

static AH_FEEDBACK_CIPHER *FeedbackCipherNewHandler(B_ALGORITHM_INFO_TYPE *infoType, B_ALGORITHM *algorithm)
{
  FEEDBACK_CIPHER_INFO *info;

  if (B_InfoCacheFindInfo(&algorithm->cache, (POINTER *)&info, infoType) != 0)
    return (NULL);
  return (AHFeedbackCipherConstructor(NULL, &algorithm->error, info->encryptionType, info->encryptionParams, info->feedbackType,
    info->feedbackParams, info->paddingId, info->feedbackId));
}
