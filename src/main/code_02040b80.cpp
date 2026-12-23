#include "main/code_02040b80.h"
#include "main/code_02040018.h"
#include "main/code_0203f27c.h"
#include "main/code_020043d8.h"
#include "main/code_02040d7c.h"
#include "main/code_02044ab4.h"

#pragma thumb on

int UnkStruct_020346f0::GetPointQuadrant(Vec3 *point) {
    if (vfunc_76()->x < point->x) {
        if (vfunc_76()->z < point->z) {
            return 1;
        }
        return 0;
    }
    if (vfunc_76()->z < point->z) {
        return 2;
    }
    return 3;
}

// Picks a point just outside the view around the focus position.
Vec3 PickOffViewPoint(UnkStruct_020346f0 *actor) {
    Vec3 point = GetFocusPosition(actor);
    point.z -= actor->vfunc_76()->y;
    s32 quadrant;
    if (actor->func_020043d8() != 0) {
        quadrant = MapRandomBelow(4);
    } else {
        quadrant = (actor->GetPointQuadrant(&point) + 2) & 3;
    }
    s32 margin = actor->mRecord->mSize;
    margin = margin + margin;
    switch (quadrant) {
        case 0:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += (margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += -(MapRandomBelow(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
        case 1:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += -(margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += -(MapRandomBelow(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        case 2:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += -(margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += (MapRandomBelow(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        default:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += (margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += (MapRandomBelow(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
    }
    return point;
}
