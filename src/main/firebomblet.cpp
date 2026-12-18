// Unit main/FireBomblet.
#include "gameobject.h"
#include "light.h"

FireBomblet::~FireBomblet() { lightDeactivate(&light); }
