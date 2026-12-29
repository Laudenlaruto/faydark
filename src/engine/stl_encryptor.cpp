// Encryptor: strings, encrypted with one of its keys: the length of the text, then its blocks of 16 bytes. With the instances of the library that this
// unit uses first.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

enum { CRYPT_OK, CRYPT_ERROR };

struct Symmetric_key {
    unsigned int unknown[1044];
};

extern "C" {
int rijndael_setup(const unsigned char *key, int keylen, int numrounds, Symmetric_key *skey);
}
void encryptBuffer(const char *in, int size, char *out, int out_size, Symmetric_key *key);
void decryptBuffer(const char *in, int size, char *out, int out_size, Symmetric_key *key);

class Encryptor {
public:
    Encryptor();
    virtual ~Encryptor();
    void setPublicKey(const string &key);
    void setPrivateKey(const string &key);
    string generateAsymmetricKey();
    string generateSymmetricKey();
    void setSymmetricKey(const string &key);
    string encryptAsymmetric(const string &in) const;
    string decryptAsymmetric(const string &in) const;
    string encryptSymmetric(const string &in) const;
    string decryptSymmetric(const string &in) const;
    const string &getPublicKey() const;
    const string &getPrivateKey() const;
    const string &getSymmetricKey() const;
    static void test();

private:
    string publicKey;           // 0x00
    string privateKey;          // 0x04
    string symmetricKey;        // 0x08
    // The table is at 0x0C.

    static int ms_initialized;
};

Encryptor::Encryptor() : publicKey("25B946EBC0B361734A63910E1FF3C9E1"), privateKey("dlfk qs';r+t iqe4t9ueerjKDJ wdaj")
{
    if (!ms_initialized) {
        ms_initialized = 1;
        srand(time(0));
        test();
    }
}

Encryptor::~Encryptor()
{
}

void Encryptor::setPublicKey(const string &key)
{
    publicKey = key;
}

void Encryptor::setPrivateKey(const string &key)
{
    publicKey = key;            // so it is in retail (0x011868D8): the public one
}

string Encryptor::generateSymmetricKey()
{
    char key[32];
    for (int i = 0; i < (int)sizeof(key); i++)
        key[i] = rand() % 255;
    symmetricKey.assign(key, sizeof(key));
    return symmetricKey;
}

void Encryptor::setSymmetricKey(const string &key)
{
    symmetricKey = key;
}

string Encryptor::encryptAsymmetric(const string &in) const
{
    Symmetric_key key;
    if (rijndael_setup((const unsigned char *)privateKey.c_str(), 32, 0, &key) == CRYPT_ERROR)
        fprintf(stderr, "!!!UNABLE TO SETUP CRYPT KEY");
    string result;
    int length = in.length();
    unsigned int size = in.length() / 16 * 16 + 16;
    unsigned int whole = size + sizeof(length);
    char *plain = new char[size];
    char *coded = new char[whole];
    if (!plain || !coded)
        return result;
    memset(plain, 0, size);
    memset(coded, 0, size);
    memcpy(coded, &length, sizeof(length));
    memcpy(plain, in.data(), in.length());
    encryptBuffer(plain, size, coded + sizeof(length), size, &key);
    result.assign(coded, whole);
    delete plain;
    delete coded;
    return result;
}

string Encryptor::decryptAsymmetric(const string &in) const
{
    Symmetric_key key;
    if (rijndael_setup((const unsigned char *)privateKey.c_str(), 32, 0, &key) == CRYPT_ERROR)
        fprintf(stderr, "!!!UNABLE TO SETUP CRYPT KEY");
    string result;
    int length = 0;
    unsigned int size = (in.length() - sizeof(length)) / 16 * 16 + 16;
    char *plain = new char[size];
    char *coded = new char[size + sizeof(length)];
    if (!plain || !coded)
        return result;
    memset(plain, 0, size);
    memset(coded, 0, size);
    memcpy(coded, in.data(), in.length());
    memcpy(&length, coded, sizeof(length));
    if (length > 0) {
        decryptBuffer(coded + sizeof(length), size, plain, size, &key);
        result.assign(plain, length);
    }
    delete plain;
    delete coded;
    return result;
}

string Encryptor::encryptSymmetric(const string &in) const
{
    Symmetric_key key;
    if (rijndael_setup((const unsigned char *)symmetricKey.c_str(), 32, 0, &key) == CRYPT_ERROR)
        fprintf(stderr, "!!!UNABLE TO SETUP CRYPT KEY");
    string result;
    int length = in.length();
    unsigned int size = in.length() / 16 * 16 + 16;
    unsigned int whole = size + sizeof(length);
    char *plain = new char[size];
    char *coded = new char[whole];
    if (!plain || !coded)
        return result;
    memset(plain, 0, size);
    memset(coded, 0, size);
    memcpy(coded, &length, sizeof(length));
    memcpy(plain, in.data(), in.length());
    encryptBuffer(plain, size, coded + sizeof(length), size, &key);
    result.assign(coded, whole);
    delete plain;
    delete coded;
    return result;
}

string Encryptor::decryptSymmetric(const string &in) const
{
    Symmetric_key key;
    if (rijndael_setup((const unsigned char *)symmetricKey.c_str(), 32, 0, &key) == CRYPT_ERROR)
        fprintf(stderr, "!!!UNABLE TO SETUP CRYPT KEY");
    string result;
    int length = 0;
    unsigned int size = (in.length() - sizeof(length)) / 16 * 16 + 16;
    char *plain = new char[size];
    char *coded = new char[size + sizeof(length)];
    if (!plain || !coded)
        return result;
    memset(plain, 0, size);
    memset(coded, 0, size);
    memcpy(coded, in.data(), in.length());
    memcpy(&length, coded, sizeof(length));
    if (length > 0) {
        decryptBuffer(coded + sizeof(length), size, plain, size, &key);
        result.assign(plain, length);
    }
    delete plain;
    delete coded;
    return result;
}

void Encryptor::test()
{
    string text("Hello world!");
    string encrypted;
    string decrypted;
    Encryptor encryptor;
    encryptor.generateSymmetricKey();
    encrypted = encryptor.encryptSymmetric(text);
    decrypted = encryptor.decryptSymmetric(encrypted);
}

string Encryptor::generateAsymmetricKey()
{
    return publicKey;
}

const string &Encryptor::getPublicKey() const
{
    return publicKey;
}

const string &Encryptor::getPrivateKey() const
{
    return publicKey;           // as setPrivateKey()
}

const string &Encryptor::getSymmetricKey() const
{
    return symmetricKey;
}
