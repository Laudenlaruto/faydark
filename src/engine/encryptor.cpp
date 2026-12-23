// Small accessors of srs/Encryptor. The classes are partial: only the members these functions touch.

class Encryptor {
public:
    const void *getPublicKey() const;
    const void *getPrivateKey() const;
    const char *getSymmetricKey() const;

    char pad0[0x8 - 0x0];
    char f8;
};

const void *Encryptor::getPublicKey() const
{
    return this;
}

const void *Encryptor::getPrivateKey() const
{
    return this;
}

const char *Encryptor::getSymmetricKey() const
{
    return &f8;
}
