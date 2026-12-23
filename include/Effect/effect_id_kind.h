#pragma once

#include "types.h"

BOOL IsBillboardEffectId(u32 effectId);

#define EFFECT_ID_LAST_POLYGON 16
#define EFFECT_ID_LAST_BILLBOARD 0x18c
#define EFFECT_ID_FIRST_SEQUENCE 0x18d
BOOL IsSequenceEffectId(u32 effectId);
BOOL IsPolygonEffectId(u32 effectId);
