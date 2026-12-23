#include "main/code_02040efc.h"
#include "main/code_0203f27c.h"
#include "main/code_020415d8.h"
#include "main/code_02042a5c.h"

#pragma thumb on

// Sets the body offset and radius for the facing and scale, or a zero offset when off.
void UnkStruct_020346f0::SetBodyOffsetAndRadius(s32 enable) {
    Vec3 offset;
    Vec3 zero;
    s32 yShift;
    s32 x;
    s32 y;
    s32 z;
    s32 scale;
    if (enable != 0) {
        Unk0203f27cB *record = mRecord;
        x = record->mUnk_05;
        y = record->mUnk_06;
        z = record->mUnk_07;
        if ((u32) GetFacing() >= 2) {
            x = -x;
        }
        x = (x + (mUnk_2b2 >> 8)) << 9;
        yShift = mUnk_2b4 >> 8;
        yShift = -yShift;
        y = (y + yShift) << 9;
        z = z << 9;
        if (mGrown != 0) {
            scale = mUnk_78.x / 16;
            mUnk_3e8 = ((scale * mRecord->mBodyRadius) >> 12) << 9;
            x = (x * scale) >> 12;
            y = (y * scale) >> 12;
            z = (z * scale) >> 12;
        } else {
            mUnk_3e8 = mRecord->mBodyRadius << 9;
        }
        func_020b1468(&offset, x, y, z);
        mUnk_3a8 = offset.x;
        mUnk_3ac = offset.y;
        mUnk_3b0 = offset.z;
    } else {
        func_020b1468(&zero, 0, 0, 0);
        mUnk_3a8 = zero.x;
        mUnk_3ac = zero.y;
        mUnk_3b0 = zero.z;
        mUnk_3e8 = GetSizeClassExtent();
    }
}
