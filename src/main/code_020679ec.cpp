#include "main/code_020679ec.h"

#pragma thumb off

PolygonEffect *func_020679ec(PolygonEffect *p) {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (p[i].mUnk_34 == 0) {
            return &p[i];
        }
    }
    return 0;
}
