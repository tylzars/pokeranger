#include "main/code_0206672c.h"

LineScrollLayer gLineScrollLayers[8] = {{0}};

#pragma thumb off

s32 GetLineScrollLayerState(s32 layer) {
    return gLineScrollLayers[layer].mState;
}

void SetLineScrollLayerState(s32 layer, s32 state) {
    gLineScrollLayers[layer].mState = state;
}

s32 GetLineScrollLayerType(s32 layer) {
    return gLineScrollLayers[layer].mKind;
}
