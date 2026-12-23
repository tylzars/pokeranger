#include "main/code_0200cd7c.h"
#include "main/code_02014158.h"
#include "main/code_02002e6c.h"
#include "main/code_0200568c.h"
#include "main/code_020b132c.h"

#pragma thumb off

// Picks what an NPC can hit; its collision is on only while it is nearly still and in no party.
void Player::UpdateNpcCollision() {
    u8 wasEnabled;
    s32 enable;
    s32 unused;
    Vec3 movement;
    if (mKind == 2) {
        if (mCharacterFlags & 0x80000) {
            mTargetMask = 1;
        } else {
            mTargetMask = 32;
        }
        if (mFlags & COLLISION_FLAG_ENABLED) {
            wasEnabled = 1;
        } else {
            wasEnabled = 0;
        }
        if (mCharacterFlags & CHARACTER_FLAG_NO_NPC_COLLISION) {
            enable = 0;
        } else if (GetMemberIndex() != 255) {
            enable = 0;
        } else {
            Vec3 *lastPosition = &mPrevPos;
            movement = *lastPosition;
            SubtractVecCopy(&movement, *GetPosition());
            enable = GetVecLengthXZ(&movement) < 512;
        }
        if (enable != 0) {
            if (wasEnabled == 0 && mControl == NULL) {
                mFlags = mFlags | COLLISION_FLAG_ENABLED;
            }
        } else if (wasEnabled != 0) {
            mFlags = mFlags & ~COLLISION_FLAG_ENABLED;
        }
    }
}

s32 PlayerPad::GetMoveX() {
    return mMoveX;
}

s32 PlayerPad::GetMoveY() {
    return mMoveY;
}

// Sets the move input: the leader reads the pad and the other party members steer to follow.
void Player::UpdateMoveInput() {
    s32 x;
    s32 y;
    if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        SetCharacterTurnEnabled(this, FALSE);
    }
    if (mKind == 1) {
        s32 memberIndex = GetMemberIndex();
        if (memberIndex == 0) {
            if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
                y = 0;
                x = 0;
            } else {
                mPlayerPad.UpdateControl(this);
                x = mPlayerPad.GetMoveX();
                y = mPlayerPad.GetMoveY();
            }
            // While this timer runs the two axes are swapped or flipped by the chosen rotation.
            if (mStatusValues.mCondition4Timer != 0) {
                if (mInputRotation == 0) {
                    x = mPlayerPad.GetMoveY();
                    y = -mPlayerPad.GetMoveX();
                } else if (mInputRotation == 1) {
                    x = -mPlayerPad.GetMoveX();
                    y = -mPlayerPad.GetMoveY();
                } else if (mInputRotation == 2) {
                    x = -mPlayerPad.GetMoveY();
                    y = mPlayerPad.GetMoveX();
                }
            }
            mMoveInputX = x;
            mMoveInputY = y;
        } else if (memberIndex == -1) {
            mMoveInputX = 0;
            mMoveInputY = 0;
        } else {
            SteerToFollowPosition(&mPlayerPad, this, mPartyIndex, memberIndex);
            mMoveInputX = mPlayerPad.GetMoveX();
            mMoveInputY = mPlayerPad.GetMoveY();
        }
    } else if (mKind == 2 && mPartyIndex != -1) {
        s32 memberIndex = GetMemberIndex();
        if (memberIndex == 0) {
            mMoveInputX = 0;
            mMoveInputY = 0;
        } else if (memberIndex == -1) {
            mMoveInputX = 0;
            mMoveInputY = 0;
        } else {
            SteerToFollowPosition(&mPlayerPad, this, mPartyIndex, memberIndex);
            mMoveInputX = mPlayerPad.GetMoveX();
            mMoveInputY = mPlayerPad.GetMoveY();
        }
    } else {
        mPlayerPad.mUnk_28 = 1;
        mMoveInputX = 0;
        mMoveInputY = 0;
    }
}

// An NPC in the party that stays blocked for over 60 frames passes walls until the spot is free.
void UpdateNpcWallPass(Player *npc) {
    Vec3 movement;
    if (npc->GetMemberIndex() != 255 && npc->mKind == 2) {
        if (npc->mPassingWalls == 0) {
            u8 blocked = npc->mHit;
            movement = *npc->GetPosition();
            Vec3 *lastPosition = &npc->mPrevPos;
            SubtractVecCopy(&movement, *lastPosition);
            if (GetVecLengthXZ(&movement) > 1024) {
                blocked = 0;
            }
            if (blocked != 0) {
                if (npc->mWallPassTimer != 0) {
                    npc->mBlockedFrames = npc->mBlockedFrames + 1;
                }
                npc->mWallPassTimer = 5;
                if (npc->mBlockedFrames > 60) {
                    npc->mPassingWalls = TRUE;
                    npc->mWallPassTimer = 10;
                }
            } else if (npc->mWallPassTimer != 0) {
                npc->mWallPassTimer = npc->mWallPassTimer - 1;
                if (npc->mWallPassTimer == 0) {
                    npc->mBlockedFrames = 0;
                }
            }
        } else {
            if (npc->mWallPassTimer != 0) {
                npc->mWallPassTimer = npc->mWallPassTimer - 1;
            }
            if (npc->mWallPassTimer == 0) {
                if (IsProbeAreaFree(*npc, npc->GetPosition()) != FALSE) {
                    npc->mPassingWalls = FALSE;
                    npc->mBlockedFrames = 0;
                    npc->mWallPassTimer = 0;
                } else {
                    npc->mWallPassTimer = 10;
                }
            }
        }
    }
}
