#include "main/code_02065b34.h"
#include "main/code_0201dba4.h"
#include "main/code_0206672c.h"

#pragma thumb off

void StopLineScrollWaves(LineScrollMgr *mgr, u32 layerMask) {
    u32 layer = 0;
    s32 state = 0;
    s32 amplitude = 0;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (GetLineScrollLayerType(layer) == LINE_SCROLL_TYPE_WAVE) {
                SetLineScrollLayerState(layer, state);
                gLineScrollLayers[layer].mAmplitude = amplitude;
            }
        }
    }
}

void StopLineScrollsOfKind(LineScrollMgr *mgr, u32 layerMask, s32 type) {
    u32 layer = 0;
    s32 state = 0;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (type == GetLineScrollLayerType(layer)) {
                SetLineScrollLayerState(layer, state);
                ResetLineScrollBgOffset(layer);
            }
        }
    }
}

BOOL CanStartLineScroll(LineScrollMgr *mgr, s32 layer, u32 priority) {
    if (GetLineScrollLayerState(layer) == LINE_SCROLL_STATE_IDLE) {
        return TRUE;
    }
    return mgr->mLayerPriority[layer] <= priority;
}
