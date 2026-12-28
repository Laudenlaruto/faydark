// The part of Vehicle that comes from GameObject, with the virtual functions by their place in the vtable (unit main/Vehicle).
// Vehicle is not derived from GameObject itself yet: see vehicle.h.
#ifndef VEHICLEOBJECT_H
#define VEHICLEOBJECT_H

#include "item.h"

class VehicleObject {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x48 - 0x1C];
    virtual ~VehicleObject();                                   // 0x08
    virtual void vfn10();                                       // 0x10
    virtual void vfn18();                                       // 0x18
    virtual void vfn20();                                       // 0x20
    virtual void vfn28();                                       // 0x28
    virtual void vfn30();                                       // 0x30
    virtual void vfn38();                                       // 0x38
    virtual void vfn40();                                       // 0x40
    virtual void vfn48();                                       // 0x48
    virtual void vfn50();                                       // 0x50
    virtual void vfn58();                                       // 0x58
    virtual void vfn60();                                       // 0x60
    virtual void vfn68();                                       // 0x68
    virtual void vfn70();                                       // 0x70
    virtual void vfn78();                                       // 0x78
    virtual void vfn80();                                       // 0x80
    virtual void vfn88();                                       // 0x88
    virtual void vfn90();                                       // 0x90
    virtual void vfn98();                                       // 0x98
    virtual void vfnA0();                                       // 0xA0
    virtual void vfnA8();                                       // 0xA8
    virtual void vfnB0();                                       // 0xB0
    virtual void vfnB8();                                       // 0xB8
    virtual void eventC0();                                     // 0xC0
    virtual void vfnC8();                                       // 0xC8
    virtual void hitWall(Point3 *pos, Point3 *normal);          // 0xD0
    virtual void vfnD8();                                       // 0xD8
    virtual void vfnE0();                                       // 0xE0
    virtual int eventE8();                                      // 0xE8
};

#endif
