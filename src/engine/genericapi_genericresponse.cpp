// Container instantiations of srs/GenericAPI_GenericResponse.
#include "vicontainers.h"

class VILoaderTrans;
class VIResourceElem;

#include "vielements.h"

template VIArray<VIResourceElem>::VIArray();
template VIPool<VILoaderTrans>::VIPool();
template VIArray<VIResourceElem>::~VIArray();
template VIPool<VILoaderTrans>::~VIPool();
template int VIPool<VILoaderTrans>::Init(int);
template int VIPool<VILoaderTrans>::Clear();
template int VIArray<VIResourceElem>::DestroyPool();
template int VIPool<VILoaderTrans>::Begin() const;
template int VIPool<VILoaderTrans>::End() const;
