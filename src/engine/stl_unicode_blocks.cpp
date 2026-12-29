// Plat_Unicode: the blocks of characters, and which characters of a block are used. With the instances of the library that this unit uses first.
#include <map>
#include <set>
#include <string>
#include <vector>

extern "C" unsigned long strtoul(const char *text, char **end, int base);

namespace Plat_Unicode {
namespace Blocks {

enum Id { BLOCK_NONE = 0xFFFE };

struct RawData {
    Id id;                      // 0x00
    const char *name;           // 0x04
    unsigned short first;       // 0x08
    unsigned short last;        // 0x0A
};

struct Range {
    unsigned short getFirst() const { return first; }
    unsigned short getLast() const { return last; }

    unsigned short last;        // 0x00
    unsigned short first;       // 0x02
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

    static Mapping *ms_singleton;
    static const RawData ms_defaultBlockData[];

    map<Id, Data> byId;         // 0x00
    map<string, Data> byName;   // 0x0C
    Data none;                  // 0x18: the entry that ends the table
};

void Mapping::explicitDestroy()
{
    delete ms_singleton;
    ms_singleton = 0;
}

Mapping::Mapping(const RawData *data)
{
    unsigned int i;
    for (i = 0; data[i].id != BLOCK_NONE; ++i) {
        byId[data[i].id] = Data(data[i]);
        byName[data[i].name] = Data(data[i]);
    }
    none = Data(data[i]);
}

set<unsigned short> &Data::generateFilteredIdSet(set<unsigned short> &ids) const
{
    unsigned short c;
    for (c = first; c < getLast(); ++c)
        ids.insert(c);
    for (vector<RangeGroup>::const_iterator group = groups.begin(); group != groups.end(); ++group) {
        if (group->in) {
            for (vector<Range>::const_iterator range = group->ranges.begin(); range != group->ranges.end(); ++range)
                for (c = range->first; c <= range->getLast(); ++c)
                    ids.insert(c);
        } else {
            for (vector<Range>::const_iterator range = group->ranges.begin(); range != group->ranges.end(); ++range)
                for (c = range->first; c <= range->getLast(); ++c)
                    ids.erase(c);
        }
    }
    return ids;
}

// Numbers to the base of 16, one or two with a dash between them, and commas: "41-5A,61". false: a dash with nothing behind it.
bool Data::addRangeGroup(bool in, const string &text)
{
    RangeGroup group;
    group.in = in;
    size_t at = 0;
    do {
        size_t comma = text.find(',', at);
        size_t dash = text.find('-', at);
        Range range;
        if (dash < comma) {
            range.first = strtoul(text.substr(at, dash - at).c_str(), 0, 16);
            at = text.find_first_not_of('-', dash);
            if (at == string::npos)
                return false;
            range.last = strtoul(text.substr(at, comma - at).c_str(), 0, 16);
        } else {
            range.last = range.first = strtoul(text.substr(at, comma - at).c_str(), 0, 16);
        }
        group.ranges.push_back(range);
        at = text.find_first_not_of(',', comma);
    } while (at != string::npos);
    groups.push_back(group);
    return true;
}

void Mapping::initSingleton()
{
    explicitDestroy();
    ms_singleton = new Mapping(ms_defaultBlockData);
}

}
}
