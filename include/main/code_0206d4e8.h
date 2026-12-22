#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_020346f0.h"

void AdvanceEffectMotion(Unk020655e0B *effect);
void AdvanceEffectFollowOwnerXz(Unk020655e0B *effect);
void AdvanceEffectFollowOwner(Unk020655e0B *effect);
void AddEffectAnimOffset(Unk020655e0B *effect, UnkStruct_020346f0 *owner, Vec3 *pos);
void AdvanceEffectSlowing(Unk020655e0B *effect);
void AdvanceEffectArcToGround(Unk020655e0B *effect);
void AdvanceEffectWave(Unk020655e0B *effect);
void AdvanceEffectOutAndBack(Unk020655e0B *effect);
void AdvanceEffectArcDown(Unk020655e0B *effect);
void AdvanceEffectArcUp(Unk020655e0B *effect);
void AdvanceEffectArcPos(Unk020655e0B *effect, s32 isUp);
void AdvanceEffectStraight(Unk020655e0B *effect);
void AdvanceEffectArcSpeed(Unk020655e0B *effect);
void AdvanceActiveEffect(Unk020655e0B *effect);
void UpdateEffectHitArea(Unk020655e0B *effect);
