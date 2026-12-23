#pragma once

#include "types.h"

class Character;
#include "main/code_020346f0.h"
#include "main/code_0206a318.h"

class Character;

#define EFFECT_END_LIFE 0
#define EFFECT_END_ANIM_LOOPS 1
#define EFFECT_END_RESIZED 2
#define EFFECT_END_FADED 3
EffectEmitter *SpawnEffect(EffectMgr *manager, u32 effectId, Character *owner, Vec3 *pos, Vec3 *direction, Vec3 *offset,
                           u16 duration, u16 targetMask, u16 strength, int endKind);
