#include "main/code_0206df10.h"
#include "types.h"
#include "main/code_020b1218.h"
#include "main/code_020b12cc.h"
#include "main/code_020b1478.h"
#include "main/code_02007010.h"
#include "main/code_0206cb2c.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "fixed_vector_math.h"

#pragma thumb off

void SetEffectHitCallback(EffectControl *effect, void (*callback)(Unk02024a4c *, Unk020655e0 *)) {
    HitAreaView *area;
    if (effect->mUnk_302 == 0) {
        return;
    }
    area = GetEffectHitArea(effect);
    if (area != NULL) {
        area->mHitCallback = callback;
    }
}

void ClearEffectSteering(EffectControl *effect) {
    effect->mUnk_339_6 = EFFECT_STEER_NONE;
    effect->mUnk_324 = 0;
}

void SetEffectSteerDirection(EffectControl *effect, Vec3 *direction, s32 turns) {
    effect->mUnk_339_6 = EFFECT_STEER_DIRECTION;
    effect->mUnk_318.x = direction->x;
    effect->mUnk_318.y = direction->y;
    effect->mUnk_318.z = direction->z;
    effect->mUnk_318.y = 0;
    VEC_Normalize(&effect->mUnk_318, &effect->mUnk_318);
    effect->mUnk_324 = MUL_FIXED12_ROUNDED(turns, 0x6488);
}

static inline s32 MulByInverseLength(s32 dot, s32 inverse) {
    return MUL_FIXED12_ROUNDED(dot, inverse);
}

void AdvanceEffectSteering(EffectControl *effect) {
    s32 invLenOrRate;
    s32 crossOrDist;
    s32 dot;
    s32 turnOrRatio;
    switch (effect->mUnk_339_6) {
        case EFFECT_STEER_NONE:
            break;
        case EFFECT_STEER_DIRECTION:
            if (effect->mUnk_2c0.x == 0 && effect->mUnk_2c0.z == 0) {
                return;
            }
            if (effect->mUnk_324 == 0) {
                return;
            }
            invLenOrRate = ComputeInverseSqrt(MUL_FIXED12_ROUNDED(effect->mUnk_2c0.x, effect->mUnk_2c0.x) +
                                              MUL_FIXED12_ROUNDED(effect->mUnk_2c0.z, effect->mUnk_2c0.z));
            crossOrDist = MUL_FIXED12_ROUNDED(effect->mUnk_318.x, effect->mUnk_2c0.z) -
                          MUL_FIXED12_ROUNDED(effect->mUnk_318.z, effect->mUnk_2c0.x);
            dot = MUL_FIXED12_ROUNDED(effect->mUnk_318.x, effect->mUnk_2c0.x) +
                  MUL_FIXED12_ROUNDED(effect->mUnk_318.z, effect->mUnk_2c0.z);
            dot = MulByInverseLength(dot, invLenOrRate);
            turnOrRatio = 0;
            if (dot >= 0) {
                if (dot < 0x1000) {
                    turnOrRatio = LookupArcCos(dot >> 2);
                }
            } else {
                if (dot <= -0x1000) {
                    turnOrRatio = 0x3244;
                } else {
                    turnOrRatio = 0x3244 - LookupArcCos(-dot >> 2);
                }
            }
            if (turnOrRatio > effect->mUnk_324) {
                turnOrRatio = effect->mUnk_324;
            } else {
                effect->mUnk_324 = 0;
            }
            if (crossOrDist < 0) {
                RotateVecY(&effect->mUnk_2c0, -turnOrRatio);
            } else {
                RotateVecY(&effect->mUnk_2c0, turnOrRatio);
            }
            break;
        case EFFECT_STEER_POINT:
            if (effect->mUnk_2c0.x == 0 && effect->mUnk_2c0.z == 0) {
                return;
            }
            if (effect->mUnk_324 == 0) {
                return;
            }
            {
                Vec3 pos = *effect->vfunc_08();
                pos.x = effect->mUnk_318.x - pos.x;
                pos.z = effect->mUnk_318.z - pos.z;
                crossOrDist = FX_Sqrt(MUL_FIXED12_ROUNDED(pos.x, pos.x) + MUL_FIXED12_ROUNDED(pos.z, pos.z));
                invLenOrRate = effect->mUnk_324;
                if (crossOrDist < invLenOrRate) {
                    pos.x = effect->mUnk_318.x;
                    pos.z = effect->mUnk_318.z;
                    SetBillboardPosition(effect, &pos);
                    effect->mUnk_2c0.z = 0;
                    effect->mUnk_2c0.x = effect->mUnk_2c0.z;
                    effect->mUnk_324 = 0;
                } else {
                    turnOrRatio = DivideFixed(pos.x, crossOrDist);
                    effect->mUnk_2c0.x = MUL_FIXED12_ROUNDED(turnOrRatio, invLenOrRate);
                    invLenOrRate = effect->mUnk_324;
                    turnOrRatio = DivideFixed(pos.z, crossOrDist);
                    effect->mUnk_2c0.z = MUL_FIXED12_ROUNDED(turnOrRatio, invLenOrRate);
                }
            }
            break;
    }
}
