#pragma once

#include "types.h"
#include "Effect/effect_emitter.h"

void ReleaseEffectEmitter(EffectEmitter *emitter);

#include "Map/map.h"

BOOL IsPointInCurrentView(Vec3 *point);

BOOL IsPointInMapView(Map *map, Vec3 *point);

#include "Effect/jagged_beam_create_and_stops.h"
#include "Effect/effect_control.h"
#include "Effect/effect_sound_queue.h"

void PlayEmitterSound(EffectEmitter *emitter, EffectReqCsvRow *requestRow);

BOOL IsBillboardEffectId(u32 effectId);

#define EFFECT_ID_LAST_POLYGON 16
#define EFFECT_ID_LAST_BILLBOARD 0x18c
#define EFFECT_ID_FIRST_SEQUENCE 0x18d
BOOL IsSequenceEffectId(u32 effectId);
BOOL IsPolygonEffectId(u32 effectId);
