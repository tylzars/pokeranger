#include "main/code_0206e808.h"
#include "main/code_0206e838.h"

#pragma thumb off

BOOL IsBillboardEffectId(u32 effectId) {
    if (IsPolygonEffectId(effectId) != FALSE) {
        return FALSE;
    }
    return IsSequenceEffectId(effectId) == FALSE;
}
