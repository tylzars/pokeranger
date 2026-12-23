#pragma once

#include "types.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_file_cache.h"
#include "Effect/emitter_init.h"
#include "Effect/emitter_alloc.h"
#include "Math/random_next.h"

EffectControl *SpawnEmitterEffect(EffectMgr *manager, EffectEmitter *emitter);
