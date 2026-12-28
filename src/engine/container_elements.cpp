// Members of VIPool, VIVector and VIArray that depend on the size of what is in them; only the sizes are known.
#define VIPOOL_CALL_DESTROYPOOL
#include "vicontainers.h"
#include "vimath.h"

struct VIEEBucket { int unknown[4]; };
struct VILoaderTrans { long unknown[6]; };
struct VISceneDisplayElem { int unknown[3]; };
struct VIResourceElem { int unknown[4]; };
struct VIRasterMaterialLRU { int unknown[4]; };

template int VIPool<VILoaderTrans>::Allocate();
template int VIPool<VIEEBucket>::Allocate();
template int VIPool<VIEEBucket>::Erase(int);
template int VIVector<VISceneDisplayElem>::Allocate();
template int VIVector<VISceneDisplayElem>::Clear();
template int VIVector<VISceneDisplayElem>::Init(int);
template int VIArray<VIResourceElem>::Clear();
template int VIPool<VIEEBucket>::End() const;
template int VIPool<VIEEBucket>::Insert(const VIEEBucket &, int);
template int VIPool<VIRasterMaterialLRU>::MoveToLast(int);
template int VIPool<VIRasterMaterialLRU>::DestroyPool();
template int VIPool<VIRasterMaterialLRU>::Allocate();
