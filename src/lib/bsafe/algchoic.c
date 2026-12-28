#include "bsafe.h"

/* The first algorithm method of the chooser that is for this type and direction and whose initialization does not fail */
int AlgaChoiceChoose(void *handler, ALGA_CHOICE *choice, int encryptFlag, B_KEY *key, int unknown2C, B_ALGORITHM_CHOOSER chooser,
  A_SURRENDER_CTX *surrender)
{
  int status, overallStatus;
  POINTER keyInfo;

  overallStatus = BE_METHOD_NOT_IN_CHOOSER;
  for (; *chooser != NULL; chooser++) {
    if ((*chooser)->type == choice->type && (*chooser)->encryptFlag == encryptFlag) {
      if ((*chooser)->keyInfoType != NULL) {
        if ((status = B_KeyGetInfo(key, &keyInfo, (*chooser)->keyInfoType)) != 0) {
          if (status == BE_ALLOC || status == BE_HARDWARE || status == BE_CANCEL)
            return (status);
          overallStatus = status;
          continue;
        }
      }
      else
        keyInfo = NULL;
      if ((status = choice->InitAlga(choice, keyInfo, unknown2C, *chooser, ((AH_HANDLER *)handler)->algorithm, surrender)) != 0) {
        if (status == BE_ALLOC || status == BE_HARDWARE || status == BE_CANCEL)
          return (status);
        overallStatus = status;
        continue;
      }
      choice->alga = (*chooser)->alga;
      return (0);
    }
  }
  return (overallStatus);
}

int ConvertAlgaeError(int error)
{
  switch (error) {
    case 0:
      return (0);
    case 1:
      return (BE_CANCEL);
    case 2:
      return (BE_DATA);
    case 3:
      return (BE_EXPONENT_EVEN);
    case 17:
      return (547);
    case 4:
      return (BE_EXPONENT_LEN);
    case 18:
      return (BE_HARDWARE);
    case 5:
      return (BE_INPUT_DATA);
    case 6:
      return (BE_INPUT_LEN);
    case 13:
      return (BE_KEY_INFO);
    case 12:
      return (BE_KEY_LEN);
    case 7:
      return (533);
    case 11:
      return (BE_MODULUS_LEN);
    case 9:
      return (BE_NOT_SUPPORTED);
    case 10:
      return (BE_OUTPUT_LEN);
    case 15:
      return (BE_ALGORITHM_INFO);
    case 16:
      return (BE_ALLOC);
    case 19:
      return (550);
    case 20:
      return (551);
    default:
      return (BE_DATA);
  }
}
