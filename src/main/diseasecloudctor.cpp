// DiseaseCloud's constructor (unit main/DiseaseCorpse), on its own: the cloud's other methods are not written yet.
#include "gameobject.h"

void objectAddToRunList(GameObject *o);

class DiseaseCloud : public GameObject {
public:
    ListHead f4C;
    int amount;                 // 0x50
    int endFrame;               // 0x54
    int f58;
    float f5C;
    int f60;
    DiseaseCloud(Point3 at, int amount, GameObject *owner);
    void msg_run();
};

// A cloud of disease at a point: it lives 240 frames and is linked to the object that released it.
DiseaseCloud::DiseaseCloud(Point3 at, int a, GameObject *owner) : GameObject(at, 0, 0)
{
    ListHead *list = &f4C;
    list->first = 0;
    if (owner)
        listOnewayLink(list, (ListHead *)owner, owner);
    endFrame = frameNm + 0xF0;
    amount = a;
    f58 = 0x30;
    f60 = 0x14;
    f5C = 10.0f;
    flags |= 3;
    objectAddToRunList(this);
}
