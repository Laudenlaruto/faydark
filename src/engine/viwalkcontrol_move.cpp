// VIWalkControl::Move: takes the new place through the scene, and finds what it stands on and in.
#include "viwalkcontrol.h"
#include "viwalkcollide.h"

#define VIMIN(a, b) ((a) <= (b) ? (a) : (b))

int VIWalkControl::Move(int check, VIScene &scene)
{
    VICollSphere sphere;
    int stuck = 1;
    VITransEnvRay ray;
    VISceneFilter filter;
    VIVect3 from;
    VIVect3 to;
    VIVect3 floor;
    VIVect3 ceiling;
    VIVect3 up;
    VIVect3 above;
    VIVect3 below;
    VIVect3 push;
    VIVect3 way;
    int tries = 2;
    int moved = 1;
    if (check)
        tries = 1;

    from = lastLocation;
    from[1] += height;
    to = location;
    to[1] += height;
    if ((state & WALK_UNDER) || (state & WALK_SURFACE)) {
        above = to;
        above[1] += probe;
        below = to;
        below[1] -= probe;
        if (ray.Init(above, below, 15) < 0)
            return -1;
        if (scene.Collide(ray)) {
            if (ray.GetHitTime() > 0.5f)
                to = ray.GetHitPoint();
            speed[1] = VIMIN(speed[1], 0.0f);
            force[1] = VIMIN(force[1], 0.0f);
        }
    }
    if (check) {
        way = to;
        way -= from;
        way[1] = 0.0f;
        if (way[0] * way[0] + way[2] * way[2] < 0.0001f)
            moved = 0;
    }
    if (moved) {
        if (sphere.Init(from, to, radius) < 0)
            return -1;
        filter.Init(sceneMask);
        if (scene.Collide(sphere, filter)) {
            state |= WALK_BLOCKED;
            if (state & WALK_ONFLOOR)
                up.Set(0.0f, 1.0f, 0.0f);
            else
                up.Set(0.0f, 0.0f, 0.0f);
            for (int i = 0; i < tries; i++) {
                sphere.Skitter(up);
                if (!scene.Collide(sphere, filter)) {
                    stuck = 0;
                    break;
                }
                if (sphere.GetHitTime() > 0.001f)
                    stuck = 0;
                else
                    push += sphere.GetHitNormal();
            }
            if (stuck && !(state & (WALK_UNDER | WALK_ONFLOOR))) {
                push.Normalize();
                push *= radius;
                force[0] = 0.0f;
                force[2] = 0.0f;
                speed[0] = 0.0f;
                speed[2] = 0.0f;
                to += push;
                sphere.Init(from, to, radius);
                scene.Collide(sphere, filter);
            }
            to = sphere.GetHitPoint();
        } else {
            state &= ~WALK_BLOCKED;
            to = sphere.end;
        }
    }
    if (CalcFit(check, scene, to, floor, ceiling) < 0)
        return -1;
    if (ceiling[1] - floor[1] < clearance) {
        to = from;
    } else if (!((state & WALK_UNDER) || (state & WALK_SURFACE))) {
        if (to.y - floor.y < height) {
            to.y = floor.y + height;
            floorHeight = floor.y;
            speed[1] = 0.0f;
            state |= WALK_ONFLOOR;
            if (lastState & WALK_ONFLOOR) {
                if (floorHeight - lastFloorHeight > stepUp && floorSlope > 0.9f)
                    lift += lastFloorHeight - floorHeight;
            }
        } else if (floorHeight - floor.y < stepDown) {
            to.y = floor.y + height;
            floorHeight = floor.y;
            speed[1] = 0.0f;
            state |= WALK_ONFLOOR;
            if (lastState & WALK_ONFLOOR) {
                if (floorHeight - lastFloorHeight < -stepUp && floorSlope > 0.9f)
                    lift += lastFloorHeight - floorHeight;
            }
        } else {
            state &= ~WALK_ONFLOOR;
        }
    } else {
        if (to.y - floor.y < height) {
            to.y = floor.y + height;
            floorHeight = floor.y;
            speed[1] = 0.0f;
            state |= WALK_ONFLOOR;
        } else {
            state &= ~WALK_ONFLOOR;
        }
    }
    location = to;
    int in = scene.GetEnvFlags(location);
    if (in & 1)
        state |= WALK_WATER;
    else
        state &= ~WALK_WATER;
    if (in & 4)
        state |= WALK_LAVA;
    else
        state &= ~WALK_LAVA;
    if (in & 2)
        state |= WALK_SLIME;
    else
        state &= ~WALK_SLIME;
    if (in & 8)
        state |= WALK_MUD;
    else
        state &= ~WALK_MUD;
    above = to;
    above[1] += probe;
    below = to;
    below[1] -= probe;
    int inAbove = scene.GetEnvFlags(above);
    int inBelow = scene.GetEnvFlags(below);
    if (!(inAbove & 1) && (inBelow & 1))
        state |= WALK_WATERSURFACE;
    else
        state &= ~WALK_WATERSURFACE;
    if (!(inAbove & 4) && (inBelow & 4))
        state |= WALK_LAVASURFACE;
    else
        state &= ~WALK_LAVASURFACE;
    if (!(inAbove & 2) && (inBelow & 2))
        state |= WALK_SLIMESURFACE;
    else
        state &= ~WALK_SLIMESURFACE;
    if (!(inAbove & 8) && (inBelow & 8))
        state |= WALK_MUDSURFACE;
    else
        state &= ~WALK_MUDSURFACE;
    location[1] -= height;
    if (scene.GetEnvFlags(location) & 8)
        state |= WALK_MUDFLOOR;
    else
        state &= ~WALK_MUDFLOOR;
    return 0;
}
