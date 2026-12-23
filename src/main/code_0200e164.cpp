#include "main/code_0200e164.h"
#include "main/code_0200f410.h"
#include "main/code_0200d250.h"

#pragma thumb off

static inline Vec3 GetPushHeadingVector(UnkStruct_02007bc4 *character) {
    s32 heading = character->vfunc_138();
    s32 sine;
    if (heading >= 0) {
        sine = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        sine = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    if (heading < 0) {
        heading = -heading;
    }
    direction.z = -gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return direction;
}

s32 UnkStruct_02007bc4::TryEnterState(s32 state) {
    BOOL accepted = FALSE;
    switch (state) {
        case 1:
            EnterRestState();
            accepted = TRUE;
            break;
        case 2:
            EnterState2();
            accepted = TRUE;
            break;
        case 41:
        case 42: {
            Vec3 position = *vfunc_130();
            SetupJumpDown();
            if (state == 41) {
                EnterState41();
            } else if (state == 42) {
                EnterState42();
            }
            mPosX = position.x;
            mPosY = position.y;
            mPosZ = position.z;
            position.y = 0;
            mLandingPos.x = position.x;
            mLandingPos.y = position.y;
            mLandingPos.z = position.z;
            accepted = TRUE;
            break;
        }
        case 43:
        case 44:
        case 45: {
            Vec3 position = *vfunc_130();
            SetupFall();
            SetCharacterHeading(this, 0x3244);
            if (state == 43) {
                EnterState43();
            } else if (state == 44) {
                EnterState44();
            } else if (state == 45) {
                EnterState45();
            }
            mPosX = position.x;
            mPosY = position.y;
            mPosZ = position.z;
            position.y = 0;
            mLandingPos.x = position.x;
            mLandingPos.y = position.y;
            mLandingPos.z = position.z;
            accepted = TRUE;
            break;
        }
        case 46: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -((mPlayerParams->mKnockbackSpeed << 12) / 100));
            push.y = (mPlayerParams->mKnockbackRiseSpeed << 9) / 60;
            EnterDamageState(&push, (mPlayerParams->mKnockbackGravity << 9) / 3600);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case 49: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -((mPlayerParams->mState49PushSpeed << 12) / 100));
            push.y = (mPlayerParams->mState49RiseSpeed << 9) / 60;
            EnterState49(&push);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case 48: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -((mPlayerParams->mState48PushSpeed << 12) / 100));
            push.y = (mPlayerParams->mState48RiseSpeed << 9) / 60;
            EnterState48(&push);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case 50: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -409);
            push.y = 0x300;
            EnterState50(&push);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case 52:
            EnterState52();
            accepted = TRUE;
            break;
        case 53:
            EnterState53();
            accepted = TRUE;
            break;
        case 54:
            EnterState54();
            accepted = TRUE;
            break;
        case 55:
            EnterState55();
            accepted = TRUE;
            break;
        case 56:
            EnterState56();
            accepted = TRUE;
            break;
        case 57:
            EnterState57();
            accepted = TRUE;
            break;
        case 58:
            EnterState58();
            accepted = TRUE;
            break;
        case 61:
            EnterState61(this, 0, 0);
            accepted = TRUE;
            break;
        case 60:
            EnterState60(this, vfunc_130(), 0, 0, 0);
            accepted = TRUE;
            break;
        case 59:
            EnterState59();
            accepted = TRUE;
            break;
        case 62:
            if (mState != 13) {
                EnterState62();
            }
            accepted = TRUE;
            break;
        case 9:
            EnterState9();
            accepted = TRUE;
            break;
        case 10:
            EnterState10();
            accepted = TRUE;
            break;
        case 27:
            EnterState27();
            accepted = TRUE;
            break;
        case 28:
            EnterState28();
            accepted = TRUE;
            break;
        case 29:
            EnterState29();
            accepted = TRUE;
            break;
    }
    return accepted;
}
