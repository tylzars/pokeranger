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
void Pokemon::ApplyHit(u32 flags, Unk020655e0 *source) {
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
        case 0x400: {
            s32 time14 = GetHitTime(14);
            if (ignoreHits == 0 && time14 != 0 && state != 69) {
                StopEffects();
                mStateValue = time14;
                mHitKind = 0;
                SetState(74);
            }
            break;
        }

        case 0x2: {
            if (mHopHitIgnoreTimer != 0) {
                break;
            }
            time9 = GetHitTime(9);
            if (ignoreHits != 0 || time9 == 0) {
                break;
            }
            if (state == 57 || state == 58 || state == 69) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time9 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time9;
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            mHitKind = 0;
            StartHopHitState(source->mUnk_46);
            break;
        }

        case 0x10: {
            if (mFlying != 0) {
                break;
            }
            if (vfunc_08()->y > 0) {
                break;
            }
            time12 = GetHitTime(12);
            if (ignoreHits != 0 || time12 == 0) {
                break;
            }
            if (state == 60) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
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
                effectPositionE0 = source->mUnk_00;
                SpawnEffecte0At(&effectPositionE0);
            }
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            mHitKind = 0;
            SetState(60);
            break;
        }

        case 0x100: {
            if (mFlying != 0) {
                break;
            }
            if (vfunc_08()->y > 0) {
                break;
            }
            time3 = GetHitTime(3);
            if (ignoreHits != 0 || time3 == 0) {
                break;
            }
            if (state == 61) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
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
                effectPositionD7 = source->mUnk_00;
                SpawnEffectd7At(&effectPositionD7);
            }
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            mHitKind = 0;
            SetState(61);
            break;
        }

        case 0x800: {
            time5 = GetHitTime(5);
            if (ignoreHits != 0 || time5 == 0) {
                break;
            }
            if (state == 63) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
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
                SetEffectc9(1);
            }
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            mHitKind = 0;
            SetState(63);
            break;
        }

        case 0x1000: {
            time6 = GetHitTime(6);
            if (ignoreHits != 0 || time6 == 0) {
                break;
            }
            if (state == 59) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time6 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time6;
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            if (source != NULL) {
                velocityPointer = (Vec3 *) (&source->mUnk_0c);
                areaVelocity = *velocityPointer;
                CopyVec(&mHitVelocity, &areaVelocity);
                mHitKind = 0;
                SetState(59);
            }
            break;
        }

        case 0x4: {
            time10 = GetHitTime(10);
            if (ignoreHits != 0 || time10 == 0 || source == NULL) {
                break;
            }
            if (GetHitEffectId(source) != 0x157) {
                if (IsHitEffectKept(source) == 0) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            if (state == 67 || state == 69) {
                break;
            }
            mStateExtraValue = source->mUnk_34->mEffectScaleX;
            if (mStateExtraValue >= 0x1000) {
                StopEffects();
                mStateValue = time10 + GetHitEffectBonus(source) / 10;
                StopHitEffect(source);
                mHitKind = 0;
                SetState(67);
            } else {
                RequestHitEffectFinish(source);
            }
            break;
        }

        case 0x200: {
            if (state == 68) {
                break;
            }
            time4 = GetHitTime(4);
            if (ignoreHits != 0 || time4 == 0 || state == 69 || source == NULL) {
                break;
            }
            StopEffects();
            mStateValue = time4 + GetHitEffectBonus(source) / 10;
            if (IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            velocityPointer = (Vec3 *) (&source->mUnk_0c);
            velocityCopy = *velocityPointer;
            scaledVelocity = velocityCopy;
            pushVelocity = *DivideVec(&scaledVelocity, 0x4000);
            CopyVec(&mHitVelocity, &pushVelocity);
            mHitKind = 0;
            SetState(68);
            break;
        }

        case 0x20: {
            if (mState69HitIgnoreTimer != 0) {
                break;
            }
            if (mFlying != 0) {
                break;
            }
            if (vfunc_08()->y > 0) {
                break;
            }
            time13 = GetHitTime(13);
            if (ignoreHits != 0 || time13 == 0) {
                break;
            }
            if (state == 69) {
                mUnk_659 = 1;
                break;
            }
            mUnk_659 = 1;
            StopEffects();
            if (source != NULL) {
                time13 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time13;
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            velocityPointer = &mCharacterVelocity;
            lastVelocity = *velocityPointer;
            CopyVec(&mHitVelocity, &lastVelocity);
            mHitKind = 0;
            SetState(69);
            break;
        }

        case 0x80: {
            time2 = GetHitTime(2);
            if (ignoreHits != 0 || time2 == 0) {
                break;
            }
            if (state == 64) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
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
                effectPosition152 = source->mUnk_00;
                SpawnEffect152At(&effectPosition152);
            }
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            mHitKind = 0;
            SetState(64);
            break;
        }

        case 0x2000: {
            time7 = GetHitTime(7);
            if (ignoreHits != 0 || time7 == 0) {
                break;
            }
            if (state == 62) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
                    RequestHitEffectFinish(source);
                }
                break;
            }
            StopEffects();
            if (source != NULL) {
                time7 += GetHitEffectBonus(source) / 10;
            }
            mStateValue = time7;
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            mHitKind = 0;
            SetState(62);
            break;
        }

        case 0x8:

        case 0x20000:

        case 0x40000:
            switch (flags & 0x67ffff) {
                case 8:
                    time = GetHitTime(11);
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
            if (source != NULL && IsHitEffectKept(source) == 0) {
                RequestHitEffectFinish(source);
            }
            mHitKind = 0;
            SetState(71);
            break;

        default:
            time = GetHitTime(0);
            if (ignoreHits != 0 || time == 0) {
                if (source != NULL && IsHitEffectKept(source) == 0) {
                    StopHitEffect(source);
                }
            } else if (state != 69 && state != 90) {
                StopEffects();
                mHitKind = 0;
                SetState(90);
            }
            break;
    }
}
