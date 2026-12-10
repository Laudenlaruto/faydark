// Spell::run (main/GameObject_3), with a local stand-in class so the headers are left alone.
#include "vec.h"

class Spell {
public:
    char pad[4];
    void run(Point3 at, short heading);
};

void Spell::run(Point3 at, short heading)
{
}
