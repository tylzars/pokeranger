#include "Graphics/line_scroll_mgr.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sprite/anim_player.h"
#include "Sprite/billboard.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"
#include "File/data_file_cache.h"
#include "Memory/new_and_delete.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/billboard_draw.h"
#include "Sprite/telop.h"
#include "Effect/polygon_effect.h"
#include "registers.h"
#include "Message/text_printer.h"
#include "Script/script_commands.h"
#include "identity_and_scale_matrices.h"
#include "Map/map_bg.h"
#include "Graphics/shadow_quad_draw.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "vertical_and_horizontal_blank_interrupts.h"
#include "Mode/mode_mgr.h"
#include "Graphics/shape_hit_tests.h"

#pragma thumb off

void GetMainBg0Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG0OFS & 0x1ff;
    *outY = (reg_G2_BG0OFS & 0x1ff0000) >> 16;
}

void GetMainBg1Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG1OFS & 0x1ff;
    *outY = (reg_G2_BG1OFS & 0x1ff0000) >> 16;
}

void GetMainBg2Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG2OFS & 0x1ff;
    *outY = (reg_G2_BG2OFS & 0x1ff0000) >> 16;
}

void GetMainBg3Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2_BG3OFS & 0x1ff;
    *outY = (reg_G2_BG3OFS & 0x1ff0000) >> 16;
}

void GetSubBg0Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG0OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG0OFS & 0x1ff0000) >> 16;
}

void GetSubBg1Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG1OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG1OFS & 0x1ff0000) >> 16;
}

void GetSubBg2Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG2OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG2OFS & 0x1ff0000) >> 16;
}

void GetSubBg3Offset(u32 *outX, u32 *outY) {
    *outX = reg_G2S_DB_BG3OFS & 0x1ff;
    *outY = (reg_G2S_DB_BG3OFS & 0x1ff0000) >> 16;
}

s32 GetMainBgMode() {
    return reg_GX_DISPCNT & 7;
}

#pragma thumb on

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

void SetLineScrollLayerType(s32 layer, s32 type) {
    gLineScrollLayers[layer].mKind = type;
}

BOOL GetLineScrollLayerAffine(s32 layer) {
    return gLineScrollLayers[layer].mAffine;
}

void SetLineScrollLayerAffine(s32 layer, s32 affine) {
    gLineScrollLayers[layer].mAffine = affine;
}

void SetSubBg3Offset(s32 x, s32 y) {
    reg_G2S_DB_BG3OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetSubBg2Offset(s32 x, s32 y) {
    reg_G2S_DB_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetSubBg1Offset(s32 x, s32 y) {
    reg_G2S_DB_BG1OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetSubBg0Offset(s32 x, s32 y) {
    reg_G2S_DB_BG0OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg3Offset(s32 x, s32 y) {
    reg_G2_BG3OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg2Offset(s32 x, s32 y) {
    reg_G2_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg1Offset(s32 x, s32 y) {
    reg_G2_BG1OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg0Offset(s32 x, s32 y) {
    reg_G2_BG0OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void ResetLineScrollBgOffset(s32 layer) {
    void (*setters[LINE_SCROLL_LAYER_COUNT])(s32, s32) = {SetMainBg0Offset, SetMainBg1Offset, SetMainBg2Offset,
                                                          SetMainBg3Offset, SetSubBg0Offset,  SetSubBg1Offset,
                                                          SetSubBg2Offset,  SetSubBg3Offset};
    setters[layer](0, 4);
}

// Writes only layers 2, 3, 6 and 7: the reference x from matrix and scroll, moved by shift.
void WriteShiftedBgAffineX(s32 layer, s32 shift) {
    vu32 *reg = &reg_G2_BG3X;
    Matrix2x2 matrix;
    s32 refX;
    switch (layer) {
        case 0:
        case 1:
            return;
        case 2:
            reg = &reg_G2_BG2X;
            break;
        case 3:
            reg = &reg_G2_BG3X;
            break;
        case 4:
        case 5:
            return;
        case 6:
            reg = &reg_G2S_DB_BG2X;
            break;
        case 7:
            reg = &reg_G2S_DB_BG3X;
            break;
    }
    matrix = gBgAffineMgr->mCurrentMatrices.mMatrices[layer];
    refX = matrix.mUnk_00[0] * -128 + matrix.mUnk_00[1] * -96 + (gBgAffineMgr->mCurrentScrollX.mValues[layer] << 12);
    *reg = (refX >> 4) + (shift << 7);
}

void ApplyLineScrollWave(s32 line, s32 layer) {
    s32 *params = &gLineScrollLayers[layer].mOffset;
    if (params[1] <= 0) {
        return;
    }
    if (line == 0) {
        params[0] = params[0] + params[2];
    }
    s32 phase = (line + params[0]) << params[3];
    while (phase > 192) {
        phase -= 192;
    }
    s32 radians = (phase * RADIANS_HALF_TURN) / 192;
    s32 amplitude = params[1] << 12;
    s32 sine;
    sine = LookupSin(radians);
    s32 shift = MUL_FIXED12_ROUNDED(amplitude, sine);
    if (GetLineScrollLayerAffine(layer) == FALSE) {
        WriteShiftedBgOffset(layer, shift >> 12, 0);
    } else {
        WriteShiftedBgAffineX(layer, shift >> 12);
    }
}

#pragma thumb on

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
                         s32 offsetLimit, u32 priority) {
    u32 layer = 0;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (CanStartLineScroll(mgr, layer, priority) != FALSE) {
                BOOL affine = IsLineScrollLayerAffine(mgr, layer);
                mgr->mLayerPriority[layer] = priority;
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
void SetupLineScrollSplit(LineScrollMgr *mgr, u32 layerMask, s32 speed, s32 frameCount, u32 priority) {
    u32 layer = 0;
    for (; layer < LINE_SCROLL_LAYER_COUNT; layer++, layerMask >>= 1) {
        if ((layerMask & 1) != 0) {
            if (CanStartLineScroll(mgr, layer, priority) != FALSE) {
                BOOL affine;
                ResetLineScrollBgOffset(layer);
                affine = IsLineScrollLayerAffine(mgr, layer);
                mgr->mLayerPriority[layer] = priority;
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

#pragma thumb on
