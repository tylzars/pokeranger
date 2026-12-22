#include "main/code_02066ea4.h"

#pragma thumb off

PolygonEffect *func_02066ea4(PolygonEffect *p, s32 q) {
    u32 i;
    for (i = 0; i < 12; i++) {
        if (q == p[i].mUnk_30 && p[i].mUnk_34 != 0) {
            return &p[i];
        }
    }
    return 0;
}
