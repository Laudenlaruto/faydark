#include "bsafe.h"

static AH_ENCRYPT_DECRYPT_V_TABLE FEEDBACK_V_TABLE;

/* A block cipher with a mode and padding */
AH_FEEDBACK_CIPHER *AHFeedbackCipherConstructor(AH_FEEDBACK_CIPHER *handler, B_EXTENDED_ERROR *algorithm, B_ALGORITHM_INFO_TYPE *cipherType,
  POINTER cipherParams, B_ALGORITHM_INFO_TYPE *feedbackType, POINTER feedbackParams, unsigned int padding, unsigned int mode)
{
  if (handler == NULL) {
    if ((handler = (AH_FEEDBACK_CIPHER *)T_malloc(sizeof(*handler))) == NULL)
      return (handler);
  }
  T_memset((POINTER)handler, 0, sizeof(*handler));
  AHEncryptDecryptConstructor(&handler->handler, algorithm);
  handler->handler.vTable = &FEEDBACK_V_TABLE;
  handler->padding = padding;
  handler->mode = mode;
  AHChooseFeedbackConstructor(&handler->feedback, algorithm, feedbackType, feedbackParams);
  AHChooseBlockCryptorConstructor(&handler->cryptor, algorithm, cipherType, cipherParams);
  return (handler);
}

void AHFeedbackCipherDestructor(AH_FEEDBACK_CIPHER *handler)
{
  AHChooseFeedbackDestructor(&handler->feedback);
  AHChooseBlockCryptorDestructor(&handler->cryptor);
  if (handler->buffer != NULL) {
    T_memset(handler->buffer, 0, 2 * handler->blockLen);
    T_free(handler->buffer);
  }
}

int AHFeedbackCipherGetBlockLen(AH_FEEDBACK_CIPHER *handler, unsigned int *blockLen)
{
  *blockLen = handler->blockLen;
  return (0);
}

int AHFeedbackCipherEncryptInit(AH_FEEDBACK_CIPHER *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int cipherBlockLen, feedbackBlockLen;

  if ((status = AHChooseBlockCryptorEncryptInit(&handler->cryptor, key, chooser, surrender)) != 0)
    return (status);
  if ((status = AHChooseBlockCryptorGetBlockLen(&handler->cryptor, &cipherBlockLen)) != 0)
    return (status);
  if ((status = AHChooseFeedbackEncryptInit(&handler->feedback, chooser, surrender)) != 0)
    return (status);
  if ((status = AHChooseFeedbackGetBlockLen(&handler->feedback, &feedbackBlockLen)) != 0)
    return (status);
  if (feedbackBlockLen != cipherBlockLen)
    return (BE_INPUT_DATA);

  if (handler->buffer != NULL) {
    T_memset(handler->buffer, 0, 2 * handler->blockLen);
    T_free(handler->buffer);
  }
  handler->blockLen = feedbackBlockLen;
  handler->buffer = T_malloc(2 * feedbackBlockLen);
  handler->bufferedLen = 0;
  if (handler->buffer == NULL)
    return (BE_ALLOC);
  return (status);
}

int AHFeedbackCipherDecryptInit(AH_FEEDBACK_CIPHER *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int cipherBlockLen, feedbackBlockLen;

  /* CFB and OFB only encrypt with the block cipher */
  if (handler->mode == 4 || handler->mode == 5 || handler->mode == 6 || handler->mode == 7) {
    if ((status = AHChooseBlockCryptorEncryptInit(&handler->cryptor, key, chooser, surrender)) != 0)
      return (status);
  }
  else {
    if ((status = AHChooseBlockCryptorDecryptInit(&handler->cryptor, key, chooser, surrender)) != 0)
      return (status);
  }
  if ((status = AHChooseBlockCryptorGetBlockLen(&handler->cryptor, &cipherBlockLen)) != 0)
    return (status);
  if ((status = AHChooseFeedbackDecryptInit(&handler->feedback, chooser, surrender)) != 0)
    return (status);
  if ((status = AHChooseFeedbackGetBlockLen(&handler->feedback, &feedbackBlockLen)) != 0)
    return (status);
  if (feedbackBlockLen != cipherBlockLen)
    return (BE_INPUT_DATA);

  if (handler->buffer != NULL) {
    T_memset(handler->buffer, 0, 2 * handler->blockLen);
    T_free(handler->buffer);
  }
  handler->blockLen = feedbackBlockLen;
  handler->buffer = T_malloc(2 * feedbackBlockLen);
  handler->bufferedLen = 0;
  if (handler->buffer == NULL)
    return (BE_ALLOC);
  return (status);
}

int AHFeedbackCipherEncryptUpdate(AH_FEEDBACK_CIPHER *handler, unsigned char *partOut, unsigned int *partOutLen,
  unsigned int maxPartOutLen, unsigned char *partIn, unsigned int partInLen, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int outLen, bufferedLen, blockLen, totalLen, wholeLen;
  unsigned char *in, *out;

  *partOutLen = 0;
  outLen = 0;
  bufferedLen = handler->bufferedLen;
  blockLen = handler->blockLen;
  if (handler->padding == 2) {
    if (maxPartOutLen < partInLen)
      return (BE_OUTPUT_LEN);
    return (AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context, partOut,
      partOutLen, partIn, partInLen, surrender));
  }
  totalLen = bufferedLen + partInLen;
  if (totalLen < blockLen) {
    T_memcpy(handler->buffer + bufferedLen, partIn, partInLen);
    handler->bufferedLen += partInLen;
    return (0);
  }
  wholeLen = (totalLen / blockLen) * blockLen;
  if (maxPartOutLen < wholeLen)
    return (BE_OUTPUT_LEN);
  out = partOut;
  outLen = 0;
  in = partIn;
  if (bufferedLen != 0) {
    in = handler->buffer;
    T_memcpy(in + bufferedLen, partIn, blockLen - bufferedLen);
    if ((status = AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context,
      out, &outLen, in, blockLen, surrender)) != 0)
      return (status);
    in = partIn + blockLen - bufferedLen;
    out += outLen;
    *partOutLen = outLen;
  }
  if (outLen < wholeLen) {
    if ((status = AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context,
      out, &outLen, in, wholeLen - outLen, surrender)) != 0)
      return (status);
    *partOutLen += outLen;
  }
  if (wholeLen < totalLen) {
    bufferedLen = totalLen - wholeLen;
    T_memcpy(handler->buffer, partIn + partInLen - bufferedLen, bufferedLen);
    handler->bufferedLen = bufferedLen;
  }
  else
    handler->bufferedLen = 0;
  return (0);
}

int AHFeedbackCipherEncryptFinal(AH_FEEDBACK_CIPHER *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int i, padLen;

  switch (handler->padding) {
    case 0:
      if (handler->bufferedLen != 0)
        return (BE_INPUT_LEN);
      *partOutLen = 0;
      break;
    case 1:
      if (maxPartOutLen < handler->blockLen)
        return (BE_INPUT_LEN);
      padLen = handler->blockLen - handler->bufferedLen;
      for (i = handler->bufferedLen; i < handler->blockLen; i++)
        handler->buffer[i] = (unsigned char)padLen;
      if ((status = AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context,
        partOut, partOutLen, handler->buffer, handler->blockLen, surrender)) != 0)
        return (status);
      handler->bufferedLen = 0;
      break;
    case 2:
      *partOutLen = 0;
      break;
    default:
      return (BE_NOT_SUPPORTED);
  }
  if ((status = AHChooseFeedbackFinal(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context)) != 0)
    return (status);
  return (0);
}

int AHFeedbackCipherDecryptUpdate(AH_FEEDBACK_CIPHER *handler, unsigned char *partOut, unsigned int *partOutLen,
  unsigned int maxPartOutLen, unsigned char *partIn, unsigned int partInLen, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int last;
  unsigned int outLen, bufferedLen, blockLen, totalLen, wholeLen;
  unsigned char *in, *out;

  *partOutLen = 0;
  outLen = 0;
  bufferedLen = handler->bufferedLen;
  blockLen = handler->blockLen;
  totalLen = bufferedLen + partInLen;
  if (handler->padding == 2) {
    if (maxPartOutLen < partInLen)
      return (BE_OUTPUT_LEN);
    return (AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context, partOut,
      partOutLen, partIn, partInLen, surrender));
  }
  /* with padding the last block has to wait for AHFeedbackCipherDecryptFinal */
  last = !handler->padding;
  if (totalLen <= blockLen - last) {
    T_memcpy(handler->buffer + bufferedLen, partIn, partInLen);
    handler->bufferedLen += partInLen;
    return (0);
  }
  last = (handler->padding != 0);
  wholeLen = totalLen - last;
  wholeLen = (wholeLen / blockLen) * blockLen;
  if (maxPartOutLen < wholeLen)
    return (BE_OUTPUT_LEN);
  out = partOut;
  outLen = 0;
  in = partIn;
  if (bufferedLen != 0) {
    in = handler->buffer;
    T_memcpy(in + bufferedLen, partIn, blockLen - bufferedLen);
    if ((status = AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context,
      out, &outLen, in, blockLen, surrender)) != 0)
      return (status);
    in = partIn + blockLen - bufferedLen;
    out += outLen;
    *partOutLen = outLen;
  }
  if (outLen < wholeLen) {
    if ((status = AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context,
      out, &outLen, in, wholeLen - outLen, surrender)) != 0)
      return (status);
    *partOutLen += outLen;
  }
  if (wholeLen < totalLen) {
    bufferedLen = totalLen - wholeLen;
    T_memcpy(handler->buffer, partIn + partInLen - bufferedLen, bufferedLen);
    handler->bufferedLen = bufferedLen;
  }
  else
    handler->bufferedLen = 0;
  return (0);
}

int AHFeedbackCipherDecryptFinal(AH_FEEDBACK_CIPHER *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int i, padLen;

  switch (handler->padding) {
    case 0:
      if (handler->bufferedLen != 0)
        return (BE_INPUT_LEN);
      *partOutLen = 0;
      break;
    case 1:
      if (handler->bufferedLen != handler->blockLen)
        return (BE_INPUT_LEN);
      if (maxPartOutLen < handler->bufferedLen)
        return (BE_OUTPUT_LEN);
      if ((status = AHChooseFeedbackUpdate(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context,
        partOut, partOutLen, handler->buffer, handler->bufferedLen, surrender)) != 0)
        return (status);
      padLen = partOut[*partOutLen - 1];
      if (padLen == 0 || padLen > handler->blockLen)
        return (BE_INPUT_DATA);
      for (i = handler->blockLen - padLen; i < handler->blockLen; i++) {
        if (partOut[i] != padLen)
          return (BE_INPUT_DATA);
      }
      *partOutLen -= padLen;
      handler->bufferedLen = 0;
      break;
    case 2:
      *partOutLen = 0;
      break;
    default:
      return (BE_NOT_SUPPORTED);
  }
  if ((status = AHChooseFeedbackFinal(&handler->feedback, handler->cryptor.choice.alga, handler->cryptor.choice.context.context)) != 0)
    return (status);
  return (0);
}

int AHFeedbackCipherReInitIV(AH_FEEDBACK_CIPHER *handler, ITEM *iv, ITEM *newIV)
{
  if (iv->len != newIV->len)
    return (BE_INPUT_LEN);
  T_memcpy(iv->data, newIV->data, iv->len);
  AHChooseFeedbackSetNewIVFlag(&handler->feedback);
  return (0);
}

static AH_ENCRYPT_DECRYPT_V_TABLE FEEDBACK_V_TABLE = {
  AHFeedbackCipherDestructor, AHFeedbackCipherGetBlockLen, AHFeedbackCipherEncryptInit, AHFeedbackCipherDecryptInit,
  AHFeedbackCipherEncryptUpdate, AHFeedbackCipherDecryptUpdate, AHFeedbackCipherEncryptFinal, AHFeedbackCipherDecryptFinal
};
