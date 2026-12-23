#include "main/code_020679ec.h"

#pragma thumb off

PolygonEffect *FindFreePolygonEffect(PolygonEffect *effects) {
    s32 i;
    for (i = 0; i < POLYGON_EFFECT_COUNT; i++) {
        if (effects[i].mPresent == 0) {
            return &effects[i];
        }
    }
    return NULL;
}
