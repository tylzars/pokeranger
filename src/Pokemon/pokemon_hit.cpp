#include "Pokemon/pokemon_hit.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/hit_time.h"
#include "fixed_divide_and_square_root.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_apply_hit.h"
#include "Pokemon/state_set.h"
#include "Pokemon/hop_hit_start.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Collision/hit_area_effect_id.h"
#include "Collision/hit_area_effect_finish.h"
#include "Collision/hit_area_effect_stop.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/effect_e0_at.h"
#include "Pokemon/effect_d7_at.h"
#include "Pokemon/effect_152_at.h"
#include "Pokemon/effects_c9_ca.h"
#include "Effect/effect_control_dtor.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Pokemon/effect_d7_set.h"
#include "Pokemon/effect_e0_set.h"
#include "Pokemon/sized_effect_158.h"
#include "Pokemon/sized_effect_14e.h"
#include "Pokemon/effect_152_set.h"
#include "Pokemon/record_effect_stop.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_alive_test.h"
#include "Effect/polygon_effect_remove_ref.h"
#include "Effect/effect_stop_by_serial.h"

// Percent rate for a hit type, 0 for none.
u32 Pokemon::GetHitRate(u32 hitType) {
    u32 rate = 0;
    switch (hitType) {
        case LINE_TYPE_NORMAL:
            rate = 100;
            break;
        case LINE_TYPE_DOKU:
            rate = mRecord->mHitRates->mHitType2Rate;
            break;
        case LINE_TYPE_HIKOU:
            rate = mRecord->mHitRates->mHitType4Rate;
            break;
        case LINE_TYPE_GHOST:
            rate = mRecord->mHitRates->mHitType7Rate;
            break;
        case LINE_TYPE_HONOO:
            rate = mRecord->mHitRates->mHitType9Rate;
            break;
        case LINE_TYPE_MIZU:
            rate = mRecord->mHitRates->mHitType10Rate;
            break;
        case LINE_TYPE_KUSA:
            rate = mRecord->mHitRates->mHitType12Rate;
            break;
        case LINE_TYPE_KOORI:
            rate = mRecord->mHitRates->mHitType13Rate;
            break;
        case LINE_TYPE_MUSI:
            rate = mRecord->mHitRates->mHitType5Rate;
            break;
        case LINE_TYPE_JIMEN:
            rate = mRecord->mHitRates->mHitType3Rate;
            break;
        case LINE_TYPE_IWA:
            rate = mRecord->mHitRates->mHitType6Rate;
            break;
        case LINE_TYPE_ESP:
            rate = mRecord->mHitRates->mHitType14Rate;
            break;
        case LINE_TYPE_KAKUTOU:
            rate = mRecord->mHitRates->mHitType1Rate;
            break;
        case LINE_TYPE_DENKI:
            rate = mRecord->mHitRates->mHitType11Rate;
            break;
        case 17:
            rate = mRecord->mHitRates->mHitType17Rate;
            break;
        case 18:
            rate = mRecord->mHitRates->mHitType18Rate;
            break;
    }
    return rate;
}

// State time for one hit type, scaled by this object's rate for it; 0 for no effect.
s32 Pokemon::GetHitTime(u32 hitType) {
    s32 time = GetHitRate(hitType);
    u32 base;
    if (time == 0) {
        return 0;
    }
    EnumInt k = (EnumInt) mRecord->mTypeIndex;
    base = (gPokemonDataTable->mTypeLines + k)[hitType * 20];
    if (base == 0) {
        return 0;
    }
    time = FX_DivS32(base * time, 100);
    if (hitType != LINE_TYPE_KAKUTOU) {
        time *= 10;
    }
    if (time == 0) {
        time = 1;
    }
    return time;
}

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

void Pokemon::StopEffects() {
    PolygonEffect *effect;
    PolygonEffect *noEffect;
    EffectEmitter *noEmitter;
    StopRecordEffect();
    effect = mPolygonEffect.mEffect;
    if (!(effect != NULL && mPolygonEffect.mId == effect->mId && effect->mPresent != 0)) {
        effect = NULL;
    }
    if (effect != NULL) {
        RemovePolygonEffectByRef(&mPolygonEffect);
        noEffect = NULL;
        mPolygonEffect.mEffect = noEffect;
        if (noEffect != NULL) {
            mPolygonEffect.mId = noEffect->mId;
        } else {
            mPolygonEffect.mId = 0;
        }
    }
    if (IsEffectAlive(&mStateEffect) != FALSE) {
        StopEffect(&mStateEffect);
        noEmitter = NULL;
        mStateEffect.mEmitter = noEmitter;
        if (noEmitter != NULL) {
            mStateEffect.mSerial = noEmitter->mSerial;
        } else {
            mStateEffect.mSerial = 0;
        }
    }
    SetSizedEffect14e(FALSE);
    SetSizedEffect158(FALSE);
    SetEffecte0(FALSE);
    SetEffectd7(FALSE);
    SetEffect152(FALSE);
    SetEffectc9(FALSE);
    SetEffectca(FALSE);
    mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
}
