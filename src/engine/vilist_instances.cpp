#include "vielements.h"
#include "vicontainers.h"

typedef void (*VIXMLCallback)(VIXMLCallbackData);
typedef VIScene::VISceneOccup VISceneOccup;

template int VIList<char *>::Begin() const;
template VIList<VIXMLCallback>::~VIList();
template int VIList<VIXMLCallback>::Begin() const;
template VIList<VISceneOccup>::VIList();
template VIList<VISceneOccup>::~VIList();
template int VIList<VISceneOccup>::Init();
template int VIList<VISceneOccup>::Clear();
template int VIList<VISceneOccup>::Size() const;
template int VIList<VISceneOccup>::Add();
template int VIList<VISceneOccup>::Erase(int);
template int VIList<VISceneOccup>::End() const;
template int VIList<VIMaterial>::Init();
template int VIList<VIMaterial>::Clear();
template int VIList<VIMaterial>::Add();
template int VIList<VIMaterial>::Erase(int);
template int VIList<VIActor>::Init();
template int VIList<VIActor>::Clear();
template int VIList<VIActor>::Add();
template int VIList<VIActor>::Erase(int);
template int VIList<VIActor>::Next(int) const;
