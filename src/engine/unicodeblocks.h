// Plat_Unicode: the blocks of characters, and which characters of a block are used. For files with the headers of the C++ library.
#ifndef UNICODEBLOCKS_H
#define UNICODEBLOCKS_H

#include <map>
#include <set>
#include <string>
#include <vector>
#include "platunicode.h"

namespace Plat_Unicode {
namespace Blocks {

enum Id { BLOCK_NONE = 0xFFFE };

struct RawData {
    Id id;                      // 0x00
    const char *name;           // 0x04
    unsigned short first;       // 0x08
    unsigned short last;        // 0x0A
};

// Characters that a block has or, taken out again, has not.
struct RangeGroup {
    bool in;                    // 0x00
    vector<Range> ranges;       // 0x04
};

class Data {
public:
    Data() : id(BLOCK_NONE), first(0), last(0) {}
    Data(const RawData &raw) : id(raw.id), name(raw.name), first(raw.first), last(raw.last) {}

    set<unsigned short> &generateFilteredIdSet(set<unsigned short> &ids) const;
    bool addRangeGroup(bool in, const string &text);
    unsigned short getFirst() const { return first; }
    unsigned short getLast() const { return last; }

    Id id;                      // 0x00
    string name;                // 0x04
    unsigned short first;       // 0x08
    unsigned short last;        // 0x0A
    vector<RangeGroup> groups;  // 0x0C
};

class Mapping {
public:
    Mapping(const RawData *data);
    static void initSingleton();
    static void explicitDestroy();
#ifdef UNICODEBLOCKS_GETDATA      // only for stl_unicode_chars.cpp: seen by stl_unicode_blocks.cpp, its string::replace differs
    const Data &getData(Id id) const
    {
        map<Id, Data>::const_iterator found = byId.find(id);
        return found != byId.end() ? found->second : none;
    }
#endif

    static Mapping *ms_singleton;
    static const RawData ms_defaultBlockData[];

    map<Id, Data> byId;         // 0x00
    map<string, Data> byName;   // 0x0C
    Data none;                  // 0x18: the entry that ends the table
};

}
}

#endif
