#include "main/code_02040b80.h"
#include "main/code_02040018.h"
#include "main/code_0203f27c.h"
#include "main/code_020043d8.h"
#include "main/code_02040d7c.h"
#include "main/code_02044ab4.h"

#pragma thumb on

void func_02040b80(Vec3 *o, UnkStruct_020346f0 *a) {
    Vec3 v;
    Vec3 t;
    func_02040d7c(&t, a);
    *(Unk02040480A *) &v = *(Unk02040480A *) &t;
    v.z -= a->vfunc_76()->y;
    s32 r;
    if (func_020043d8(a) != 0) {
        r = func_02044ab4(4);
    } else {
        r = (func_02040d28(a, &v) + 2) & 3;
    }
    s32 m = a->mUnk_4b8->mUnk_08;
    m = m + m;
    switch (r) {
        case 0:
            if ((func_02044ab4(2) & 1) != 0) {
                v.x += -(m + 0x80) << 9;
                v.z += (m + func_02044ab4(0x60)) << 9;
            } else {
                v.x += -(func_02044ab4(0x80) + m) << 9;
                v.z += (m + 0x60) << 9;
            }
            break;
        case 1:
            if ((func_02044ab4(2) & 1) != 0) {
                v.x += -(m + 0x80) << 9;
                v.z += -(m + func_02044ab4(0x60)) << 9;
            } else {
                v.x += -(func_02044ab4(0x80) + m) << 9;
                v.z += -(m + 0x60) << 9;
            }
            break;
        case 2:
            if ((func_02044ab4(2) & 1) != 0) {
                v.x += (m + 0x80) << 9;
                v.z += -(m + func_02044ab4(0x60)) << 9;
            } else {
                v.x += (func_02044ab4(0x80) + m) << 9;
                v.z += -(m + 0x60) << 9;
            }
            break;
        default:
            if ((func_02044ab4(2) & 1) != 0) {
                v.x += (m + 0x80) << 9;
                v.z += (m + func_02044ab4(0x60)) << 9;
            } else {
                v.x += (func_02044ab4(0x80) + m) << 9;
                v.z += (m + 0x60) << 9;
            }
            break;
    }
    *(Unk02040480A *) o = *(Unk02040480A *) &v;
}

int func_02040d28(UnkStruct_020346f0 *a, Vec3 *b) {
    if (a->vfunc_76()->x < b->x) {
        if (a->vfunc_76()->z < b->z) {
            return 1;
        }
        return 0;
    }
    if (a->vfunc_76()->z < b->z) {
        return 2;
    }
    return 3;
}
