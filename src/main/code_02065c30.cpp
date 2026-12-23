#include "main/code_02065c30.h"
#include "main/code_0206672c.h"
#include "main/code_0201dba4.h"
#include "main/code_02065b34.h"

#pragma thumb off

void OpenLineScrollSplit(LineScrollMgr *mgr, u32 layerMask) {
    u32 layer;
    s32 *params;
    for (layer = 0; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if (layerMask & 1) {
            if (GetLineScrollLayerType(layer) == LINE_SCROLL_TYPE_SPLIT) {
                if (GetLineScrollLayerState(layer) == LINE_SCROLL_STATE_IDLE) {
                    SetLineScrollLayerState(layer, LINE_SCROLL_STATE_STARTING);
                } else if (GetLineScrollLayerState(layer) == LINE_SCROLL_STATE_ENDING) {
                    params = &gLineScrollLayers[layer].mOffset;
                    params[3] = params[4] - params[3];
                    SetLineScrollLayerState(layer, LINE_SCROLL_STATE_STARTING);
                }
            }
        }
    }
}

void CloseLineScrollSplit(LineScrollMgr *mgr, u32 layerMask) {
    u32 layer;
    s32 *params;
    for (layer = 0; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if (layerMask & 1) {
            if (GetLineScrollLayerType(layer) == LINE_SCROLL_TYPE_SPLIT) {
                if (GetLineScrollLayerState(layer) == LINE_SCROLL_STATE_RUNNING) {
                    SetLineScrollLayerState(layer, LINE_SCROLL_STATE_ENDING);
                } else if (GetLineScrollLayerState(layer) == LINE_SCROLL_STATE_STARTING) {
                    params = &gLineScrollLayers[layer].mOffset;
                    params[3] = params[4] - params[3];
                    SetLineScrollLayerState(layer, LINE_SCROLL_STATE_ENDING);
                }
            }
        }
    }
}
