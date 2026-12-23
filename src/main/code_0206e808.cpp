#include "main/code_0206e808.h"
#include "main/code_0206e838.h"

#pragma thumb off

// Effect ids pick the system: polygon effects first, then billboard effects, then sequences.
BOOL IsPolygonEffectId(u32 effectId) {
    return effectId <= EFFECT_ID_LAST_POLYGON;
}

BOOL IsSequenceEffectId(u32 effectId) {
    return effectId > EFFECT_ID_LAST_BILLBOARD;
}

BOOL IsBillboardEffectId(u32 effectId) {
    if (IsPolygonEffectId(effectId) != FALSE) {
        return FALSE;
    }
    return IsSequenceEffectId(effectId) == FALSE;
}

#pragma thumb on
