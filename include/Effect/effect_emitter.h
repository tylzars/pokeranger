#pragma once

#include "types.h"
#include "Effect/emitter_release.h"
#include "Character/character_mgr.h"
#include "Effect/effect_sequence.h"
#include "Character/character_handle.h"
#include "Collision/hit_area_find.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_csv_tables.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_file_cache.h"
#include "Math/random.h"
#include "Pokemon/states_fly_away_and_circle.h"

extern EffectSequencePool *gEffectSequencePool;

BOOL StartEffectSequenceById(EffectMgr *manager, u32 effectId, Character *owner, u8 hitTargets, EffectEmitter *emitter);

#define EFFECT_EMIT_NONE 0
#define EFFECT_EMIT_SINGLE 1
#define EFFECT_EMIT_RING 2
#define EFFECT_EMIT_ALL_AROUND 3
#define EFFECT_EMIT_SINGLE_4 4
#define EFFECT_EMIT_UPWARD 5
#define EFFECT_EMIT_JITTERED 6
#define EFFECT_EMIT_FAN_NARROW 7
#define EFFECT_EMIT_FAN_MEDIUM 8
#define EFFECT_EMIT_FAN_WIDE 9
#define EFFECT_EMIT_SINGLE_10 10
#define EFFECT_EMIT_FALLING 11
void InitEffectEmitter(EffectMgr *manager, u32 effectId, Character *owner, u16 targetMask, u16 strength,
                       EffectEmitter *emitter, EffectReqCsvRow *request);

EffectControl *SpawnEmitterEffect(EffectMgr *manager, EffectEmitter *emitter);

void EmitEffects(EffectMgr *manager, EffectEmitter *emitter);
void EmitFallingEffects(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsJittered(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsUpward(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectsAllAround(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectRing(EffectMgr *manager, EffectEmitter *emitter);
void EmitEffectFan(EffectMgr *manager, EffectEmitter *emitter, s32 angle);
void AdvanceEffectEmitters(EffectMgr *mgr);

class Character;


#define EFFECT_END_LIFE 0
#define EFFECT_END_ANIM_LOOPS 1
#define EFFECT_END_RESIZED 2
#define EFFECT_END_FADED 3
EffectEmitter *SpawnEffect(EffectMgr *manager, u32 effectId, Character *owner, Vec3 *pos, Vec3 *direction, Vec3 *offset,
                           u16 duration, u16 targetMask, u16 strength, s32 endKind);
