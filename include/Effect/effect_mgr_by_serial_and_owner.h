#pragma once

#include "types.h"
#include "Effect/emitter_alloc.h"
#include "Effect/emitter_effect_spawn.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Collision/hit_area_add.h"
#include "Effect/effect_steering.h"

struct HitArea;

void SetEffectHitCallbackBySerial(EffectMgr *manager, EffectHandle *handle, void (*callback)(HitArea *, HitArea *));
void SetEffectViewCullBySerial(EffectMgr *manager, EffectHandle *handle, s32 cull);
EffectControl *FindFirstEffectBySerial(EffectMgr *manager, EffectHandle *handle);
void AddEffectHitArea(EffectMgr *manager, EffectEmitter *emitter, EffectControl *effect);
