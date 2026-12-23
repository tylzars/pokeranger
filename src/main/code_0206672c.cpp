#include "main/code_0206672c.h"

LineScrollLayer gLineScrollLayers[8] = {{0}};

#pragma thumb off

s32 func_0206675c(s32 p) {
    return gLineScrollLayers[p].mUnk_04;
}

void func_02066744(s32 p, s32 q) {
    gLineScrollLayers[p].mUnk_04 = q;
}

s32 func_0206672c(s32 p) {
    return gLineScrollLayers[p].mKind;
}
