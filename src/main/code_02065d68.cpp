#include "main/code_02065d68.h"
#include "interrupt_control_9.h"
#include "code_020c5b4c.h"
#include "code_020c2078.h"
#include "main/code_0201dba4.h"
#include "main/code_0206672c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_02065b34.h"
#include "main/code_0206634c.h"

LineScrollMgr *gLineScrollMgr;

// Per background layer scrolling that changes from line to line in the H-blank interrupt.
#pragma thumb off

LineScrollMgr *InitLineScroll(LineScrollMgr *mgr) {
    u32 layer;
    s32 state;
    s32 type;
    s32 priority;
    gLineScrollMgr = mgr;
    layer = 0;
    state = layer;
    type = layer;
    priority = layer;
    for (; layer < 8; layer++) {
        func_02066744(layer, state);
        func_02066714(layer, type);
        mgr->mLayerPriority[layer] = priority;
    }
    SetLineScrollEnabled(mgr, 1);
    return mgr;
}

void UpdateLineScrollWave(LineScrollMgr *mgr, s32 layer) {
    u32 *params = (u32 *) &gLineScrollLayers[layer].mOffset;
    switch (func_0206675c(layer)) {
        case LINE_SCROLL_STATE_STARTING:
            if (params[4] > 16) {
                params[1] += (params[4] >> 4) + 1;
            } else {
                params[1] = params[1] + 1;
            }
            if (params[1] > params[4]) {
                func_02066744(layer, LINE_SCROLL_STATE_RUNNING);
                params[1] = params[4];
            }
            if (params[5] != 0) {
                u32 oldOffset = params[0];
                params[0] = oldOffset + 1;
                if (oldOffset > params[5]) {
                    func_02066744(layer, LINE_SCROLL_STATE_DONE);
                    params[1] = 0;
                }
            }
            break;
        case LINE_SCROLL_STATE_RUNNING:
            if (params[5] != 0) {
                if (params[0] > params[5]) {
                    func_02066744(layer, LINE_SCROLL_STATE_DONE);
                    params[1] = 0;
                } else if (params[0] > params[5] - 16) {
                    func_02066744(layer, LINE_SCROLL_STATE_ENDING);
                }
                params[0] = params[0] + 1;
            }
            break;
        case LINE_SCROLL_STATE_ENDING:
            if (params[4] > 16) {
                params[1] -= (params[4] >> 4) + 1;
            } else {
                params[1] = params[1] - 1;
            }
            if ((s32) params[1] <= 0) {
                func_02066744(layer, LINE_SCROLL_STATE_DONE);
                params[1] = 0;
            }
            break;
        case LINE_SCROLL_STATE_DONE:
            func_02066744(layer, LINE_SCROLL_STATE_IDLE);
            break;
    }
}

void UpdateLineScrollSplit(LineScrollMgr *mgr, s32 layer) {
    s32 *params = &gLineScrollLayers[layer].mOffset;
    switch (func_0206675c(layer)) {
        case LINE_SCROLL_STATE_STARTING:
            if (params[3] == 0) {
                func_02066744(layer, LINE_SCROLL_STATE_RUNNING);
                params[3] = params[4];
                return;
            }
            params[0] = params[0] + params[2];
            mgr->mSplitOffset = params[0] + 1;
            params[3] = params[3] - 1;
            params[1] = 1;
            return;
        case LINE_SCROLL_STATE_RUNNING:
            params[1] = 1;
            mgr->mSplitOffset = params[0];
            return;
        case LINE_SCROLL_STATE_ENDING:
            if (params[3] == 0) {
                func_02066744(layer, LINE_SCROLL_STATE_DONE);
                params[3] = params[4];
                return;
            }
            params[0] = params[0] - params[2];
            mgr->mSplitOffset = params[0] - 1;
            params[3] = params[3] - 1;
            params[1] = 1;
            return;
        case LINE_SCROLL_STATE_DONE:
            mgr->mSplitOffset = params[0];
            func_02066744(layer, LINE_SCROLL_STATE_IDLE);
            return;
    }
}

void UpdateLineScrolls(LineScrollMgr *mgr) {
    s32 anyRunning = 0;
    u32 layer = 0;
    s32 running = 1;
    for (; layer < 8; layer++) {
        switch (func_0206672c(layer)) {
            case 1:
                UpdateLineScrollWave(mgr, layer);
                if (func_0206675c(layer) != LINE_SCROLL_STATE_IDLE) {
                    anyRunning = running;
                }
                break;
            case 2:
                UpdateLineScrollSplit(mgr, layer);
                if (func_0206675c(layer) != LINE_SCROLL_STATE_IDLE) {
                    anyRunning = running;
                }
                break;
        }
    }
    if (mgr->mHBlankEnabled != anyRunning) {
        SetLineScrollEnabled(mgr, anyRunning);
    }
}

void SetLineScrollEnabled(LineScrollMgr *mgr, s32 enabled) {
    if (enabled != 0) {
        OS_EnableIrqMask(2);
        OS_SetIrqFunction(2, ApplyLineScrollsAtHBlank);
        GX_HBlankIntr(1);
    } else {
        GX_HBlankIntr(0);
        OS_DisableIrqMask(2);
    }
    mgr->mHBlankEnabled = enabled;
}

s32 IsLineScrollLayerAffine(LineScrollMgr *mgr, s32 layer) {
    if (layer == 2) {
        s32 bgMode = GetMainBgMode();
        if (bgMode != 0 && bgMode != 1 && bgMode != 3) {
            return TRUE;
        }
    }
    if (layer == 3) {
        if (GetMainBgMode() != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void StartLineScrollWave(LineScrollMgr *mgr, u32 layerMask, s32 amplitude, s32 frequencyShift, s32 speed,
                         s32 offsetLimit, s32 priority) {
    u32 layer = 0;
    for (; layer < 8; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (CanStartLineScroll(mgr, layer, *(s32 *) &priority) != 0) {
                s32 affine = IsLineScrollLayerAffine(mgr, layer);
                mgr->mLayerPriority[layer] = *(s32 *) &priority;
                func_02066744(layer, LINE_SCROLL_STATE_STARTING);
                func_02066714(layer, 1);
                func_020666e4(layer, affine);
                gLineScrollLayers[layer].mOffset = 0;
                gLineScrollLayers[layer].mAmplitude = 0;
                gLineScrollLayers[layer].mSpeed = (s32) speed;
                gLineScrollLayers[layer].mShiftOrRemaining = frequencyShift;
                gLineScrollLayers[layer].mAmplitudeMaxOrFrameCount = amplitude;
                gLineScrollLayers[layer].mOffsetLimit = offsetLimit;
            }
        }
    }
}

void SetupLineScrollSplit(LineScrollMgr *mgr, u32 layerMask, s32 speed, s32 frameCount, s32 priority) {
    u32 layer = 0;
    for (; layer < 8; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (CanStartLineScroll(mgr, layer, priority) != 0) {
                s32 affine;
                func_02066540(layer);
                affine = IsLineScrollLayerAffine(mgr, layer);
                mgr->mLayerPriority[layer] = *(s32 *) &priority;
                func_02066744(layer, LINE_SCROLL_STATE_IDLE);
                func_02066714(layer, 2);
                func_020666e4(layer, affine);
                gLineScrollLayers[layer].mOffset = 0;
                gLineScrollLayers[layer].mAmplitude = 0;
                gLineScrollLayers[layer].mSpeed = speed;
                gLineScrollLayers[layer].mShiftOrRemaining = frameCount;
                gLineScrollLayers[layer].mAmplitudeMaxOrFrameCount = frameCount;
            }
        }
    }
}
