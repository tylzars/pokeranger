#include "main/code_0206672c.h"

LineScrollLayer gLineScrollLayers[8] = {{0}};

#pragma thumb off

s32 GetLineScrollLayerState(s32 layer) {
    return gLineScrollLayers[layer].mUnk_04;
}

void SetLineScrollLayerState(s32 layer, s32 state) {
    gLineScrollLayers[layer].mUnk_04 = state;
}

s32 GetLineScrollLayerType(s32 layer) {
    return gLineScrollLayers[layer].mKind;
}
