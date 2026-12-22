#include "main/code_02040b80.h"
#include "main/code_02040018.h"
#include "main/code_0203f27c.h"
#include "main/code_020043d8.h"
#include "main/code_02040d7c.h"
#include "main/code_02044ab4.h"

#pragma thumb on

int UnkStruct_020346f0::func_02040d28(Vec3 *b) {
    if (vfunc_76()->x < b->x) {
        if (vfunc_76()->z < b->z) {
            return 1;
        }
        return 0;
    }
    if (vfunc_76()->z < b->z) {
        return 2;
    }
    return 3;
}

void func_02040b80(Vec3 *o, UnkStruct_020346f0 *a) {
    Vec3 v;
    Vec3 t;
    GetFocusPosition(&t, a);
    *(Unk02040480A *) &v = *(Unk02040480A *) &t;
    v.z -= a->vfunc_76()->y;
    s32 r;
    if (a->func_020043d8() != 0) {
        r = func_02044ab4(4);
    } else {
        r = (a->func_02040d28(&v) + 2) & 3;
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
