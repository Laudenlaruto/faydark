/* The same instantiations as cstrmain.cc with NDEBUG, as in the game's release build: bastring.h's range checks
   are assert()s when exceptions are off, and retail's resize, compare and replace have none. */
#define NDEBUG
#include "cstrmain.cc"
