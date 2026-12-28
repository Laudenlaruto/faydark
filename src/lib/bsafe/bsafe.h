/* RSA BSAFE Crypto-C as it is in the game: decompiled, no source of it is public. The names of the functions are retail's, those of
 * the types and members are chosen here (README.md). */
#ifndef BSAFE_H
#define BSAFE_H

typedef unsigned char *POINTER;
typedef unsigned short UINT2;
typedef unsigned int UINT4;

#define NULL_PTR ((void *)0)
#define NULL ((void *)0)

/* errors of the B_ functions */
#define BE_ALGORITHM_ALREADY_SET 512
#define BE_ALGORITHM_INFO 513
#define BE_ALGORITHM_NOT_INITIALIZED 514
#define BE_ALGORITHM_NOT_SET 515
#define BE_ALGORITHM_OBJ 516
#define BE_ALG_OPERATION_UNKNOWN 517
#define BE_ALLOC 518
#define BE_CANCEL 519
#define BE_DATA 520
#define BE_EXPONENT_EVEN 521
#define BE_EXPONENT_LEN 522
#define BE_HARDWARE 523
#define BE_INPUT_DATA 524
#define BE_INPUT_LEN 525
#define BE_KEY_ALREADY_SET 526
#define BE_KEY_INFO 527
#define BE_KEY_LEN 528
#define BE_KEY_NOT_SET 529
#define BE_KEY_OBJ 530
#define BE_KEY_OPERATION_UNKNOWN 531
#define BE_MODULUS_LEN 534
#define BE_NOT_SUPPORTED 535
#define BE_OUTPUT_LEN 536
#define BE_RANDOM_NOT_INITIALIZED 538
#define BE_RANDOM_OBJ 539
#define BE_WRONG_ALGORITHM_INFO 541
#define BE_WRONG_KEY_INFO 542
#define BE_METHOD_NOT_IN_CHOOSER 545

/* errors of the algorithms, ConvertAlgaeError() makes the ones above of them */
#define AE_CANCEL 1
#define AE_DATA 2
#define AE_EXPONENT_EVEN 3
#define AE_EXPONENT_LEN 4
#define AE_INPUT_DATA 5
#define AE_INPUT_LEN 6
#define AE_MODULUS_7 7
#define AE_NOT_SUPPORTED 9
#define AE_OUTPUT_LEN 10
#define AE_MODULUS_LEN 11
#define AE_KEY_LEN 12
#define AE_KEY_INFO 13
#define AE_ALGORITHM_INFO 15
#define AE_ALLOC 16
#define AE_HARDWARE 18

typedef struct {
  unsigned char *data;
  unsigned int len;
} ITEM;

typedef struct {
  int (*Surrender)(POINTER);
  POINTER handle;
  POINTER reserved;
} A_SURRENDER_CTX;

/* a list of allocated objects, freed together */
typedef struct {
  POINTER object;
  unsigned int size;
  void (*DeleteFunction)();             /* NULL: cleared and freed */
} B_ALLOCED_OBJECT;

typedef struct {
  unsigned int count;
  unsigned int max;
  B_ALLOCED_OBJECT *list;
} B_MEMORY_POOL;

typedef struct {
  struct B_INFO_TYPE *type;
  POINTER info;
} B_INFO;

typedef struct {
  B_MEMORY_POOL pool;
  unsigned int count;
  B_INFO *list;
} B_INFO_CACHE;

typedef struct {
  POINTER context;
  unsigned int size;
  void (*Destructor)();
} RESIZE_CONTEXT;

typedef struct {
  POINTER algorithmMethod;
  int unknown4;
  RESIZE_CONTEXT context;
} B_EXTENDED_ERROR;

typedef struct {
  B_INFO_CACHE cache;
  B_EXTENDED_ERROR error;
} B_KEY;

typedef struct {
  B_INFO_CACHE cache;
  B_EXTENDED_ERROR error;
  struct AH_HANDLER *handler;
  unsigned int flags;
} B_ALGORITHM;

#define B_FLAG_INITIALIZED 0x01
#define B_FLAG_CBC_IV8 0x02             /* one more information may still be set: */
#define B_FLAG_EC_TABLE 0x04
#define B_FLAG_RESET_IV 0x08

typedef struct KEY_WRAP {
  B_KEY key;
  POINTER typeTag;
  struct KEY_WRAP *self;
} KEY_WRAP, *B_KEY_OBJ;

typedef struct ALGORITHM_WRAP {
  B_ALGORITHM algorithm;
  POINTER typeTag;
  struct ALGORITHM_WRAP *self;
} ALGORITHM_WRAP, *B_ALGORITHM_OBJ;

/* algorithm info types (AIT_...) */
typedef struct {
  int (*AddInfo)();
  struct AH_HANDLER *(*NewHandler)();
  int (*MakeInfo)();
} B_ALGORITHM_INFO_TYPE_V_TABLE;

typedef struct B_ALGORITHM_INFO_TYPE {
  B_ALGORITHM_INFO_TYPE_V_TABLE *vTable;
  POINTER unknown4;
  POINTER unknown8;
} B_ALGORITHM_INFO_TYPE;

/* key info types (KIT_...) */
typedef struct {
  int (*AddInfo)();
  int (*MakeInfo)();
} B_KEY_INFO_TYPE;

typedef int (*B_INFO_TYPE)(void *);     /* AI_... and KI_...: give the type */

/* what an algorithm is made of: algorithm methods (AM_...) */
typedef struct {
  B_ALGORITHM_INFO_TYPE *type;
  int encryptFlag;
  B_KEY_INFO_TYPE *keyInfoType;
  void *alga;                           /* the table of the algorithm's functions */
} B_ALGORITHM_METHOD, **B_ALGORITHM_CHOOSER;

typedef struct ALGA_CHOICE {
  void *alga;
  B_ALGORITHM_INFO_TYPE *type;
  POINTER params;
  int (*InitAlga)();
  RESIZE_CONTEXT context;
} ALGA_CHOICE;

/* encryption algorithm */
typedef struct {
  int (*Query)();
  int (*Init)();
  int (*Update)();
  int (*Final)();
  int (*GetMaxOutputLen)();
  int (*GetBlockLen)();
  int (*SetContextDestructor)();
} ALGA_ENCRYPT;

/* one block of a cipher */
typedef struct {
  int (*Query)();
  int (*Init)();
  int (*Encrypt)();
  int (*Decrypt)();
  int (*GetBlockLen)();
  int (*SetContextDestructor)();
} ALGA_BLOCK;

/* mode of a block cipher */
typedef struct {
  int (*Query)();
  int (*Init)();
  int (*ResetIV)();
  int (*Update)();
  int (*Final)();
  int (*GetBlockLen)();
  int (*SetContextDestructor)();
} ALGA_FEEDBACK;

/* algorithm handlers */
typedef struct AH_HANDLER {
  void (*Destructor)();                 /* also says which kind of handler it is */
  B_EXTENDED_ERROR *algorithm;
  ALGA_CHOICE *choice;
  void *vTable;
} AH_HANDLER;

typedef struct {
  void (*Destructor)();
  int (*GetBlockLen)();
  int (*EncryptInit)();
  int (*DecryptInit)();
  int (*EncryptUpdate)();
  int (*DecryptUpdate)();
  int (*EncryptFinal)();
  int (*DecryptFinal)();
} AH_ENCRYPT_DECRYPT_V_TABLE;

typedef struct {
  void (*Destructor)();
  int (*RandomInit)();
  int (*RandomUpdate)();
  int (*GenerateRandomBytes)();
} AH_RANDOM_V_TABLE;

typedef struct {
  AH_HANDLER handler;
  ALGA_CHOICE choice;
  int unknown2C;
} AH_CHOOSE_ENCRYPT;

typedef struct {
  int unknown0;
  B_ALGORITHM *algorithm;
  int unknown8;
  ALGA_CHOICE choice;
} AH_CHOOSE_BLOCK_CRYPTOR;

typedef struct {
  int unknown0;
  B_ALGORITHM *algorithm;
  int unknown8;
  ALGA_CHOICE choice;
  int newIV;
} AH_CHOOSE_FEEDBACK;

typedef struct {
  AH_HANDLER handler;
  AH_CHOOSE_FEEDBACK feedback;
  AH_CHOOSE_BLOCK_CRYPTOR cryptor;
  unsigned int padding;
  unsigned int mode;
  unsigned int bufferedLen;
  unsigned char *buffer;
  unsigned int blockLen;
} AH_FEEDBACK_CIPHER;

typedef struct {
  AH_HANDLER handler;
  unsigned char unknown10[32];
  B_ALGORITHM *unknown30;
  unsigned char iv[8];
} AH_CBC_IV8;

typedef struct {
  int (*Encode)();
  int (*Decode)();
} AH_RSA_PADDING;

typedef struct {
  AH_CHOOSE_ENCRYPT base;
  unsigned char *block;
  unsigned int blockLen;
  unsigned int inputLen;
  unsigned int maxInputLen;
  AH_RSA_PADDING *paddingMethod;
} AH_RSA_ENCRYPTION;

extern B_ALGORITHM_INFO_TYPE AIT_RC5_64, AIT_AES_ECB, AIT_AES128_ECB, AIT_AES192_ECB, AIT_AES256_ECB, AIT_CBC, AIT_CBC_IV8, AIT_CFB,
  AIT_FeedbackCipher, AIT_DES, AIT_DESX, AIT_ECB, AIT_ECAcceleratorTable, AIT_ECAcceleratorTablePointer, AIT_DES_EDE,
  AIT_GenericCrypt, AIT_CBC_INTER_LEAVED, AIT_OFB, AIT_CFB_PIPELINED, AIT_OFB_PIPELINED, AIT_RC2, AIT_RC5, AIT_RC6,
  AIT_PKCS_RSAPublic, AIT_RSAPublic, AIT_RESET_IV, AIT_INIT_VECTOR, AM_FAUX_AIT;
extern B_ALGORITHM_INFO_TYPE_V_TABLE AITChooseEncryptNull_V_TABLE;
extern B_ALGORITHM_INFO_TYPE AM_FAUX_AIT;

extern B_KEY_INFO_TYPE KITItem, KIT_8Byte, KIT_24Byte, KIT_DES8, KIT_PKCS_RSAPrivate, KIT_PKCS_RSAMultiPrimePrivate, KIT_RSAPublicBER,
  KIT_RSAPublic;
extern int DEVICE_NAME_FLAG;

#ifndef T_FUNCTIONS_UNDECLARED
POINTER T_malloc(unsigned int);
POINTER T_realloc(POINTER, unsigned int);
void T_free(POINTER);
void T_memset(POINTER, int, unsigned int);
void T_memcpy(POINTER, POINTER, unsigned int);
void T_memmove(POINTER, POINTER, unsigned int);
int T_memcmp(POINTER, POINTER, unsigned int);
unsigned int T_strlen(char *);
void T_strcpy(char *, char *);
int T_strcmp(char *, char *);
#endif

void B_MemoryPoolConstructor(B_MEMORY_POOL *);
void B_MemoryPoolDestructor(B_MEMORY_POOL *);
void B_MemoryPoolReset(B_MEMORY_POOL *);
int B_MemoryPoolAlloc(B_MEMORY_POOL *, POINTER *, unsigned int);
int B_MemoryPoolAllocAndCopy(B_MEMORY_POOL *, POINTER *, POINTER, unsigned int);
int B_MemoryPoolAdoptData(B_MEMORY_POOL *, POINTER *, unsigned int);
int B_MemoryPoolAdoptHelper(B_MEMORY_POOL *, POINTER, unsigned int, void (*)());
int B_MemoryPoolRealloc(B_MEMORY_POOL *, POINTER *, unsigned int);
void B_MemoryPoolFree(B_MEMORY_POOL *, POINTER *);
B_ALLOCED_OBJECT *B_MemoryPoolFindAllocedObject(B_MEMORY_POOL *, POINTER);

int U_MemPoolCreate(B_MEMORY_POOL **);
int U_MemPoolDestroy(B_MEMORY_POOL **);
int U_MemPoolZeroAndDestroy(B_MEMORY_POOL **);
void U_MemPoolReset(B_MEMORY_POOL *, int);
int U_MemPoolMalloc(B_MEMORY_POOL *, unsigned int, POINTER *);
int U_MemPoolMallocAndZero(B_MEMORY_POOL *, unsigned int, POINTER *);
int U_MemPoolMallocAndCopy(B_MEMORY_POOL *, unsigned int, POINTER, POINTER *);
int U_MemPoolAdoptBuffer(B_MEMORY_POOL *, unsigned int, POINTER);
int U_MemPoolRealloc(B_MEMORY_POOL *, unsigned int, POINTER *);
int U_MemPoolZeroAndFree(B_MEMORY_POOL *, POINTER *);
int U_MemPoolFree(B_MEMORY_POOL *, POINTER *);
int U_MemPoolAdoptObject(B_MEMORY_POOL *, POINTER, void (*)());

void B_InfoCacheConstructor(B_INFO_CACHE *);
int B_InfoCacheAddInfo(B_INFO_CACHE *, void *, POINTER);
int B_InfoCacheFindInfo(B_INFO_CACHE *, POINTER *, void *);
void B_InfoCacheReset(B_INFO_CACHE *);

void B_ExtendedErrorConstructor(B_EXTENDED_ERROR *);
void B_ExtendedErrorDestructor(B_EXTENDED_ERROR *);

int B_KeySetInfo(B_KEY *, B_KEY_INFO_TYPE *, POINTER);
int B_KeyGetInfo(B_KEY *, POINTER *, B_KEY_INFO_TYPE *);
int B_KeyAddItemInfo(B_KEY *, unsigned char *, unsigned int);

void B_AlgorithmConstructor(B_ALGORITHM *);
void B_AlgorithmDestructor(B_ALGORITHM *);
int B_AlgorithmCheckType(B_ALGORITHM *, void (*)());
int B_AlgorithmCheckTypeAndInitFlag(B_ALGORITHM *, void (*)());
int B_AlgorithmSetInfo(B_ALGORITHM *, B_ALGORITHM_INFO_TYPE *, POINTER);
int B_AlgorithmGetInfo(B_ALGORITHM *, POINTER *, B_ALGORITHM_INFO_TYPE *);
int B_AlgorithmEncryptInit(B_ALGORITHM *, B_KEY *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int B_AlgorithmDecryptInit(B_ALGORITHM *, B_KEY *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int B_AlgorithmEncryptUpdate(B_ALGORITHM *, unsigned char *, unsigned int *, unsigned int, unsigned char *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
int B_AlgorithmDecryptUpdate(B_ALGORITHM *, unsigned char *, unsigned int *, unsigned int, unsigned char *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
int B_AlgorithmEncryptFinal(B_ALGORITHM *, unsigned char *, unsigned int *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
int B_AlgorithmDecryptFinal(B_ALGORITHM *, unsigned char *, unsigned int *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
int B_AlgorithmGenerateRandomBytes(B_ALGORITHM *, unsigned char *, unsigned int, A_SURRENDER_CTX *);
int B_AlgorithmInfoTypeMakeError();
int AITNullAddInfo();
int AIT_CBCAddInfo();
int AIT_CFBAddInfo();
int B_KeyInfoTypeMakeError();
unsigned int B_IntegerBits(unsigned char *, unsigned int);
int B_ItemEqual(ITEM *, ITEM *);

typedef struct {
  UINT4 subkeys[32];
} DES_CTX;

int DESEncryptInit(DES_CTX *, unsigned char *);
int DESDecryptInit(DES_CTX *, unsigned char *);
int DES(DES_CTX *, POINTER, POINTER);       /* context, output, input */
int DES_EDE(DES_CTX *, POINTER, POINTER);
void SetDESParity(unsigned char *);
int CheckDESParity(unsigned char *);
unsigned int A_IntegerBits(unsigned char *, unsigned int);

int AlgorithmWrapCheck(ALGORITHM_WRAP *);
int RandomAlgorithmCheck(ALGORITHM_WRAP *);
int KeyWrapCheck(KEY_WRAP *);
int SetDeviceName(B_ALGORITHM *, B_ALGORITHM_INFO_TYPE *, int, void *, B_ALGORITHM_CHOOSER);

void ResizeContextConstructor(RESIZE_CONTEXT *);
void ResizeContextDestructor(RESIZE_CONTEXT *);
int ResizeContextMakeNewContext(RESIZE_CONTEXT *, unsigned int);
int AlgaChoiceChoose(void *, ALGA_CHOICE *, int, B_KEY *, int, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int ConvertAlgaeError(int);

void AHEncryptDecryptConstructor(AH_HANDLER *, B_EXTENDED_ERROR *);
AH_CHOOSE_ENCRYPT *AHChooseEncryptConstructor2(AH_CHOOSE_ENCRYPT *, B_EXTENDED_ERROR *, B_ALGORITHM_INFO_TYPE *, POINTER);
void AHChooseEncryptDestructor(AH_CHOOSE_ENCRYPT *);
int AHChooseEncryptGetBlockLen(AH_CHOOSE_ENCRYPT *, unsigned int *);
int AHChooseEncryptEncryptInit(AH_CHOOSE_ENCRYPT *, B_KEY *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int AHChooseEncryptDecryptInit(AH_CHOOSE_ENCRYPT *, B_KEY *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int AHChooseEncryptEncryptUpdate(AH_CHOOSE_ENCRYPT *, unsigned char *, unsigned int *, unsigned int, unsigned char *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
int AHChooseEncryptDecryptUpdate(AH_CHOOSE_ENCRYPT *, unsigned char *, unsigned int *, unsigned int, unsigned char *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
int AHChooseEncryptEncryptFinal(AH_CHOOSE_ENCRYPT *, unsigned char *, unsigned int *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
int AHChooseEncryptDecryptFinal(AH_CHOOSE_ENCRYPT *, unsigned char *, unsigned int *, unsigned int, B_ALGORITHM *, A_SURRENDER_CTX *);
AH_CHOOSE_BLOCK_CRYPTOR *AHChooseBlockCryptorConstructor(AH_CHOOSE_BLOCK_CRYPTOR *, B_EXTENDED_ERROR *, B_ALGORITHM_INFO_TYPE *, POINTER);
void AHChooseBlockCryptorDestructor(AH_CHOOSE_BLOCK_CRYPTOR *);
int AHChooseBlockCryptorGetBlockLen(AH_CHOOSE_BLOCK_CRYPTOR *, unsigned int *);
int AHChooseBlockCryptorEncryptInit(AH_CHOOSE_BLOCK_CRYPTOR *, B_KEY *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int AHChooseBlockCryptorDecryptInit(AH_CHOOSE_BLOCK_CRYPTOR *, B_KEY *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
AH_CHOOSE_FEEDBACK *AHChooseFeedbackConstructor(AH_CHOOSE_FEEDBACK *, B_EXTENDED_ERROR *, B_ALGORITHM_INFO_TYPE *, POINTER);
void AHChooseFeedbackDestructor(AH_CHOOSE_FEEDBACK *);
int AHChooseFeedbackGetBlockLen(AH_CHOOSE_FEEDBACK *, unsigned int *);
int AHChooseFeedbackEncryptInit(AH_CHOOSE_FEEDBACK *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int AHChooseFeedbackDecryptInit(AH_CHOOSE_FEEDBACK *, B_ALGORITHM_CHOOSER, A_SURRENDER_CTX *);
int AHChooseFeedbackUpdate(AH_CHOOSE_FEEDBACK *, void *, POINTER, unsigned char *, unsigned int *, unsigned char *, unsigned int, A_SURRENDER_CTX *);
void AHChooseFeedbackSetNewIVFlag(AH_CHOOSE_FEEDBACK *);
int AHChooseFeedbackFinal(AH_CHOOSE_FEEDBACK *, void *, POINTER);
AH_FEEDBACK_CIPHER *AHFeedbackCipherConstructor(AH_FEEDBACK_CIPHER *, B_EXTENDED_ERROR *, B_ALGORITHM_INFO_TYPE *, POINTER,
  B_ALGORITHM_INFO_TYPE *, POINTER, unsigned int, unsigned int);
int AHFeedbackCipherReInitIV(AH_FEEDBACK_CIPHER *, ITEM *, ITEM *);
void AH_RSAEncryptionConstructor1(AH_RSA_ENCRYPTION *, B_EXTENDED_ERROR *, B_ALGORITHM_INFO_TYPE *);
AH_RSA_ENCRYPTION *AH_RSAEncrypPublicConstructor(AH_RSA_ENCRYPTION *, B_EXTENDED_ERROR *);
void AH_RSAEncrypSignatureConstructor2(AH_RSA_ENCRYPTION *);

#endif
