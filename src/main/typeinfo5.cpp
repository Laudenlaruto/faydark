// Functions that GCC makes for a class by itself: the type_info functions of classes whose own files do not have them. "#pragma implementation" (with the
// "#pragma interface" that TYPEINFO_UNIT switches on in the header) is GCC's way to say that this file is the one that gets them.
// Retail's bytes need -finline-functions -fkeep-inline-functions (config/cflags.txt): the functions of the bases are expanded in these.
#define TYPEINFO_UNIT
#pragma implementation "autoprop.h"
#pragma implementation "projectile.h"
#pragma implementation "gameobject.h"
#include "autoprop.h"
#include "gameobject.h"

