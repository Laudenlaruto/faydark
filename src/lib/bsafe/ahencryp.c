#include "bsafe.h"

static int InitEncrypt(ALGA_CHOICE *, POINTER, int, B_ALGORITHM_METHOD *, B_INFO_CACHE *, A_SURRENDER_CTX *);

static AH_ENCRYPT_DECRYPT_V_TABLE V_TABLE = {
  (void (*)())AHChooseEncryptDestructor, AHChooseEncryptGetBlockLen, AHChooseEncryptEncryptInit, AHChooseEncryptDecryptInit,
  AHChooseEncryptEncryptUpdate, AHChooseEncryptDecryptUpdate, AHChooseEncryptEncryptFinal, AHChooseEncryptDecryptFinal
};

AH_CHOOSE_ENCRYPT *AHChooseEncryptConstructor2(AH_CHOOSE_ENCRYPT *handler, B_EXTENDED_ERROR *algorithm, B_ALGORITHM_INFO_TYPE *type,
  POINTER params)
{
  if (handler == NULL) {
    if ((handler = (AH_CHOOSE_ENCRYPT *)T_malloc(sizeof(*handler))) == NULL)
      return (handler);
  }
  AHEncryptDecryptConstructor(&handler->handler, algorithm);
  ResizeContextConstructor(&handler->choice.context);
  handler->choice.InitAlga = InitEncrypt;
  handler->handler.vTable = &V_TABLE;
  handler->choice.type = type;
  handler->choice.params = params;
  handler->unknown2C = 0;
  return (handler);
}

void AHChooseEncryptDestructor(AH_CHOOSE_ENCRYPT *handler)
{
  ResizeContextDestructor(&handler->choice.context);
}

int AHChooseEncryptGetBlockLen(AH_CHOOSE_ENCRYPT *handler, unsigned int *blockLen)
{
  int status;

  if ((status = ((ALGA_ENCRYPT *)handler->choice.alga)->GetBlockLen(handler->choice.context.context, blockLen)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

int AHChooseEncryptEncryptInit(AH_CHOOSE_ENCRYPT *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgaChoiceChoose(handler, &handler->choice, 1, key, handler->unknown2C, chooser, surrender)) != 0)
    return (status);
  handler->handler.choice = &handler->choice;
  return (0);
}

int AHChooseEncryptDecryptInit(AH_CHOOSE_ENCRYPT *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = AlgaChoiceChoose(handler, &handler->choice, 0, key, handler->unknown2C, chooser, surrender)) != 0)
    return (status);
  handler->handler.choice = &handler->choice;
  return (0);
}

int AHChooseEncryptEncryptUpdate(AH_CHOOSE_ENCRYPT *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = ((ALGA_ENCRYPT *)handler->choice.alga)->Update(handler->choice.context.context, partOut, partOutLen, maxPartOutLen,
    partIn, partInLen, surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

int AHChooseEncryptDecryptUpdate(AH_CHOOSE_ENCRYPT *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  unsigned char *partIn, unsigned int partInLen, B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = ((ALGA_ENCRYPT *)handler->choice.alga)->Update(handler->choice.context.context, partOut, partOutLen, maxPartOutLen,
    partIn, partInLen, surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

int AHChooseEncryptEncryptFinal(AH_CHOOSE_ENCRYPT *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = ((ALGA_ENCRYPT *)handler->choice.alga)->Final(handler->choice.context.context, partOut, partOutLen, maxPartOutLen,
    surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

int AHChooseEncryptDecryptFinal(AH_CHOOSE_ENCRYPT *handler, unsigned char *partOut, unsigned int *partOutLen, unsigned int maxPartOutLen,
  B_ALGORITHM *random, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = ((ALGA_ENCRYPT *)handler->choice.alga)->Final(handler->choice.context.context, partOut, partOutLen, maxPartOutLen,
    surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

static int InitEncrypt(ALGA_CHOICE *choice, POINTER keyInfo, int unknown2C, B_ALGORITHM_METHOD *method, B_INFO_CACHE *cache,
  A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int size;

  if ((status = ((ALGA_ENCRYPT *)method->alga)->Query(&size, keyInfo, choice->params)) != 0)
    return (ConvertAlgaeError(status));
  if ((status = ResizeContextMakeNewContext(&choice->context, size)) != 0)
    return (status);
  if (((ALGA_ENCRYPT *)method->alga)->SetContextDestructor != NULL) {
    if ((status = ((ALGA_ENCRYPT *)method->alga)->SetContextDestructor(&choice->context)) != 0)
      return (ConvertAlgaeError(status));
  }
  if ((status = ((ALGA_ENCRYPT *)method->alga)->Init(choice->context.context, keyInfo, choice->params, unknown2C, method, cache,
    surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}
