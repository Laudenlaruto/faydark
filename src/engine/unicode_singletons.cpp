// Plat_Unicode: the tables of characters, made when they are wanted.

void *operator new(unsigned int size) throw();

namespace Plat_Unicode {

namespace Blocks {

struct RawData;

class Mapping {
public:
    Mapping(const RawData *data);
    static void initSingleton();
    static void explicitDestroy();

    static Mapping *ms_singleton;
    static const RawData ms_defaultBlockData[];

    int unknown[12];
};

void Mapping::initSingleton()
{
    explicitDestroy();
    ms_singleton = new Mapping(ms_defaultBlockData);
}

}

class CharDataMap {
public:
    CharDataMap();
    ~CharDataMap();
    static void initSingleton();
    static void explicitDestroy();

    static CharDataMap *ms_singleton;

    int unknown[8];
};

void CharDataMap::initSingleton()
{
    explicitDestroy();
    ms_singleton = new CharDataMap;
}

void CharDataMap::explicitDestroy()
{
    delete ms_singleton;
    ms_singleton = 0;
}

}
