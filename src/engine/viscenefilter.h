// VISceneFilter: chooses which of a scene's actors, sprites and attachments are drawn.
#ifndef VISCENEFILTER_H
#define VISCENEFILTER_H

class VIScene;

class VISceneFilter {
public:
    int Init();
    int Init(int a);
    virtual int FilterActor(VIScene &scene, int actor);     // the table is at 0x10
    int GetActor();
    int GetSprite();
    int GetAttachment();

    int only;                   // 0x0
    int f4;
    int f8;
    int fC;
};

#endif
