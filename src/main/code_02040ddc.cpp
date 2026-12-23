#include "main/code_02040ddc.h"
#include "main/code_0203f27c.h"
#include "main/code_02058510.h"

#pragma thumb on

// Undoes the growth and restores the starting radius.
void Pokemon::ResetGrowth() {
    Vec3 start;
    mGrown = FALSE;
    SetVec(&start, 0x10000, 0x10000, 0x1000);
    mUnk_70.x = start.x;
    mUnk_70.y = start.y;
    mUnk_70.z = start.z;
    mBodyRadius = mRecord->mBodyRadius << 9;
}

int Pokemon::IsBlockedPosition(Vec3 *position) {
    s32 flags = GetProbeNonFlowCollisionAt(&(MapColl &) *this, position);
    s32 mask = 6;
    if (mKind == 0 || mKind == 2) {
        mask |= 0x20000000;
    }
    if ((flags & mask) != 0) {
        return TRUE;
    }
    return FALSE;
}

int Pokemon::IsNoRestPosition(Vec3 *position) {
    if ((GetProbeNonFlowCollisionAt(&(MapColl &) *this, position) & 0x10000000) != 0) {
        return TRUE;
    }
    return FALSE;
}

// TRUE for movers that vanish rather than moving off.
int Pokemon::DoesVanish() {
    switch (mMoveKind) {
        case 26:
        case 28:
        case 29:
        case 30:
        case 38:
            return TRUE;
    }
    if (mCanHide != 0 && mHidden != 0) {
        return TRUE;
    }
    return FALSE;
}

int Pokemon::ShouldSkipHop() {
    int group = func_020022cc();
    if (group == 28 || group == 29 || group == 82) {
        return TRUE;
    }
    return FALSE;
}
