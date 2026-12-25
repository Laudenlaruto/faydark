// Container instantiations of srs/GenericAPI_GenericResponse.
#include "vicontainers.h"

class VILoaderTrans;
class VIResourceElem;

template int VIPool<VILoaderTrans>::End() const;
template VIArray<VIResourceElem>::VIArray();
template VIPool<VILoaderTrans>::VIPool();
template int VIPool<VILoaderTrans>::Begin() const;
#include "vielements.h"


template VIArray<VIResourceElem>::~VIArray();
template int VIPool<VILoaderTrans>::Clear();
template VIPool<VILoaderTrans>::~VIPool();
template int VIPool<VILoaderTrans>::Init(int);


template int VIArray<VIResourceElem>::DestroyPool();
