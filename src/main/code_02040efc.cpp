#include "main/code_02040efc.h"
#include "main/code_0203f27c.h"
#include "main/code_020415d8.h"
#include "main/code_02042a5c.h"

#pragma thumb on

// Sets the body offset and radius for the facing and scale, or a zero offset when off.
void UnkStruct_020346f0::func_02040efc(s32 b) {
    Vec3 v;
    Vec3 w;
    s32 t;
    s32 x;
    s32 y;
    s32 z;
    s32 d;
    if (b != 0) {
        Unk0203f27cB *p = mUnk_4b8;
        x = p->mUnk_05;
        y = p->mUnk_06;
        z = p->mUnk_07;
        if ((u32) GetFacing() >= 2) {
            x = -x;
        }
        x = (x + (mUnk_2b2 >> 8)) << 9;
        t = mUnk_2b4 >> 8;
        t = -t;
        y = (y + t) << 9;
        z = z << 9;
        if (mGrown != 0) {
            d = mUnk_78.x / 16;
            mUnk_3e8 = ((d * mUnk_4b8->mBodyRadius) >> 12) << 9;
            x = (x * d) >> 12;
            y = (y * d) >> 12;
            z = (z * d) >> 12;
        } else {
            mUnk_3e8 = mUnk_4b8->mBodyRadius << 9;
        }
        func_020b1468(&v, x, y, z);
        mUnk_3a8 = v.x;
        mUnk_3ac = v.y;
        mUnk_3b0 = v.z;
    } else {
        func_020b1468(&w, 0, 0, 0);
        mUnk_3a8 = w.x;
        mUnk_3ac = w.y;
        mUnk_3b0 = w.z;
        mUnk_3e8 = func_02042a5c();
    }
}
