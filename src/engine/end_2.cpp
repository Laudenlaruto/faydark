// Container instantiations of srs/End_2.
#include "vicontainers.h"

class VIHSpriteAttachment;
class VIHSpritePlayNode;

template int VIPool<VIHSpritePlayNode>::End() const;
template int VIPool<VIHSpritePlayNode>::Begin() const;
template int VIPool<VIHSpriteAttachment>::Size() const;
