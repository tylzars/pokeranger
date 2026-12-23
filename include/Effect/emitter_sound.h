#pragma once

#include "types.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Effect/active_effect_stop.h"
#include "Effect/effect_sound_play.h"
#include "Effect/effect_sound_queue_add.h"

void PlayEmitterSound(EffectEmitter *emitter, EffectReqCsvRow *requestRow);
