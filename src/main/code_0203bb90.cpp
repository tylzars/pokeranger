#include "main/code_0203bb90.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0203f704.h"
#include "main/code_0203fcf4.h"
#include "main/code_02047210.h"

#pragma thumb on

// Picks an idle Pokemon's next state from its idle action and chance; zero means no change.
u16 Pokemon::PickCaptureIdleState() {
    u32 chance = GetIdleActionChance();
    u32 noActionTimer = mNoActionTimer;
    // A newly set up Pokemon always acts; outside a capture it never does.
    if (mState == POKEMON_STATE_INITIAL) {
        chance = 100;
        noActionTimer = 0;
    } else if (mAccessMap->IsCaptureActive() == FALSE) {
        chance = 0;
    }
    // Two actions only change how the Pokemon rests or runs.
    switch (GetIdleAction()) {
        case POKEMON_IDLE_ACTION_TIMED_REST:
            if (IsFullyInView(this) != FALSE) {
                if (MapRandomBelow(100) < chance) {
                    if (mRestOverrideState == 0) {
                        mRestOverrideState = 1;
                        mStateValue = GetIdleActionValue();
                        return GetRestState();
                    }
                    mRestOverrideState = 0;
                }
            }
            break;
        case POKEMON_IDLE_ACTION_RUN:
            if (IsFullyInView(this) != FALSE) {
                if (MapRandomBelow(100) < chance) {
                    mRunning = TRUE;
                }
            }
            break;
    }
    // The other actions wait until the no-action time is over.
    if (noActionTimer == 0) {
        if (GetIdleAction() == POKEMON_IDLE_ACTION_FADE) {
            if (IsFullyInView(this) != FALSE && MapRandomBelow(100) < chance) {
                mActionEffectTimer = 1;
            } else {
                mActionEffectTimer = 2;
            }
        }
        if (chance > MapRandomBelow(100)) {
            if (GetIdleAction() == POKEMON_IDLE_ACTION_MOVE_ATTACK) {
                return POKEMON_STATE_MOVE_ATTACK;
            }
            if (IsInView() != FALSE) {
                switch (GetIdleAction()) {
                    case POKEMON_IDLE_ACTION_RECORD_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            mRepeatsEffect = TRUE;
                            return POKEMON_STATE_RECORD_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_RECORD_EFFECT_HEADING_IN_VIEW:
                        if (IsFullyInView(this) != FALSE && IsHeadingOutOfView(this) == FALSE) {
                            mRepeatsEffect = TRUE;
                            return POKEMON_STATE_RECORD_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_RECORD_EFFECT_OR_TURN:
                        if (IsFullyInView(this) != FALSE && IsHeadingOutOfView(this) == FALSE) {
                            mRepeatsEffect = TRUE;
                            return POKEMON_STATE_RECORD_EFFECT;
                        }
                        return POKEMON_STATE_TURN_TO_FOCUS;
                    case POKEMON_IDLE_ACTION_SMOKE_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_SMOKE_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_WEIGHTED_SMOKE_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_WEIGHTED_SMOKE_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_BLOCK_CAPTURE:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_BLOCK_CAPTURE;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_LANDING:
                        return POKEMON_STATE_LANDING;
                    case POKEMON_IDLE_ACTION_SPAWN_PAIR:
                        if (mHiddenInObject == 0 && IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_SPAWN_PAIR;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_CIRCLING:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_CIRCLING;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_HIDDEN_RUN:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_HIDDEN_RUN;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_TARGET_OTHER:
                        return PickOtherAsTarget();
                    case POKEMON_IDLE_ACTION_ATTACK:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_ATTACK;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_STREAM_SOUND:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_STREAM_SOUND;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_REACTING_STREAM_SOUND:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_REACTING_STREAM_SOUND;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_PEEK_OUT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_PEEK_OUT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_SHAKE:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_SHAKE;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_ACTION_EFFECT:
                        if (mActionEffectTimer == 0 && IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_ACTION_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_AHEAD_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_AHEAD_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_WARP:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_WARP;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_POLYGON_EFFECT:
                        // Aim for a point straight ahead at the action's distance.
                        if (IsFullyInView(this) != FALSE) {
                            s32 heading = mHeading;
                            Vec3 *position = GetPosition();
                            s32 pointX = position->x;
                            s32 pointY = position->y;
                            s32 pointZ = position->z;
                            s32 reach = GetIdleActionValue() << 9;
                            s32 sine;
                            sine = LookupSin(heading);
                            pointX += -(reach * sine) >> 12;
                            reach *= LookupCos(heading);
                            pointZ += -reach >> 12;
                            mTarget.x = pointX;
                            mTarget.y = pointY;
                            mTarget.z = pointZ;
                            return POKEMON_STATE_POLYGON_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_CIRCLE_POINT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_CIRCLE_POINT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_DROP_SHAKE:
                        if (mFlying == 0 && IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_DROP_SHAKE;
                        }
                        break;
                }
            }
        }
    }
    return 0;
}
