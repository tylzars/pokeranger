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

void SetEffectHitCallback(EffectControl *effect, void (*callback)(HitArea *, HitArea *)) {
    HitArea *area;
    if (effect->mTargetMask == 0) {
        return;
    }
    area = GetEffectHitArea(effect);
    if (area != NULL) {
        area->mHitCallback = callback;
    }
}

void ClearEffectSteering(EffectControl *effect) {
    effect->mSteerMode = EFFECT_STEER_NONE;
    effect->mTurnPerFrame = 0;
}

void SetEffectSteerDirection(EffectControl *effect, Vec3 *direction, s32 turns) {
    effect->mSteerMode = EFFECT_STEER_DIRECTION;
    effect->mSteerDirection.x = direction->x;
    effect->mSteerDirection.y = direction->y;
    effect->mSteerDirection.z = direction->z;
    effect->mSteerDirection.y = 0;
    VEC_Normalize(&effect->mSteerDirection, &effect->mSteerDirection);
    effect->mTurnPerFrame = MUL_FIXED12_ROUNDED(turns, RADIANS_FULL_TURN);
}

static inline s32 MulByInverseLength(s32 dot, s32 inverse) {
    return MUL_FIXED12_ROUNDED(dot, inverse);
}

// Turns or moves an effect's velocity toward its steering direction or point.
void AdvanceEffectSteering(EffectControl *effect) {
    s32 invLenOrRate;
    s32 crossOrDist;
    s32 dot;
    s32 turnOrRatio;
    switch (effect->mSteerMode) {
        case EFFECT_STEER_NONE:
            break;
        case EFFECT_STEER_DIRECTION:
            if (effect->mVelocity.x == 0 && effect->mVelocity.z == 0) {
                return;
            }
            if (effect->mTurnPerFrame == 0) {
                return;
            }
            // The angle to turn comes from the dot product and its side from the cross product.
            invLenOrRate = ComputeInverseSqrt(MUL_FIXED12_ROUNDED(effect->mVelocity.x, effect->mVelocity.x) +
                                              MUL_FIXED12_ROUNDED(effect->mVelocity.z, effect->mVelocity.z));
            crossOrDist = MUL_FIXED12_ROUNDED(effect->mSteerDirection.x, effect->mVelocity.z) -
                          MUL_FIXED12_ROUNDED(effect->mSteerDirection.z, effect->mVelocity.x);
            dot = MUL_FIXED12_ROUNDED(effect->mSteerDirection.x, effect->mVelocity.x) +
                  MUL_FIXED12_ROUNDED(effect->mSteerDirection.z, effect->mVelocity.z);
            dot = MulByInverseLength(dot, invLenOrRate);
            turnOrRatio = 0;
            if (dot >= 0) {
                if (dot < 0x1000) {
                    turnOrRatio = LookupArcCos(dot >> 2);
                }
            } else {
                if (dot <= -0x1000) {
                    turnOrRatio = RADIANS_HALF_TURN;
                } else {
                    turnOrRatio = RADIANS_HALF_TURN - LookupArcCos(-dot >> 2);
                }
            }
            if (turnOrRatio > effect->mTurnPerFrame) {
                turnOrRatio = effect->mTurnPerFrame;
            } else {
                effect->mTurnPerFrame = 0;
            }
            if (crossOrDist < 0) {
                RotateVecY(&effect->mVelocity, -turnOrRatio);
            } else {
                RotateVecY(&effect->mVelocity, turnOrRatio);
            }
            break;
        case EFFECT_STEER_POINT:
            if (effect->mVelocity.x == 0 && effect->mVelocity.z == 0) {
                return;
            }
            if (effect->mTurnPerFrame == 0) {
                return;
            }
            {
                Vec3 pos = *effect->GetPosition();
                pos.x = effect->mSteerDirection.x - pos.x;
                pos.z = effect->mSteerDirection.z - pos.z;
                crossOrDist = FX_Sqrt(MUL_FIXED12_ROUNDED(pos.x, pos.x) + MUL_FIXED12_ROUNDED(pos.z, pos.z));
                // When steering to a point the turn value serves as the speed.
                invLenOrRate = effect->mTurnPerFrame;
                if (crossOrDist < invLenOrRate) {
                    pos.x = effect->mSteerDirection.x;
                    pos.z = effect->mSteerDirection.z;
                    SetBillboardPosition(*effect, pos);
                    effect->mVelocity.z = 0;
                    effect->mVelocity.x = effect->mVelocity.z;
                    effect->mTurnPerFrame = 0;
                } else {
                    turnOrRatio = DivideFixed(pos.x, crossOrDist);
                    effect->mVelocity.x = MUL_FIXED12_ROUNDED(turnOrRatio, invLenOrRate);
                    invLenOrRate = effect->mTurnPerFrame;
                    turnOrRatio = DivideFixed(pos.z, crossOrDist);
                    effect->mVelocity.z = MUL_FIXED12_ROUNDED(turnOrRatio, invLenOrRate);
                }
            }
            break;
    }
}
