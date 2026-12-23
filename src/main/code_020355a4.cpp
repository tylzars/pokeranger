#include "main/code_020355a4.h"
#include "main/code_02040018.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"
#include "main/code_02041724.h"
#include "main/code_0204307c.h"
#include "main/code_0203fe8c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02035760.h"
#include "main/code_02042d84.h"
#include "main/code_02047210.h"

#pragma thumb on

void Map::RequestStopCapture() {}

void Pokemon::EndCapturedState() {
    int b = GetCapturePercent();
    SetAnimation(0);
    mCaptureStarted = 0;
    mCaptureOrder = 0;
    ResetCaptureCount();
    SetCollisionEnabled(1);
    mCaptureSucceeded = 0;
    ResetActionFields();
    s32 x = mNoActionTimer;
    if (x < 30) {
        mNoActionTimer = 30;
    }
    if (DoesVanish()) {
        SpawnEffectPairBelow();
        if (mCanHide != 0) {
            mHidden = 1;
        }
    }
    if (IsSpecies230To235() != 0 && b >= 100) {
        int c = GetCharacterId();
        if (c == 231 || c == 233 || c == 235) {
            mAccessMap->RequestStopCapture();
            SetState(115);
        } else {
            mStateValue = 1;
            SetState(94);
        }
    } else if (TryStartActionState() == 0) {
        SetState(2);
    }
}

void Pokemon::SetRecordAnim() {
    int b = 0;
    switch (mRecord->mCaptureParams->mRecordAnimKind) {
        case 1:
            b = 1;
            break;
        case 2:
            b = 3;
            break;
        case 3:
            b = 5;
            break;
        case 4:
            b = 12;
            break;
        case 5:
            b = 13;
            break;
    }
    SetAnimation(b);
}

// Rock the roll angle from side to side with random pauses
void Pokemon::UpdateWobble() {
    s32 g;
    if (mStateExtraValue == 0) {
        mStateValue = mStateValue + 1;
        s32 b = mRecord->mDrawParams->mWobbleAngle;
        s32 c = (s16) mAngle;
        s32 d = ((mStateValue >> 2 & 1) != 0) ? (1) : (-1);
        g = b * d;
        mAngle = g + c;
        s32 e = mBodyOffsetZ;
        s32 f = mBodyOffsetX;
        mPivotX = f;
        mPivotY = e;
        if ((mStateValue - 2) % 16 == 0) {
            mStateExtraValue = (u8) MapRandomBelow(20);
        }
    } else {
        mStateExtraValue = mStateExtraValue - 1;
    }
}
