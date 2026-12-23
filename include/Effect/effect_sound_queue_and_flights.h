#pragma once

#include "types.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/effect_sound_queue_add.h"

void StopEffectSound(EffectSoundRequest *queue, s32 playingId, s32 unused);
