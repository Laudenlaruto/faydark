#include "bsafe.h"

static int InitFeedback(ALGA_CHOICE *, POINTER, int, B_ALGORITHM_METHOD *, B_INFO_CACHE *, A_SURRENDER_CTX *);

AH_CHOOSE_FEEDBACK *AHChooseFeedbackConstructor(AH_CHOOSE_FEEDBACK *handler, B_EXTENDED_ERROR *algorithm, B_ALGORITHM_INFO_TYPE *type,
  POINTER params)
{
  if (handler == NULL) {
    if ((handler = (AH_CHOOSE_FEEDBACK *)T_malloc(sizeof(*handler))) == NULL)
      return (handler);
  }
  handler->unknown0 = 0;
  handler->algorithm = algorithm;
  ResizeContextConstructor(&handler->choice.context);
  handler->choice.InitAlga = InitFeedback;
  handler->choice.type = type;
  handler->choice.params = params;
  handler->newIV = 0;
  return (handler);
}

void AHChooseFeedbackDestructor(AH_CHOOSE_FEEDBACK *handler)
{
  ResizeContextDestructor(&handler->choice.context);
}

int AHChooseFeedbackGetBlockLen(AH_CHOOSE_FEEDBACK *handler, unsigned int *blockLen)
{
  int status;

  if ((status = ((ALGA_FEEDBACK *)handler->choice.alga)->GetBlockLen(handler->choice.context.context, blockLen)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

int AHChooseFeedbackEncryptInit(AH_CHOOSE_FEEDBACK *handler, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  return (AlgaChoiceChoose(handler, &handler->choice, 1, NULL, 0, chooser, surrender));
}

int AHChooseFeedbackDecryptInit(AH_CHOOSE_FEEDBACK *handler, B_ALGORITHM_CHOOSER chooser, A_SURRENDER_CTX *surrender)
{
  return (AlgaChoiceChoose(handler, &handler->choice, 0, NULL, 0, chooser, surrender));
}

int AHChooseFeedbackUpdate(AH_CHOOSE_FEEDBACK *handler, void *cryptor, POINTER cryptorContext, unsigned char *partOut,
  unsigned int *partOutLen, unsigned char *partIn, unsigned int partInLen, A_SURRENDER_CTX *surrender)
{
  int status;

  if ((status = ((ALGA_FEEDBACK *)handler->choice.alga)->Update(handler->choice.context.context, cryptor, cryptorContext, partOut,
    partOutLen, partIn, partInLen, surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

void AHChooseFeedbackSetNewIVFlag(AH_CHOOSE_FEEDBACK *handler)
{
  handler->newIV = 1;
}

int AHChooseFeedbackFinal(AH_CHOOSE_FEEDBACK *handler, void *cryptor, POINTER cryptorContext)
{
  int status;

  if (handler->newIV == 1) {
    if ((status = ((ALGA_FEEDBACK *)handler->choice.alga)->ResetIV(handler->choice.context.context, handler->choice.params)) != 0)
      return (ConvertAlgaeError(status));
  }
  handler->newIV = 0;
  if ((status = ((ALGA_FEEDBACK *)handler->choice.alga)->Final(handler->choice.context.context, cryptor, cryptorContext)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}

static int InitFeedback(ALGA_CHOICE *choice, POINTER keyInfo, int unknown2C, B_ALGORITHM_METHOD *method, B_INFO_CACHE *cache,
  A_SURRENDER_CTX *surrender)
{
  int status;
  unsigned int size;

  if ((status = ((ALGA_FEEDBACK *)method->alga)->Query(&size, keyInfo, choice->params)) != 0)
    return (ConvertAlgaeError(status));
  if ((status = ResizeContextMakeNewContext(&choice->context, size)) != 0)
    return (status);
  if (((ALGA_FEEDBACK *)method->alga)->SetContextDestructor != NULL) {
    if ((status = ((ALGA_FEEDBACK *)method->alga)->SetContextDestructor(&choice->context)) != 0)
      return (ConvertAlgaeError(status));
  }
  if ((status = ((ALGA_FEEDBACK *)method->alga)->Init(choice->context.context, keyInfo, choice->params, unknown2C, method, cache,
    surrender)) != 0)
    return (ConvertAlgaeError(status));
  return (0);
}
