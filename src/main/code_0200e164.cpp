#include "main/code_0200e164.h"
#include "main/code_0200f410.h"
#include "main/code_0200d250.h"

#pragma thumb off

static inline Vec3 GetPushHeadingVector(Player *character) {
    s32 heading = character->GetHeading();
    s32 sine;
    sine = LookupSin(heading);
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    direction.z = -LookupCos(heading);
    return direction;
}

// Puts the player into the asked-for state with its setup; FALSE for a state not handled here.
s32 Player::TryEnterState(s32 state) {
    BOOL accepted = FALSE;
    switch (state) {
        case PLAYER_STATE_REST:
            EnterRestState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_SECOND_POSE:
            EnterState2();
            accepted = TRUE;
            break;
        case PLAYER_STATE_JUMP_DOWN:
        case 42: {
            // Keep the player where it is and make that spot the landing point.
            Vec3 position = *GetPosition();
            SetupJumpDown();
            if (state == PLAYER_STATE_JUMP_DOWN) {
                EnterState41();
            } else if (state == 42) {
                EnterState42();
            }
            mPos.x = position.x;
            mPos.y = position.y;
            mPos.z = position.z;
            position.y = 0;
            mLandingPos.x = position.x;
            mLandingPos.y = position.y;
            mLandingPos.z = position.z;
            accepted = TRUE;
            break;
        }
        case 43:
        case 44:
        case PLAYER_STATE_FALL: {
            Vec3 position = *GetPosition();
            SetupFall();
            SetCharacterHeading(this, 0x3244);
            if (state == 43) {
                EnterState43();
            } else if (state == 44) {
                EnterState44();
            } else if (state == PLAYER_STATE_FALL) {
                EnterState45();
            }
            mPos.x = position.x;
            mPos.y = position.y;
            mPos.z = position.z;
            position.y = 0;
            mLandingPos.x = position.x;
            mLandingPos.y = position.y;
            mLandingPos.z = position.z;
            accepted = TRUE;
            break;
        }
        case PLAYER_STATE_DAMAGE: {
            // The next four states start with a knockback; only the last ignores the player's settings.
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
        case PLAYER_STATE_PUSH_BACK: {
            Vec3 push;
            push = GetPushHeadingVector(this);
            ScaleVec(&push, -409);
            push.y = 0x300;
            EnterState50(&push);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case PLAYER_STATE_ARRIVE_WAIT:
            EnterState52();
            accepted = TRUE;
            break;
        case PLAYER_STATE_WALK_IN:
            EnterState53();
            accepted = TRUE;
            break;
        case 54:
            EnterState54();
            accepted = TRUE;
            break;
        case PLAYER_STATE_SLIDE_IN:
            EnterState55();
            accepted = TRUE;
            break;
        case PLAYER_STATE_FADE_OUT:
            EnterState56();
            accepted = TRUE;
            break;
        case PLAYER_STATE_FADE_IN:
            EnterState57();
            accepted = TRUE;
            break;
        case PLAYER_STATE_SPIN_IN:
            EnterState58();
            accepted = TRUE;
            break;
        case PLAYER_STATE_DELAYED_SLIDE_IN:
            EnterState61(this, 0, 0);
            accepted = TRUE;
            break;
        case PLAYER_STATE_EXIT_WALK:
            EnterState60(this, GetPosition(), 0, 0, 0);
            accepted = TRUE;
            break;
        case PLAYER_STATE_SPIN_OUT:
            EnterState59();
            accepted = TRUE;
            break;
        case PLAYER_STATE_EXIT_WAIT:
            if (mState != PLAYER_STATE_CATCH_HOLD) {
                EnterState62();
            }
            accepted = TRUE;
            break;
        case PLAYER_STATE_POSE:
            EnterState9();
            accepted = TRUE;
            break;
        case PLAYER_STATE_HELD_POSE:
            EnterState10();
            accepted = TRUE;
            break;
        case PLAYER_STATE_STAND_FACE_DOWN:
            EnterState27();
            accepted = TRUE;
            break;
        case PLAYER_STATE_RIDE_SPIN:
            EnterState28();
            accepted = TRUE;
            break;
        case PLAYER_STATE_HOVER:
            EnterState29();
            accepted = TRUE;
            break;
    }
    return accepted;
}
