#include "main/code_0203ea1c.h"
#include "main/code_0203f224.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02043054.h"
#include "main/code_020655e0.h"
#include "main/code_02065658.h"
#include "main/code_02065688.h"
#include "main/code_020656a4.h"
#include "main/code_020b132c.h"
#include "main/code_02041a8c.h"
#include "main/code_02041a04.h"
#include "main/code_02041954.h"
#include "main/code_0204186c.h"
#include "main/code_0206e34c.h"

// Applies the flags of an object that hit this one and enters the matching state.
void Pokemon::ApplyHit(u32 flags, HitArea *source) {
    u8 ignoreHits = mIgnoresHits;
    s32 time = 0;
    u16 state = mState;
    s32 time7;
    s32 time2;
    s32 time13;
    s32 time6;
    s32 time5;
    s32 time3;
    s32 time12;
    s32 time9;
    s32 time10;
    s32 time4;
    Vec3 areaVelocity;
    Vec3 effectPositionE0;
    Vec3 effectPositionD7;
    Vec3 pushVelocity;
    Vec3 scaledVelocity;
    Vec3 lastVelocity;
    Vec3 effectPosition152;
    Vec3 *velocityPointer;
    Vec3 velocityCopy;
    switch (flags & 0x67ffff) {
        case HIT_AREA_KIND_HELD: {
            s32 time14 = GetHitTime(LINE_TYPE_ESP);
            if (ignoreHits == 0 && time14 != 0 && state != POKEMON_STATE_PAUSED) {
                StopEffects();
                mStateValue = time14;
                mHitKind = HIT_KIND_NONE;
                SetState(POKEMON_STATE_HELD);
            }
            break;
        }

        case HIT_AREA_KIND_HOP: {
            if (mHopHitIgnoreTimer != 0) {
                break;
            }
            time9 = GetHitTime(LINE_TYPE_HONOO);
            if (ignoreHits != 0 || time9 == 0) {
                break;
            }
            if (state == POKEMON_STATE_HOP_THEN_RUN || state == POKEMON_STATE_HOP_BACK ||
                state == POKEMON_STATE_PAUSED) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time9 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time9;
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            mHitKind = HIT_KIND_NONE;
            StartHopHitState(source->mStrength);
            break;
        }

        case 0x10: {
            if (mFlying != 0) {
                break;
            }
            if (GetPosition()->y > 0) {
                break;
            }
            time12 = GetHitTime(LINE_TYPE_KUSA);
            if (ignoreHits != 0 || time12 == 0) {
                break;
            }
            if (state == 60) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time12 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time12;
            if (source != NULL) {
                effectPositionE0 = source->mPos;
                SpawnEffecte0At(&effectPositionE0);
            }
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            mHitKind = HIT_KIND_NONE;
            SetState(60);
            break;
        }

        case 0x100: {
            if (mFlying != 0) {
                break;
            }
            if (GetPosition()->y > 0) {
                break;
            }
            time3 = GetHitTime(LINE_TYPE_JIMEN);
            if (ignoreHits != 0 || time3 == 0) {
                break;
            }
            if (state == 61) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time3 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time3;
            if (source != NULL) {
                effectPositionD7 = source->mPos;
                SpawnEffectd7At(&effectPositionD7);
            }
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            mHitKind = HIT_KIND_NONE;
            SetState(61);
            break;
        }

        case 0x800: {
            time5 = GetHitTime(LINE_TYPE_MUSI);
            if (ignoreHits != 0 || time5 == 0) {
                break;
            }
            if (state == 63) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time5 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time5;
            if (source != NULL) {
                SetEffectc9(TRUE);
            }
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            mHitKind = HIT_KIND_NONE;
            SetState(63);
            break;
        }

        case 0x1000: {
            time6 = GetHitTime(LINE_TYPE_IWA);
            if (ignoreHits != 0 || time6 == 0) {
                break;
            }
            if (state == 59) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time6 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time6;
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            if (source != NULL) {
                velocityPointer = &source->mVelocity;
                areaVelocity = *velocityPointer;
                CopyVec(&mHitVelocity, &areaVelocity);
                mHitKind = HIT_KIND_NONE;
                SetState(59);
            }
            break;
        }

        case HIT_AREA_KIND_FLOAT: {
            time10 = GetHitTime(LINE_TYPE_MIZU);
            if (ignoreHits != 0 || time10 == 0 || source == NULL) {
                break;
            }
            if (GetHitEffectId(source) != 0x157) {
                if (IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            if (state == POKEMON_STATE_FLOAT || state == POKEMON_STATE_PAUSED) {
                break;
            }
            mStateExtraValue = source->mEffect->mEffectScaleX;
            if (mStateExtraValue >= 0x1000) {
                StopEffects();
                mStateValue = time10 + GetHitEffectBonus(source) / 10;
                StopHitEffect(source);
                mHitKind = HIT_KIND_NONE;
                SetState(POKEMON_STATE_FLOAT);
            } else {
                RequestHitEffectFinish(source);
            }
            break;
        }

        case HIT_AREA_KIND_KNOCKBACK: {
            if (state == POKEMON_STATE_KNOCKBACK) {
                break;
            }
            time4 = GetHitTime(LINE_TYPE_HIKOU);
            if (ignoreHits != 0 || time4 == 0 || state == POKEMON_STATE_PAUSED || source == NULL) {
                break;
            }
            StopEffects();
            mStateValue = time4 + GetHitEffectBonus(source) / 10;
            if (IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            velocityPointer = &source->mVelocity;
            velocityCopy = *velocityPointer;
            scaledVelocity = velocityCopy;
            pushVelocity = *DivideVec(&scaledVelocity, 0x4000);
            CopyVec(&mHitVelocity, &pushVelocity);
            mHitKind = HIT_KIND_NONE;
            SetState(POKEMON_STATE_KNOCKBACK);
            break;
        }

        case HIT_AREA_KIND_PAUSE: {
            if (mState69HitIgnoreTimer != 0) {
                break;
            }
            if (mFlying != 0) {
                break;
            }
            if (GetPosition()->y > 0) {
                break;
            }
            time13 = GetHitTime(LINE_TYPE_KOORI);
            if (ignoreHits != 0 || time13 == 0) {
                break;
            }
            if (state == POKEMON_STATE_PAUSED) {
                mUnk_659 = 1;
                break;
            }
            mUnk_659 = 1;
            StopEffects();
            if (source != NULL) {
                time13 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time13;
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            velocityPointer = &mCharacterVelocity;
            lastVelocity = *velocityPointer;
            CopyVec(&mHitVelocity, &lastVelocity);
            mHitKind = HIT_KIND_NONE;
            SetState(POKEMON_STATE_PAUSED);
            break;
        }

        case HIT_AREA_KIND_CONDITION8: {
            time2 = GetHitTime(LINE_TYPE_DOKU);
            if (ignoreHits != 0 || time2 == 0) {
                break;
            }
            if (state == 64) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time2 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time2;
            if (source != NULL) {
                effectPosition152 = source->mPos;
                SpawnEffect152At(&effectPosition152);
            }
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            mHitKind = HIT_KIND_NONE;
            SetState(64);
            break;
        }

        case HIT_AREA_KIND_ORBIT: {
            time7 = GetHitTime(LINE_TYPE_GHOST);
            if (ignoreHits != 0 || time7 == 0) {
                break;
            }
            if (state == POKEMON_STATE_ORBITING_EFFECT) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time7 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time7;
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            mHitKind = HIT_KIND_NONE;
            SetState(POKEMON_STATE_ORBITING_EFFECT);
            break;
        }

        case 0x8:

        case 0x20000:

        case 0x40000:
            switch (flags & 0x67ffff) {
                case 8:
                    time = GetHitTime(LINE_TYPE_DENKI);
                    break;

                case 0x20000:
                    time = GetHitTime(17);
                    break;

                case 0x40000:
                    time = GetHitTime(18);
                    break;
            }

            if (ignoreHits != 0 || time == 0) {
                break;
            }
            StopEffects();
            if (source != NULL) {
                time += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time;
            if (source != NULL && IsHitEffectKept(source) == FALSE) {
                RequestHitEffectFinish(source);
            }
            mHitKind = HIT_KIND_NONE;
            SetState(POKEMON_STATE_HIT_BOUNCE);
            break;

        default:
            time = GetHitTime(LINE_TYPE_NORMAL);
            if (ignoreHits != 0 || time == 0) {
                if (source != NULL && IsHitEffectKept(source) == FALSE) {
                    StopHitEffect(source);
                }
            } else if (state != POKEMON_STATE_PAUSED && state != POKEMON_STATE_HIT_SPIN) {
                StopEffects();
                mHitKind = HIT_KIND_NONE;
                SetState(POKEMON_STATE_HIT_SPIN);
            }
            break;
    }
}
