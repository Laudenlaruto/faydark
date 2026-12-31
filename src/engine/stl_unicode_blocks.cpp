// Plat_Unicode: the blocks of characters, and which characters of a block are used. With the instances of the library that this unit uses first.
#include "unicodeblocks.h"

extern "C" unsigned long strtoul(const char *text, char **end, int base);

namespace Plat_Unicode {
namespace Blocks {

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
