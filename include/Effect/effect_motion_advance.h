#pragma once

#include "types.h"

class Character;
#include "Collision/hit_area_effect_bonus.h"
#include "Pokemon/states_fly_away_and_circle.h"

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
