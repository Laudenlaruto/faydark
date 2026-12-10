// GameObject::msg_alert default (main/GameObject_3), with a local stand-in class so the headers are left alone.
#include "vec.h"

class GameObject {
public:
    char pad[4];
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
};

void GameObject::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
}
