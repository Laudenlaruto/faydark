// VIPool<T>::Next for the instances where retail inlined End() into it. The element types are
// placeholders of retail's size.
#define VIPOOL_INLINE_END
#include "vicontainers.h"
class VIParticleDefinition;

class VICollBuffer;
class VIColorBuffer;
class VIHSpriteAnim;
struct VIHSpritePlay { int unknown[24]; };
struct VILoaderTrans { int unknown[12]; };
class VIMaterialPal;
class VIParticleMotif;
class VIPrimBuffer;
class VIRFont;
struct VIRasterMaterialLRU { int unknown[4]; };
class VIRefMap;
class VISprite;
class VIStaticLighting;
class VISurface;

template int VIPool<VIHSpritePlay>::Next(int) const;
template int VIPool<VILoaderTrans>::Next(int) const;
template int VIPool<VIRasterMaterialLRU>::Next(int) const;
template int VIPool<VICollBuffer *>::Next(int) const;
template int VIPool<VIPrimBuffer *>::Next(int) const;
template int VIPool<VIColorBuffer *>::Next(int) const;
template int VIPool<VIHSpriteAnim *>::Next(int) const;
template int VIPool<VIMaterialPal *>::Next(int) const;
template int VIPool<VIParticleMotif *>::Next(int) const;
template int VIPool<VIStaticLighting *>::Next(int) const;
template int VIPool<VIRFont *>::Next(int) const;
template int VIPool<VIRefMap *>::Next(int) const;
template int VIPool<VISprite *>::Next(int) const;
template int VIPool<VISurface *>::Next(int) const;
template int VIPool<VIParticleDefinition *>::DestroyPool();
