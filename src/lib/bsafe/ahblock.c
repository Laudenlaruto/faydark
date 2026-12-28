#include "bsafe.h"

/* Handlers that let the chooser pick the algorithm method: a block cipher, a whole encryption algorithm, a mode of a block cipher */

static int InitBlockCryptor(ALGA_CHOICE *, POINTER, int, B_ALGORITHM_METHOD *, B_INFO_CACHE *, A_SURRENDER_CTX *);

AH_CHOOSE_BLOCK_CRYPTOR *AHChooseBlockCryptorConstructor(AH_CHOOSE_BLOCK_CRYPTOR *handler, B_EXTENDED_ERROR *algorithm,
  B_ALGORITHM_INFO_TYPE *type, POINTER params)
{
  if (handler == NULL) {
    if ((handler = (AH_CHOOSE_BLOCK_CRYPTOR *)T_malloc(sizeof(*handler))) == NULL)
      return (handler);
  }
  handler->unknown0 = 0;
  handler->algorithm = algorithm;
  ResizeContextConstructor(&handler->choice.context);
  handler->choice.InitAlga = InitBlockCryptor;
  handler->choice.type = type;
  handler->choice.params = params;
  return (handler);
}

void AHChooseBlockCryptorDestructor(AH_CHOOSE_BLOCK_CRYPTOR *handler)
{
  ResizeContextDestructor(&handler->choice.context);
}

int AHChooseBlockCryptorGetBlockLen(AH_CHOOSE_BLOCK_CRYPTOR *handler, unsigned int *blockLen)
{
  int status;

  if ((status = ((ALGA_BLOCK *)handler->choice.alga)->GetBlockLen(handler->choice.context.context, blockLen)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

int AHChooseBlockCryptorEncryptInit(AH_CHOOSE_BLOCK_CRYPTOR *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  return (AlgaChoiceChoose(handler, &handler->choice, 1, key, 0, chooser, surrender));
}

int AHChooseBlockCryptorDecryptInit(AH_CHOOSE_BLOCK_CRYPTOR *handler, B_KEY *key, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  return (AlgaChoiceChoose(handler, &handler->choice, 0, key, 0, chooser, surrender));
}

static int InitBlockCryptor(ALGA_CHOICE *choice, POINTER keyInfo, int unknown2C, B_ALGORITHM_METHOD *method, B_INFO_CACHE *cache,
  A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int size;

  if ((status = ((ALGA_BLOCK *)method->alga)->Query(&size, keyInfo, choice->params)) != 0)
    return (ConvertAlgaeError(status));
  if ((status = ResizeContextMakeNewContext(&choice->context, size)) != 0)
    return (status);
  if (((ALGA_BLOCK *)method->alga)->SetContextDestructor != NULL) {
    if ((status = ((ALGA_BLOCK *)method->alga)->SetContextDestructor(&choice->context)) != 0)
      return (ConvertAlgaeError(status));
  }
  if ((status = ((ALGA_BLOCK *)method->alga)->Init(choice->context.context, keyInfo, choice->params, unknown2C, method, cache,
    surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}
