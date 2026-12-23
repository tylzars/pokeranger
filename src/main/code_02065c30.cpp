#include "main/code_02065c30.h"
#include "main/code_0206672c.h"
#include "main/code_0201dba4.h"
#include "main/code_02065b34.h"

#pragma thumb off

void OpenLineScrollSplit(LineScrollMgr *mgr, u32 layerMask) {
    u32 layer;
    s32 *params;
    for (layer = 0; layer < 8; layer++, layerMask >>= 1) {
        if (layerMask & 1) {
            if (func_0206672c(layer) == 2) {
                if (func_0206675c(layer) == LINE_SCROLL_STATE_IDLE) {
                    func_02066744(layer, LINE_SCROLL_STATE_STARTING);
                } else if (func_0206675c(layer) == LINE_SCROLL_STATE_ENDING) {
                    params = &gLineScrollLayers[layer].mOffset;
                    params[3] = params[4] - params[3];
                    func_02066744(layer, LINE_SCROLL_STATE_STARTING);
                }
            }
        }
    }
}

void CloseLineScrollSplit(LineScrollMgr *mgr, u32 layerMask) {
    u32 layer;
    s32 *params;
    for (layer = 0; layer < 8; layer++, layerMask >>= 1) {
        if (layerMask & 1) {
            if (func_0206672c(layer) == 2) {
                if (func_0206675c(layer) == LINE_SCROLL_STATE_RUNNING) {
                    func_02066744(layer, LINE_SCROLL_STATE_ENDING);
                } else if (func_0206675c(layer) == LINE_SCROLL_STATE_STARTING) {
                    params = &gLineScrollLayers[layer].mOffset;
                    params[3] = params[4] - params[3];
                    func_02066744(layer, LINE_SCROLL_STATE_ENDING);
                }
            }
        }
    }
}
