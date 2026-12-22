#include "main/code_02065b34.h"
#include "main/code_0201dba4.h"
#include "main/code_0206672c.h"

#pragma thumb off

void func_02065bc8(Unk020f458c *mgr, u32 layerMask) {
    u32 layer = 0;
    s32 state = 0;
    s32 amplitude = 0;
    for (; layer < 8; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (func_0206672c(layer) == 1) {
                func_02066744(layer, state);
                data_020f4590[layer].mUnk_10 = amplitude;
            }
        }
    }
}

void func_02065b6c(s32 mgr, u32 layerMask, s32 type) {
    u32 layer = 0;
    s32 state = 0;
    for (; layer < 8; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (type == func_0206672c(layer)) {
                func_02066744(layer, state);
                func_02066540(layer);
            }
        }
    }
}

s32 CanStartLineScroll(Unk020f458c *mgr, s32 layer, u32 priority) {
    if (func_0206675c(layer) == LINE_SCROLL_STATE_IDLE) {
        return TRUE;
    }
    return mgr->mUnk_00[layer] <= priority;
}
