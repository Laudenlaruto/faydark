// Functions that GCC makes for a class by itself: the destructors of classes whose own files do not have them. "#pragma implementation" (with the
// "#pragma interface" that TYPEINFO_UNIT switches on in the header) is GCC's way to say that this file is the one that gets them.
#define TYPEINFO_UNIT
#pragma implementation "gothtrap.h"
#pragma implementation "cloudgiant.h"
#pragma implementation "monsters.h"
#pragma implementation "gameobject.h"
#pragma implementation "lavatractor.h"
#pragma implementation "boat.h"
#include "gothtrap.h"
#include "cloudgiant.h"
#include "monsters.h"
#include "gameobject.h"
#include "lavatractor.h"
#include "boat.h"
