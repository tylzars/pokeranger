#pragma once

#include "types.h"

class Unk020519ccH;
class EffectControl;
struct Unk0206e77c;

s32 GetLayerSortDepth(s32 layer);
void DrawEffect(EffectControl *effect, s32 tint);
void AdvanceEffectAtPlayRate(EffectControl *effect);
void InitEffectArc(EffectControl *effect);
void InitEffectArcToGround(EffectControl *effect);
void InitEffectOutAndBack(EffectControl *effect);
void InitEffectSlowing(EffectControl *effect);
void InitEffectMotion(EffectControl *effect);
void SetEffectAnimByHeading(EffectControl *effect, s32 heading);
void SetEffectAnimByOwnerAnim(EffectControl *effect, s32 ownerAnimIndex, s32 directionMode);
void ConstructEffectEmitter(Unk0206e77c *emitter);
void UpdateEffectMgr(Unk020519ccH *mgr);
void AdvanceAllEffectsAtPlayRate(Unk020519ccH *mgr);
void DrawAllEffects(Unk020519ccH *mgr, s32 tint);
void DrawParticleEffects(Unk020519ccH *mgr, s32 tint);

typedef struct Unk020f46b8 {
    Unk020f46b8() {
        mUnk_50 = 0;
    }
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[0x4e];
    /* 50 */ s32 mUnk_50;
} Unk020f46b8;

extern Unk020f46b8 data_020f46b8;
