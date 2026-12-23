#include "main/code_02040ddc.h"
#include "main/code_0203f27c.h"
#include "main/code_02058510.h"

#pragma thumb on

// Undoes the growth and restores the starting radius.
void UnkStruct_020346f0::ResetGrowth() {
    Vec3 start;
    mGrown = FALSE;
    func_020b1468(&start, 0x10000, 0x10000, 0x1000);
    mUnk_78.x = start.x;
    mUnk_78.y = start.y;
    mUnk_78.z = start.z;
    mUnk_3e8 = mUnk_4b8->mBodyRadius << 9;
}

int UnkStruct_020346f0::IsBlockedPosition(Vec3 *position) {
    s32 flags = GetProbeNonFlowCollisionAt(&mUnk_2fc, position);
    s32 mask = 6;
    if (mKind == 0 || mKind == 2) {
        mask |= 0x20000000;
    }
    if ((flags & mask) != 0) {
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::IsNoRestPosition(Vec3 *position) {
    if ((GetProbeNonFlowCollisionAt(&mUnk_2fc, position) & 0x10000000) != 0) {
        return TRUE;
    }
    return FALSE;
}

// TRUE for movers that vanish rather than moving off.
int UnkStruct_020346f0::DoesVanish() {
    switch (mMoveKind) {
        case 26:
        case 28:
        case 29:
        case 30:
        case 38:
            return TRUE;
    }
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::ShouldSkipHop() {
    int group = vfunc_7();
    if (group == 28 || group == 29 || group == 82) {
        return TRUE;
    }
    return FALSE;
}
