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
void PickOffViewPoint(Vec3 *result, UnkStruct_020346f0 *actor) {
    Vec3 point;
    Vec3 focus;
    GetFocusPosition(&focus, actor);
    *(Unk02040480A *) &point = *(Unk02040480A *) &focus;
    point.z -= actor->vfunc_76()->y;
    s32 quadrant;
    if (actor->func_020043d8() != 0) {
        quadrant = func_02044ab4(4);
    } else {
        quadrant = (actor->GetPointQuadrant(&point) + 2) & 3;
    }
    s32 margin = actor->mUnk_4b8->mUnk_08;
    margin = margin + margin;
    switch (quadrant) {
        case 0:
            if ((func_02044ab4(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += (margin + func_02044ab4(0x60)) << 9;
            } else {
                point.x += -(func_02044ab4(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
        case 1:
            if ((func_02044ab4(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += -(margin + func_02044ab4(0x60)) << 9;
            } else {
                point.x += -(func_02044ab4(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        case 2:
            if ((func_02044ab4(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += -(margin + func_02044ab4(0x60)) << 9;
            } else {
                point.x += (func_02044ab4(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        default:
            if ((func_02044ab4(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += (margin + func_02044ab4(0x60)) << 9;
            } else {
                point.x += (func_02044ab4(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
    }
    *(Unk02040480A *) result = *(Unk02040480A *) &point;
}
