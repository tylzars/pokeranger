#include "main/code_0203f354.h"
#include "main/code_0203f838.h"
#include "main/code_0202cb30.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02047210.h"

#pragma thumb on

int Pokemon::TryPickRandomTarget() {
    if (mState != 0x32) {
        const Vec3 &targetPos = PickOffViewPoint(this);
        mTarget.x = targetPos.x;
        mTarget.y = targetPos.y;
        mTarget.z = targetPos.z;
        mTargetSet = TRUE;
        mRunning = TRUE;
        return 0x32;
    }
    return 0;
}

// Enters a state picked by group number and record action; TRUE when handled.
BOOL Pokemon::TryStartActionState() {
    s32 state = 0;
    u32 action = GetCaptureAction();
    switch (GetCharacterId()) {
        case 8:
            if (mCaptureCount != 0 || mState == 0x5c) {
                SetPokemonSpecies(this, 6);
                state = 0x5f;
            }
            break;
        case 0xdb:
            if (mFlying == 0) {
                mFlying = 1;
                state = 0x58;
            }
            break;
        case 0x88:
            mSpeciesTimerExpired = state;
            mSpeciesTimer = MapRandomBelow(0xb4) + 0xe10;
            mEffectSeriesInterval = (mEffectSeriesTimer = state);
            SetPokemonSpecies(this, 0x89);
            state = 0x60;
            break;
        case 0x89:
            if (mCaptureCount != 0 || mState == 0x5c) {
                mSpeciesTimerExpired = 0;
                mSpeciesTimer = MapRandomBelow(300) + 0x2d0;
                mEffectSeriesInterval = (mEffectSeriesTimer = 0);
                SetPokemonSpecies(this, 0x88);
            }
            break;
        case 0xe4:
            if (mState != 0x5c) {
                return TRUE;
            }
            break;
    }
    if (state == 0) {
        switch (action) {
            case 0x40:
                mRestOverrideState = 1;
                mStateValue = GetCaptureActionTime();
                state = (u16) GetRestState();
                break;
            case 0x28:
                state = TryPickRandomTarget();
                break;
            case 0x20:
                mRepeatsEffect = 1;
                state = GetRecordEffectState();
                break;
            case 0x24:
                state = GetRecordEffectState();
                if (state == 8) {
                    state = 12;
                }
                break;
            case 0x38:
                if (mHiddenInObject == 0 && mState != 0x34) {
                    state = 0x34;
                }
                break;
            case 0x2a:
                mSpawnsEffect7a = 1;
                mJumpStreamSoundEnabled = 0;
                mStateValue = GetCaptureActionTime();
                state = 0x54;
                break;
            case 0x2b:
                mSpawnsEffect7a = 0;
                mJumpStreamSoundEnabled = 0;
                mStateValue = GetCaptureActionTime();
                state = 0x54;
                break;
            case 0x39:
                state = 0x20;
                break;
            case 0x3a:
                state = 0x57;
                break;
            case 0x3b:
                state = 0x36;
                break;
            case 0x3c:
                state = 0x2b;
                break;
            case 0x3d:
                if (mState != 0x25) {
                    state = 0x25;
                }
                break;
            case 0x3f:
                if (mState != 0xe) {
                    state = mHeading;
                    Vec3 *position = GetPosition();
                    s32 x = position->x;
                    s32 y = position->y;
                    s32 z = position->z;
                    s32 distance = GetIdleActionValue() << 9;
                    s32 angleIndex;
                    s32 sine;
                    if (state >= 0) {
                        angleIndex = ((state << 16) / 0x6488) & 0xffff;
                        sine = gSinCosTable[(angleIndex >> 4) * 2];
                    } else {
                        angleIndex = ((-state << 16) / 0x6488) & 0xffff;
                        sine = -gSinCosTable[(angleIndex >> 4) * 2];
                    }
                    x += -(distance * sine) >> 12;
                    if (state < 0) {
                        state = -state;
                    }
                    angleIndex = ((state << 16) / 0x6488) & 0xffff;
                    distance *= gSinCosTable[(angleIndex >> 4) * 2 + 1];
                    z += -distance >> 12;
                    mTarget.x = x;
                    mTarget.y = y;
                    mTarget.z = z;
                    state = 0xe;
                }
                break;
        }
    }
    if (state == 0 && GetCharacterId() == 0xce && mAccessMap->mWeather.mPulseKiriOn == 0) {
        SetPokemonSpecies(this, 0xcf);
        mSpeciesTimer = 0x30c;
        state = 0x2f;
    }
    if (state != 0) {
        mLineHitReaction = 0;
        StopEffects();
        mAnim.mStepsPerCall = 1;
        if (state != 0x32) {
            mTargetSet = FALSE;
        }
        SetState(state);
        return TRUE;
    }
    return FALSE;
}
