// VIZone: what comes in from the disc and goes out again, room by room.
#include "viscene.h"

extern "C" void sceVu0CopyMatrix(void *to, const void *from);

int VIZone::Stream(int node, VISceneStreamRadialVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return StreamLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    const VIZoneNode &plane = tree.nodes[node];
    const VIVect3 &at = vars.location;
    bool inFront = false;
    float distance = at.x * plane.normal.x + at.y * plane.normal.y + at.z * plane.normal.z + plane.distance;
    int front = 1;
    int back = 1;
    if (distance < -vars.f34)
        front = 0;
    if (distance > vars.f34)
        back = 0;
    if (distance > 0.0f)
        inFront = true;
    if (inFront) {
        if (front && Stream(tree.nodes[node].front, vars) < 0)
            return -1;
        if (back && Stream(tree.nodes[node].back, vars) < 0)
            return -1;
    } else {
        if (back && Stream(tree.nodes[node].back, vars) < 0)
            return -1;
        if (front && Stream(tree.nodes[node].front, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::StreamLeaf(int leaf, VISceneStreamRadialVars &vars)
{
    int room = tree.leaves[leaf].room;
    if (rooms[room].stamp != vars.f0) {
        rooms[room].stamp = vars.f0;
        float distance = rooms[room].bounds.DistanceSquared(vars.location);
        if (rooms[room].flags & 2) {
            if (distance < vars.f24 * vars.f24) {
                if (StreamRoomIn(room, vars) < 0)
                    return -1;
            } else {
                if (StreamRoomHalt(room, vars) < 0)
                    return -1;
            }
        } else if (distance > vars.f28 * vars.f28) {
            if (StreamRoomOut(room, vars) < 0)
                return -1;
        }
        if (distance > vars.f30 * vars.f30) {
            if (StreamRoomStaticsOut(room, vars) < 0)
                return -1;
        } else if ((rooms[room].flags & 0x38) != 0x38) {
            if (distance < vars.f2C * vars.f2C) {
                if (StreamRoomStaticsIn(room, vars) < 0)
                    return -1;
            } else {
                if (StreamRoomStaticsHalt(room, vars) < 0)
                    return -1;
            }
        }
    }
    return 0;
}

int VIZone::Stream(int node, VISceneBBoxStreamVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return StreamLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    VIZoneNode &plane = tree.nodes[node];
    int front = 0;
    int back = 0;
    for (int i = 0; i < 8; i++) {
        const VIVect3 &corner = vars.corners[i];
        if (corner.x * plane.normal.x + corner.y * plane.normal.y + corner.z * plane.normal.z + plane.distance > 0.0f)
            front = 1;
        else
            back = 1;
    }
    if (front && Stream(tree.nodes[node].front, vars) < 0)
        return -1;
    if (back && Stream(tree.nodes[node].back, vars) < 0)
        return -1;
    return 0;
}

int VIZone::StreamLeaf(int leaf, VISceneBBoxStreamVars &vars)
{
    int room = tree.leaves[leaf].room;
    if (rooms[room].stamp != vars.f0) {
        rooms[room].stamp = vars.f0;
        if (rooms[room].flags & 2) {
            if (vars.in.Intersects(rooms[room].bounds)) {
                if (StreamRoomIn(room, vars) < 0)
                    return -1;
            } else {
                if (StreamRoomHalt(room, vars) < 0)
                    return -1;
            }
        } else if (!vars.out.Intersects(rooms[room].bounds)) {
            if (StreamRoomOut(room, vars) < 0)
                return -1;
        }
        if (!vars.out.Intersects(rooms[room].bounds)) {
            if (StreamRoomStaticsOut(room, vars) < 0)
                return -1;
        } else if ((rooms[room].flags & 0x38) != 0x38) {
            if (vars.in.Intersects(rooms[room].bounds)) {
                if (StreamRoomStaticsIn(room, vars) < 0)
                    return -1;
            } else {
                if (StreamRoomStaticsHalt(room, vars) < 0)
                    return -1;
            }
        }
    }
    return 0;
}

int VIZone::StreamRoomIn(int room, VISceneStreamVars &vars)
{
    int sprite = -1;
    int palette = -1;
    bool hasSprite = true;
    bool hasPalette = true;
    if (rooms[room].paletteID && vars.raster) {
        if (!vars.dictionary->FindTyped(rooms[room].paletteID, VIRESOURCE_PALETTE, palette)) {
            hasPalette = false;
            if (rooms[room].paletteTransfer == -1) {
                rooms[room].paletteTransfer = Load(rooms[room].paletteID, vars.f20, *vars.loader, vars.f1C);
                if (rooms[room].paletteTransfer < 0)
                    return -1;
            }
        }
    }
    if (rooms[room].spriteID) {
        if (!vars.dictionary->FindTyped(rooms[room].spriteID, VIRESOURCE_SPRITE, sprite)) {
            hasSprite = false;
            if (rooms[room].spriteTransfer == -1) {
                rooms[room].spriteTransfer = Load(rooms[room].spriteID, vars.f20, *vars.loader, vars.f1C);
                if (rooms[room].spriteTransfer < 0)
                    return -1;
            }
        }
    }
    if (hasPalette && !hasSprite && !(rooms[room].flags & 4) && vars.raster) {
        vars.raster->ShareMaterialPal(palette);
        rooms[room].flags |= 4;
    }
    if (hasPalette && hasSprite) {
        rooms[room].sprite = sprite;
        if (sprite != -1)
            vars.scene->ShareSprite(sprite);
        unsigned int before = rooms[room].flags;
        rooms[room].flags = before & ~2;
        if (before & 4 && vars.raster) {
            vars.raster->ReleaseMaterialPal(palette, *vars.dictionary);
            rooms[room].flags &= ~4;
        }
        if (rooms[room].paletteTransfer != -1) {
            if (vars.loader->Release(rooms[room].paletteTransfer, *vars.scene) < 0)
                return -1;
            rooms[room].paletteTransfer = -1;
        }
        if (rooms[room].spriteTransfer != -1) {
            if (vars.loader->Release(rooms[room].spriteTransfer, *vars.scene) < 0)
                return -1;
            rooms[room].spriteTransfer = -1;
        }
    }
    return 0;
}

int VIZone::StreamRoomHalt(int room, VISceneStreamVars &vars)
{
    if (rooms[room].flags & 4) {
        int palette;
        if (!vars.dictionary->FindTyped(rooms[room].paletteID, VIRESOURCE_PALETTE, palette))
            return -1;
        if (vars.raster) {
            vars.raster->ReleaseMaterialPal(palette, *vars.dictionary);
            rooms[room].flags &= ~4;
        }
    }
    if (rooms[room].paletteTransfer != -1) {
        if (vars.loader->Release(rooms[room].paletteTransfer, *vars.scene) < 0)
            return -1;
        rooms[room].paletteTransfer = -1;
    }
    if (rooms[room].spriteTransfer != -1) {
        if (vars.loader->Release(rooms[room].spriteTransfer, *vars.scene) < 0)
            return -1;
        rooms[room].spriteTransfer = -1;
    }
    return 0;
}

int VIZone::StreamRoomStaticsIn(int room, VISceneStreamVars &vars)
{
    int i;
    if (!(rooms[room].flags & 8)) {
        if (statics[room].table != (unsigned long)-1) {
            if (rooms[room].tableTransfer == -1) {
                rooms[room].tableTransfer = vars.loader->Load(vars.f1C, statics[room].table, statics[room].tableSize, vars.f20);
                if (rooms[room].tableTransfer < 0)
                    return -1;
            } else if (vars.loader->IsComplete(rooms[room].tableTransfer)) {
                rooms[room].flags |= 8;
                if (vars.loader->Release(rooms[room].tableTransfer, *vars.scene) < 0)
                    return -1;
                rooms[room].tableTransfer = -1;
            }
        } else {
            rooms[room].flags |= 8;
        }
    }
    if (rooms[room].flags & 8 && !(rooms[room].flags & 16)) {
        bool all = true;
        for (i = 0; i < rooms[room].actors.size; i++) {
            int actor = rooms[room].actors[i];
            int sprite = vars.scene->GetActorSprite(actor);
            if (sprite == -1) {
                if (vars.scene->StreamInStaticActor(actor, *this, vars) < 0)
                    return -1;
                if (vars.scene->GetActorSprite(actor) == sprite)
                    all = false;
            }
        }
        if (all)
            rooms[room].flags |= 16;
    }
    if (rooms[room].flags & 16 && !(rooms[room].flags & 32)) {
        if (statics[room].second != (unsigned long)-1) {
            if (rooms[room].tableTransfer == -1) {
                rooms[room].tableTransfer = vars.loader->Load(vars.f1C, statics[room].second, statics[room].secondSize, vars.f20);
                if (rooms[room].tableTransfer < 0)
                    return -1;
            } else if (vars.loader->IsComplete(rooms[room].tableTransfer)) {
                rooms[room].flags |= 32;
                if (vars.loader->Release(rooms[room].tableTransfer, *vars.scene) < 0)
                    return -1;
                rooms[room].tableTransfer = -1;
            }
        } else {
            rooms[room].flags |= 32;
        }
    }
    if ((rooms[room].flags & 0x38) == 0x38) {
        for (i = 0; i < rooms[room].actors.size; i++) {
            if (vars.scene->StreamInCompleteActor(rooms[room].actors[i], vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::StreamRoomStaticsHalt(int room, VISceneStreamVars &vars)
{
    if (!(rooms[room].flags & 8)) {
        if (rooms[room].tableTransfer != -1) {
            if (vars.loader->Release(rooms[room].tableTransfer, *vars.scene) < 0)
                return -1;
            rooms[room].tableTransfer = -1;
        }
    } else if (!(rooms[room].flags & 16)) {
        for (int i = 0; i < rooms[room].actors.size; i++) {
            if (vars.scene->StreamHaltStaticActor(rooms[room].actors[i], vars) < 0)
                return -1;
        }
    } else if (!(rooms[room].flags & 32)) {
        if (rooms[room].tableTransfer != -1) {
            if (vars.loader->Release(rooms[room].tableTransfer, *vars.scene) < 0)
                return -1;
            rooms[room].tableTransfer = -1;
        }
    }
    return 0;
}

int VIZone::StreamRoomStaticsOut(int room, VISceneStreamVars &vars)
{
    if (rooms[room].tableTransfer != -1) {
        if (vars.loader->Release(rooms[room].tableTransfer, *vars.scene) < 0)
            return -1;
        rooms[room].tableTransfer = -1;
    }
    for (int i = 0; i < rooms[room].actors.size; i++) {
        if (vars.scene->StreamOutStaticActor(rooms[room].actors[i], vars) < 0)
            return -1;
        if (vars.scene->ReleaseActor(rooms[room].actors[i]) < 0)
            return -1;
    }
    if (rooms[room].statics.Clear() < 0)
        return -1;
    if (rooms[room].actors.Clear() < 0)
        return -1;
    rooms[room].flags &= ~0x38;
    return 0;
}

int VIZone::Init()
{
    flags |= 1;
    if (tree.Init(0, 1) < 0)
        return -1;
    if (rooms.Init(1) < 0)
        return -1;
    tree.leaves[0].room = 0;
    tree.leaves[0].flags = 0;
    if (rooms[0].Init(0, 0, 0, 0, bounds) < 0)
        return -1;
    rooms[0].flags |= 1;
    return 0;
}

int VIZone::Clear()
{
    flags = 0;
    resourceID = 0;
    size = 0;
    transfer = -1;
    origin.Set(0.0f, 0.0f, 0.0f);
    bounds.min.Set(0.0f, 0.0f, 0.0f);
    bounds.max.Set(0.0f, 0.0f, 0.0f);
    if (flora.Clear() < 0)
        return -1;
    if (preTranslations.Clear() < 0)
        return -1;
    if (rooms.Clear() < 0)
        return -1;
    if (tree.Clear() < 0)
        return -1;
    return resources.Clear() < 0 ? -1 : 0;
}

int VIZone::ResetToProxy(VIScene &scene)
{
    for (int i = 0; i < Flora().Models().size; i++)
        scene.ReleaseSprite(Flora().Models()[i].sprite);
    if (flora.Clear() < 0)
        return -1;
    if (preTranslations.Clear() < 0)
        return -1;
    if (rooms.Clear() < 0)
        return -1;
    if (tree.Clear() < 0)
        return -1;
    if (resources.Clear() < 0)
        return -1;
    if (statics.Clear() < 0)
        return -1;
    return Init() < 0 ? -1 : 0;
}

int VIZone::SetPretranslations(VIRaster &raster, VICamera &camera)
{
    for (int i = 0; i < PreTranslations().size; i++)
        translations[i] = PreTranslations()[i] - camera.Location();
    return raster.SetPreTranslations(PreTranslations().size, translations, camera.Location()) < 0 ? -1 : 0;
}

int VIZone::RenderRoom(int room, VISceneRendVars &vars)
{
    if (vars.clip->CullByTop(rooms[room].bounds))
        return 0;
    if (RenderThroughPortals(room, vars) < 0)
        return -1;
    if (rooms[room].renderStamp != vars.scene->stamp && !(rooms[room].flags & 2)) {
        int sprite = rooms[room].sprite;
        rooms[room].renderStamp = vars.scene->stamp;
        if (sprite != -1) {
            sceVu0CopyMatrix(toWorld, vars.camera->view);
            toWorld[3][0] = 0.0f;
            toWorld[3][1] = 0.0f;
            toWorld[3][2] = 0.0f;
            toWorld[3][3] = 1.0f;
            vars.raster->SetModelView(*(const VIMatrix44 *)toWorld);
            vars.raster->SetStaticLighting(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
            if (vars.scene->RasterSprite(*vars.camera, sprite, 1)) {
                VISceneDisplayElem element;
                element.zone = vars.zone;
                element.actor = -1;
                element.sprite = sprite;
                if (vars.scene->display.Add(element) < 0)
                    return -1;
            }
        }
    }
    if (rooms[room].bounds.DistanceSquared(vars.camera->location) < vars.actorDistance * vars.actorDistance) {
        for (int i = rooms[room].first; i != -1; i = ((VIScene::VISceneOccup *)i)->nextInRoom) {
            if (vars.scene->RasterActor(*vars.camera, (int)((VIScene::VISceneOccup *)i)->actor, *vars.clip) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::Find(unsigned int resource, unsigned long &place, unsigned int &size)
{
    int low = 0;
    int high = Resources().size - 1;
    int middle;
    for (; low <= high; ) {
        middle = (low + high) >> 1;
        unsigned int id = Resources()[middle].id;
        if (id == resource)
            break;
        if (resource < resources[middle].id)
            high = middle - 1;
        else
            low = middle + 1;
    }
    if (low <= high) {
        place = Resources()[middle].place;
        size = Resources()[middle].size;
        return 1;
    }
    return 0;
}
