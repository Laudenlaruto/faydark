// Plat_Unicode: the table of characters, made from the text of the Unicode standard (UnicodeData.txt). With the instances of the library that this
// unit uses first.
#include <map>
#include <set>
#include <string>
#include <vector>

extern "C" {
struct FILE;
unsigned long strtoul(const char *text, char **end, int base);
FILE *fopen(const char *name, const char *mode);
int fseek(FILE *file, long offset, int from);
long ftell(FILE *file);
unsigned int fread(void *to, unsigned int size, unsigned int count, FILE *file);
int fclose(FILE *file);
}

namespace Plat_Unicode {
namespace Blocks {

enum Id { BLOCK_NONE = 0xFFFE };

struct RangeGroup {
    int unknown[4];
};

class Data {
public:
    set<unsigned short> &generateFilteredIdSet(set<unsigned short> &ids) const;

    Id id;                      // 0x00
    string name;                // 0x04
    unsigned short first;       // 0x08
    unsigned short last;        // 0x0A
    vector<RangeGroup> groups;  // 0x0C
};

class Mapping {
public:
    const Data &getData(Id id) const
    {
        map<Id, Data>::const_iterator found = byId.find(id);
        return found != byId.end() ? found->second : none;
    }

    map<Id, Data> byId;         // 0x00
    map<string, Data> byName;   // 0x0C
    Data none;                  // 0x18: the entry that ends the table
};

}

struct CharData {
    enum Category { LETTER_LARGE, LETTER_SMALL, CATEGORY_END = 29 };
    struct CategoryName {
        Category category;
        const char *name;
    };

    bool isSmall() const { return category == LETTER_SMALL; }

    static const CategoryName ms_categoryNames[];

    unsigned short code;        // 0x00
    Category category;          // 0x04
    unsigned short other;       // 0x08: the same letter, large or small
};

class CharDataMap {
public:
    enum Result { RESULT_OK, RESULT_NO_FILE, RESULT_READ, RESULT_CLOSE };

    CharDataMap();
    ~CharDataMap();
    static void initSingleton();
    static void explicitDestroy();
    Result generateMap(const Blocks::Mapping &mapping, const char *name);
    Result generateMapFromBuffer(const Blocks::Mapping &mapping, const string &text);
    void addBlock(Blocks::Id block);
    void removeBlock(Blocks::Id block);
    void clearBlocks();

    static CharDataMap *ms_singleton;

    set<Blocks::Id> blocks;     // 0x00
    CharData *data;             // 0x0C
    map<unsigned short, CharData *> chars;  // 0x10
    bool ready;                 // 0x1C
};

CharDataMap::CharDataMap() : data(0), ready(false)
{
}

CharDataMap::~CharDataMap()
{
    chars.clear();
    blocks.clear();
    if (data) {
        delete[] data;
        data = 0;
    }
}

// The line of one character, if it is a letter that is also there in the other size. The lines are in the order of their codes: the search goes on
// from "at", and stops at the first line behind.
static inline bool readCharacter(const string &text, size_t &at, unsigned int wanted, const map<string, CharData::Category> &categories, CharData *character)
{
    bool found = false;
    do {
        size_t end;
        for (int field = 0; (end = text.find(';', at)) != string::npos; ++field) {
            if (field == 0) {
                int number = strtoul(text.substr(at, end - at).c_str(), 0, 16);
                if (wanted < number)
                    return found;
                if (number < wanted)
                    break;
                character->code = number;
            } else if (field == 2) {
                if (end - at > 2)
                    break;
                map<string, CharData::Category>::const_iterator category = categories.find(text.substr(at, 2));
                if (category == categories.end())
                    break;
                character->category = category->second;
            } else if (character->isSmall()) {
                if (field == 12) {
                    size_t length = end - at;
                    if (length >= 2) {
                        character->other = strtoul(text.substr(at, length).c_str(), 0, 16);
                        found = true;
                        break;
                    }
                }
            } else {
                if (field == 13) {
                    size_t length = end - at;
                    if (length >= 2) {
                        character->other = strtoul(text.substr(at, length).c_str(), 0, 16);
                        found = true;
                        break;
                    }
                }
            }
            at = end + 1;
        }
        at = text.find('\n', at);
        if (at == string::npos)
            break;
        at = text.find_first_not_of('\n', at + 1);
    } while (at != string::npos);
    return found;
}

// Not exact yet (805 of 831): retail keeps the place of fields 12 and 13 in a second register. The instances that it uses are.
CharDataMap::Result CharDataMap::generateMapFromBuffer(const Blocks::Mapping &mapping, const string &text)
{
    ready = false;
    chars.clear();
    map<string, CharData::Category> categories;
    for (int i = 0; CharData::ms_categoryNames[i].category != CharData::CATEGORY_END; ++i)
        categories[CharData::ms_categoryNames[i].name] = CharData::ms_categoryNames[i].category;
    const map<string, CharData::Category> &known = categories;
    set<unsigned short> codes;
    for (set<Blocks::Id>::iterator block = blocks.begin(); block != blocks.end(); ++block) {
        const Blocks::Data &data = mapping.getData(*block);
        if (data.id != Blocks::BLOCK_NONE)
            data.generateFilteredIdSet(codes);
    }

    int count = 0;
    size_t at = 0;
    for (set<unsigned short>::iterator code = codes.begin(); code != codes.end(); ++code) {
        CharData *character = new CharData;
        character->other = 0;
        if (!readCharacter(text, at, *code, known, character)) {
            delete character;
        } else {
            ++count;
            chars[character->code] = character;
        }
    }

    // All in one piece.
    if (data)
        delete[] data;
    data = new CharData[count];
    int i = 0;
    for (map<unsigned short, CharData *>::iterator character = chars.begin(); character != chars.end(); ++character, ++i) {
        data[i] = *character->second;
        delete character->second;
        character->second = &data[i];
    }
    ready = true;
    return RESULT_OK;
}

CharDataMap::Result CharDataMap::generateMap(const Blocks::Mapping &mapping, const char *name)
{
    FILE *file = fopen(name, "rb");
    if (!file)
        return RESULT_NO_FILE;
    fseek(file, 0, 2);
    int size = ftell(file);
    fseek(file, 0, 0);
    char *buffer = new char[size + 1];
    buffer[size] = 0;
    if (fread(buffer, size, 1, file) != 1) {
        delete[] buffer;
        fclose(file);
        return RESULT_READ;
    }
    if (fclose(file) != 0) {
        delete[] buffer;
        return RESULT_CLOSE;
    }
    string text(buffer, size);
    delete[] buffer;
    return generateMapFromBuffer(mapping, text);
}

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

void CharDataMap::addBlock(Blocks::Id block)
{
    blocks.insert(block);
}

void CharDataMap::removeBlock(Blocks::Id block)
{
    blocks.erase(block);
}

void CharDataMap::clearBlocks()
{
    blocks.clear();
}

}
