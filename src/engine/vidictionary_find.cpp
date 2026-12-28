// VIDictionary: Add and Find.
#include "vimap.h"

enum VIResourceType {};

class VIResource {
public:
    unsigned int id;            // 0x00
};

class VIDictionary {
public:
    struct VIDictEntry {
        VIResourceType type;
        int index;
    };

    int Add(VIResource &resource, unsigned int id, VIResourceType type, int index);
    int Find(unsigned int id, VIResourceType &type, int &index);
    int FindTyped(unsigned int id, VIResourceType type, int &index);

    VIMap<unsigned int, VIDictEntry> entries;
};

int VIDictionary::Add(VIResource &resource, unsigned int id, VIResourceType type, int index)
{
    VIDictEntry entry;
    resource.id = id;
    entry.index = index;
    entry.type = type;
    return entries.Insert(id, entry) < 0 ? -1 : 0;
}

int VIDictionary::Find(unsigned int id, VIResourceType &type, int &index)
{
    int i = entries.Find(id);
    if (i == entries.End())
        return 0;
    VIDictEntry &entry = entries.nodes[i].value;
    type = entry.type;
    index = entry.index;
    return 1;
}

int VIDictionary::FindTyped(unsigned int id, VIResourceType type, int &index)
{
    int i = entries.Find(id);
    VIDictEntry *entry;
    if (i == entries.End() || type != (entry = &entries.nodes[i].value)->type)
        return 0;
    index = entry->index;
    return 1;
}
