#pragma once

#include "types.h"

class Character;
#include "main/code_020655e0.h"
#include "main/code_020346f0.h"

class Character;

void AdvanceEffectMotion(EffectControl *effect);
void AdvanceEffectFollowOwnerXz(EffectControl *effect);
void AdvanceEffectFollowOwner(EffectControl *effect);
void AddEffectAnimOffset(EffectControl *effect, Character *owner, Vec3 *pos);
void AdvanceEffectSlowing(EffectControl *effect);
void AdvanceEffectArcToGround(EffectControl *effect);
void AdvanceEffectWave(EffectControl *effect);
void AdvanceEffectOutAndBack(EffectControl *effect);
void AdvanceEffectArcDown(EffectControl *effect);
void AdvanceEffectArcUp(EffectControl *effect);
void AdvanceEffectArcPos(EffectControl *effect, BOOL isUp);
void AdvanceEffectStraight(EffectControl *effect);
void AdvanceEffectArcSpeed(EffectControl *effect);
void AdvanceActiveEffect(EffectControl *effect);
void UpdateEffectHitArea(EffectControl *effect);
