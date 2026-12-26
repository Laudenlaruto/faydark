// srs/VIScene: walking the colour buffers of the current list.

struct VISceneColorList {
    int unknown0[2];
    int size;                       // 0x08
    int *items;                     // 0x0C
};

struct VISceneColorSlot {
    VISceneColorList *list;
    int next, prev;
};

class VIScene {
public:
    int GetNextColorBuffer();

    char pad0[0x434];
    VISceneColorSlot *colorLists;   // 0x434
    char pad438[0x444 - 0x438];
    int currentList;                // 0x444
    int currentBuffer;              // 0x448
};

int VIScene::GetNextColorBuffer()
{
    if (currentList != -1) {
        VISceneColorList *list = colorLists[currentList].list;
        currentBuffer++;
        if (currentBuffer < list->size)
            return list->items[currentBuffer];
        return -1;
    }
    return -1;
}
