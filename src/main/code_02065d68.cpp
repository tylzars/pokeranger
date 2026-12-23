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

LineScrollMgr::LineScrollMgr() {
    u32 layer;
    s32 state;
    s32 type;
    s32 priority;
    gLineScrollMgr = this;
    layer = 0;
    state = layer;
    type = layer;
    priority = layer;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++) {
        SetLineScrollLayerState(layer, state);
        SetLineScrollLayerType(layer, type);
        mLayerPriority[layer] = priority;
    }
    SetLineScrollEnabled(this, TRUE);
}

// Steps the strength of a wave line scroll: it swells, holds for its time and dies away.
void UpdateLineScrollWave(LineScrollMgr *mgr, s32 layer) {
    u32 *params = (u32 *) &gLineScrollLayers[layer].mOffset;
    switch (GetLineScrollLayerState(layer)) {
        case LINE_SCROLL_STATE_STARTING:
            if (params[4] > 16) {
                params[1] += (params[4] >> 4) + 1;
            } else {
                params[1] = params[1] + 1;
            }
            if (params[1] > params[4]) {
                SetLineScrollLayerState(layer, LINE_SCROLL_STATE_RUNNING);
                params[1] = params[4];
            }
            if (params[5] != 0) {
                u32 oldOffset = params[0];
                params[0] = oldOffset + 1;
                if (oldOffset > params[5]) {
                    SetLineScrollLayerState(layer, LINE_SCROLL_STATE_DONE);
                    params[1] = 0;
                }
            }
            break;
        case LINE_SCROLL_STATE_RUNNING:
            if (params[5] != 0) {
                if (params[0] > params[5]) {
                    SetLineScrollLayerState(layer, LINE_SCROLL_STATE_DONE);
                    params[1] = 0;
                } else if (params[0] > params[5] - 16) {
                    SetLineScrollLayerState(layer, LINE_SCROLL_STATE_ENDING);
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
                SetLineScrollLayerState(layer, LINE_SCROLL_STATE_DONE);
                params[1] = 0;
            }
            break;
        case LINE_SCROLL_STATE_DONE:
            SetLineScrollLayerState(layer, LINE_SCROLL_STATE_IDLE);
            break;
    }
}

void UpdateLineScrollSplit(LineScrollMgr *mgr, s32 layer) {
    s32 *params = &gLineScrollLayers[layer].mOffset;
    switch (GetLineScrollLayerState(layer)) {
        case LINE_SCROLL_STATE_STARTING:
            if (params[3] == 0) {
                SetLineScrollLayerState(layer, LINE_SCROLL_STATE_RUNNING);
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
                SetLineScrollLayerState(layer, LINE_SCROLL_STATE_DONE);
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
            SetLineScrollLayerState(layer, LINE_SCROLL_STATE_IDLE);
            return;
    }
}

void UpdateLineScrolls(LineScrollMgr *mgr) {
    BOOL anyRunning = FALSE;
    u32 layer = 0;
    BOOL running = TRUE;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++) {
        switch (GetLineScrollLayerType(layer)) {
            case LINE_SCROLL_TYPE_WAVE:
                UpdateLineScrollWave(mgr, layer);
                if (GetLineScrollLayerState(layer) != LINE_SCROLL_STATE_IDLE) {
                    anyRunning = running;
                }
                break;
            case LINE_SCROLL_TYPE_SPLIT:
                UpdateLineScrollSplit(mgr, layer);
                if (GetLineScrollLayerState(layer) != LINE_SCROLL_STATE_IDLE) {
                    anyRunning = running;
                }
                break;
        }
    }
    if (mgr->mHBlankEnabled != anyRunning) {
        SetLineScrollEnabled(mgr, anyRunning);
    }
}

void SetLineScrollEnabled(LineScrollMgr *mgr, BOOL enabled) {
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

BOOL IsLineScrollLayerAffine(LineScrollMgr *mgr, s32 layer) {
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

// Starts a wave on every layer in the mask whose current scroll the priority may replace.
void StartLineScrollWave(LineScrollMgr *mgr, u32 layerMask, s32 amplitude, s32 frequencyShift, s32 speed,
                         s32 offsetLimit, s32 priority) {
    u32 layer = 0;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (CanStartLineScroll(mgr, layer, priority) != FALSE) {
                BOOL affine = IsLineScrollLayerAffine(mgr, layer);
                mgr->mLayerPriority[layer] = *(s32 *) &priority;
                SetLineScrollLayerState(layer, LINE_SCROLL_STATE_STARTING);
                SetLineScrollLayerType(layer, LINE_SCROLL_TYPE_WAVE);
                SetLineScrollLayerAffine(layer, affine);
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

// Only layers whose current scroll the priority may replace are set up, and they are left idle.
void SetupLineScrollSplit(LineScrollMgr *mgr, u32 layerMask, s32 speed, s32 frameCount, s32 priority) {
    u32 layer = 0;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (CanStartLineScroll(mgr, layer, priority) != FALSE) {
                BOOL affine;
                ResetLineScrollBgOffset(layer);
                affine = IsLineScrollLayerAffine(mgr, layer);
                mgr->mLayerPriority[layer] = *(s32 *) &priority;
                SetLineScrollLayerState(layer, LINE_SCROLL_STATE_IDLE);
                SetLineScrollLayerType(layer, LINE_SCROLL_TYPE_SPLIT);
                SetLineScrollLayerAffine(layer, affine);
                gLineScrollLayers[layer].mOffset = 0;
                gLineScrollLayers[layer].mAmplitude = 0;
                gLineScrollLayers[layer].mSpeed = speed;
                gLineScrollLayers[layer].mShiftOrRemaining = frameCount;
                gLineScrollLayers[layer].mAmplitudeMaxOrFrameCount = frameCount;
            }
        }
    }
}
