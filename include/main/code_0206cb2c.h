#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206e34c.h"
#include "main/code_0206df10.h"
#include "main/code_0206f0d0.h"
#define EFFECT_SPIN_SUBTRACT 1
#define EFFECT_SPIN_ADD 2
#define EFFECT_RESIZE_BOTH 1
#define EFFECT_RESIZE_Y 2
#define EFFECT_RESIZE_X 3

class UnkStruct_0206cb2c {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual Vec3 *func_v2();
};

void func_0206c598(Unk020655e0B *a);

s32 IsEffectInViewOrCull(Unk020655e0B *effect);
void AdvanceEffectAnimAndEnd(Unk020655e0B *effect);
void ShiftEffectHitArea(Unk020655e0B *effect);
void FinishEffect(Unk020655e0B *effect);
void SpawnEffectAtObject(Unk020655e0B *effect, u32 effectId, u16 targetMask);
void SpawnTrailEffect(Unk020655e0B *effect);
void AdvanceEffectAlpha(Unk020655e0B *effect);
void AdvanceEffectResize(Unk020655e0B *effect);
void AdvanceEffectSpin(Unk020655e0B *effect);
s32 AdvanceEffectEndCondition(Unk020655e0B *effect, s32 animEnding);
