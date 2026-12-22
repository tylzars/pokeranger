#include "main/code_02041b14.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_0206be70.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041b14(int b) {
    if (b) {
        Vec3 *q = vfunc_80();
        Vec3 v;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        if (func_02042e0c()) {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x15a, &v, 0, 0, 0xffff);
        } else if (func_02042e24()) {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x158, &v, 0, 0, 0xffff);
        } else {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x159, &v, 0, 0, 0xffff);
        }
    } else if (func_02042e0c()) {
        func_0206bed8(&mUnk_2f8->mUnk_19b0, 0x15a, (s32) this);
    } else if (func_02042e24()) {
        func_0206bed8(&mUnk_2f8->mUnk_19b0, 0x158, (s32) this);
    } else {
        func_0206bed8(&mUnk_2f8->mUnk_19b0, 0x159, (s32) this);
    }
}
