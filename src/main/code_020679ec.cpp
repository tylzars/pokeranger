#include "main/code_020679ec.h"

#pragma thumb off

PolygonEffect *func_020679ec(PolygonEffect *effects) {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (effects[i].mUnk_34 == 0) {
            return &effects[i];
        }
    }
    return NULL;
}
