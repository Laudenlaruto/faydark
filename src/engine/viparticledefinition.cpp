// srs/VIParticleDefinition.

class VIMaterial {
public:
    int SetZTest(int test);
    int SetZWrite(int write);
};

class VIRaster {
public:
    VIMaterial *Material(int index);
};

class VIParticleDefinition {
public:
    void SetZTest(bool test);
    void SetZWrite(bool write);
    char unknown0[0x2F0];
    int zWrite;
    int zTest;
    char unknown2F8[0x304 - 0x2F8];
    VIRaster *raster;
    int material;
};

void VIParticleDefinition::SetZTest(bool test)
{
    zTest = test;
    raster->Material(material)->SetZTest(zTest != 0);
}

void VIParticleDefinition::SetZWrite(bool write)
{
    zWrite = write;
    raster->Material(material)->SetZWrite(zWrite != 0);
}
