#include "main/code_0200cd7c.h"
#include "main/code_02014158.h"
#include "main/code_02002e6c.h"
#include "main/code_0200568c.h"

#pragma thumb off

// Picks what an NPC can hit; its collision is on only while it is nearly still and in no party.
void UnkStruct_02007bc4::UpdateNpcCollision() {
    u8 wasEnabled;
    s32 enable;
    s32 d;
    Vec3 movement;
    Vec3 current;
    if (mKind == 2) {
        if (mCharacterFlags & 0x80000) {
            mKindAndTargetBits[1] = 1;
        } else {
            mKindAndTargetBits[1] = 32;
        }
        if (mUnk_2bf & COLLISION_FLAG_ENABLED) {
            wasEnabled = 1;
        } else {
            wasEnabled = 0;
        }
        if (mCharacterFlags & 0x40000000) {
            enable = 0;
        } else if (vfunc_18c() != 255) {
            enable = 0;
        } else {
            Vec3 *lastPosition = &mPrevPos;
            movement = *lastPosition;
            current = *vfunc_130();
            SubtractFromVec(&movement, &current);
            enable = GetVecLengthXZ(&movement) < 512;
        }
        if (enable != 0) {
            if (wasEnabled == 0 && mControl == 0) {
                mUnk_2bf = mUnk_2bf | COLLISION_FLAG_ENABLED;
            }
        } else if (wasEnabled != 0) {
            mUnk_2bf = mUnk_2bf & ~COLLISION_FLAG_ENABLED;
        }
    }
}

s32 PlayerPad::func_v3() {
    return mMoveX;
}

s32 PlayerPad::func_v4() {
    return mMoveY;
}

void UnkStruct_02007bc4::func_0200cedc() {
    s32 x;
    s32 y;
    if (mRideKind == 4) {
        SetCharacterTurnEnabled(this, FALSE);
    }
    if (mKind == 1) {
        s32 memberIndex = vfunc_18c();
        if (memberIndex == 0) {
            if (mRideKind == 4) {
                y = 0;
                x = 0;
            } else {
                ((PlayerPad *) &mUnk_490)->func_v2(this);
                x = ((PlayerPad *) &mUnk_490)->func_v3();
                y = ((PlayerPad *) &mUnk_490)->func_v4();
            }
            if (mCondition4Timer != 0) {
                if (mUnk_6e6 == 0) {
                    x = ((PlayerPad *) &mUnk_490)->func_v4();
                    y = -((PlayerPad *) &mUnk_490)->func_v3();
                } else if (mUnk_6e6 == 1) {
                    x = -((PlayerPad *) &mUnk_490)->func_v3();
                    y = -((PlayerPad *) &mUnk_490)->func_v4();
                } else if (mUnk_6e6 == 2) {
                    x = -((PlayerPad *) &mUnk_490)->func_v4();
                    y = ((PlayerPad *) &mUnk_490)->func_v3();
                }
            }
            mUnk_3fc = x;
            mUnk_400 = y;
        } else if (memberIndex == -1) {
            mUnk_3fc = 0;
            mUnk_400 = 0;
        } else {
            SteerToFollowPosition(((PlayerPad *) &mUnk_490), this, mPartyIndex, memberIndex);
            mUnk_3fc = ((PlayerPad *) &mUnk_490)->func_v3();
            mUnk_400 = ((PlayerPad *) &mUnk_490)->func_v4();
        }
    } else if (mKind == 2 && mPartyIndex != -1) {
        s32 memberIndex = vfunc_18c();
        if (memberIndex == 0) {
            mUnk_3fc = 0;
            mUnk_400 = 0;
        } else if (memberIndex == -1) {
            mUnk_3fc = 0;
            mUnk_400 = 0;
        } else {
            SteerToFollowPosition(((PlayerPad *) &mUnk_490), this, mPartyIndex, memberIndex);
            mUnk_3fc = ((PlayerPad *) &mUnk_490)->func_v3();
            mUnk_400 = ((PlayerPad *) &mUnk_490)->func_v4();
        }
    } else {
        mUnk_4b8 = 1;
        mUnk_3fc = 0;
        mUnk_400 = 0;
    }
}

// An NPC in the party that stays blocked for over 60 frames passes walls until the spot is free.
void UpdateNpcWallPass(UnkStruct_02007bc4 *npc) {
    Vec3 movement;
    Vec3 last;
    if (npc->vfunc_18c() != 255 && npc->mKind == 2) {
        if (npc->mUnk_564 == 0) {
            u8 blocked = npc->mHit;
            movement = *npc->vfunc_130();
            Vec3 *lastPosition = &npc->mPrevPos;
            last = *lastPosition;
            SubtractFromVec(&movement, &last);
            if (GetVecLengthXZ(&movement) > 1024) {
                blocked = 0;
            }
            if (blocked != 0) {
                if (npc->mUnk_566 != 0) {
                    npc->mUnk_565 = npc->mUnk_565 + 1;
                }
                npc->mUnk_566 = 5;
                if (npc->mUnk_565 > 60) {
                    npc->mUnk_564 = TRUE;
                    npc->mUnk_566 = 10;
                }
            } else if (npc->mUnk_566 != 0) {
                npc->mUnk_566 = npc->mUnk_566 - 1;
                if (npc->mUnk_566 == 0) {
                    npc->mUnk_565 = 0;
                }
            }
        } else {
            if (npc->mUnk_566 != 0) {
                npc->mUnk_566 = npc->mUnk_566 - 1;
            }
            if (npc->mUnk_566 == 0) {
                if (IsProbeAreaFree(&npc->mProbe, npc->vfunc_130()) != 0) {
                    npc->mUnk_564 = FALSE;
                    npc->mUnk_565 = 0;
                    npc->mUnk_566 = 0;
                } else {
                    npc->mUnk_566 = 10;
                }
            }
        }
    }
}
