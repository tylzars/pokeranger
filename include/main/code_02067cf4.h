#pragma once

#include "types.h"

struct PolygonEffect;

typedef struct PolygonEffectRef {
    /* 00 */ struct PolygonEffect *mEffect;
    /* 04 */ s32 mId;
} PolygonEffectRef;

void SetPolygonEffectRef(PolygonEffectRef *ref, PolygonEffect *effect);
