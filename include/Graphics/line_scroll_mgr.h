#pragma once

#include "types.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"

#define LINE_SCROLL_STATE_IDLE 0
#define LINE_SCROLL_STATE_STARTING 1
#define LINE_SCROLL_STATE_RUNNING 2
#define LINE_SCROLL_STATE_DONE 3
#define LINE_SCROLL_STATE_ENDING 4
struct LineScrollMgr;

BOOL CanStartLineScroll(LineScrollMgr *mgr, s32 layer, u32 priority);
void StopLineScrollsOfKind(LineScrollMgr *mgr, u32 layerMask, s32 type);
void StopLineScrollWaves(LineScrollMgr *mgr, u32 layerMask);
void ResetLineScrollBgOffset(s32 layer);

void CloseLineScrollSplit(LineScrollMgr *mgr, u32 layerMask);
void OpenLineScrollSplit(LineScrollMgr *mgr, u32 layerMask);

void SetupLineScrollSplit(LineScrollMgr *mgr, u32 layerMask, s32 speed, s32 frameCount, u32 priority);
void StartLineScrollWave(LineScrollMgr *mgr, u32 layerMask, s32 amplitude, s32 frequencyShift, s32 speed,
                         s32 offsetLimit, u32 priority);
BOOL IsLineScrollLayerAffine(LineScrollMgr *mgr, s32 layer);
void SetLineScrollEnabled(LineScrollMgr *mgr, BOOL enabled);
void UpdateLineScrolls(LineScrollMgr *mgr);
void UpdateLineScrollSplit(LineScrollMgr *mgr, s32 layer);
void UpdateLineScrollWave(LineScrollMgr *mgr, s32 layer);

void ApplyLineScrollWave(s32 line, s32 layer);
void WriteShiftedBgAffineX(s32 layer, s32 shift);
void SetMainBg1Offset(s32 x, s32 y);
void SetMainBg2Offset(s32 x, s32 y);
void SetMainBg0Offset(s32 x, s32 y);
void SetMainBg3Offset(s32 x, s32 y);
void SetSubBg0Offset(s32 x, s32 y);
void SetSubBg1Offset(s32 x, s32 y);
void SetSubBg2Offset(s32 x, s32 y);
void SetSubBg3Offset(s32 x, s32 y);
void SetLineScrollLayerAffine(s32 layer, s32 affine);
BOOL GetLineScrollLayerAffine(s32 layer);
void SetLineScrollLayerType(s32 layer, s32 type);

#define LINE_SCROLL_LAYER_COUNT 8
#define LINE_SCROLL_TYPE_NONE 0
#define LINE_SCROLL_TYPE_WAVE 1
#define LINE_SCROLL_TYPE_SPLIT 2
typedef struct LineScrollLayer {
    /* 00 */ s32 mKind;
    /* 04 */ s32 mState;
    /* 08 */ BOOL mAffine;
    /* 0c */ s32 mOffset;
    /* 10 */ s32 mAmplitude;
    /* 14 */ s32 mSpeed;
    /* 18 */ s32 mShiftOrRemaining;
    /* 1c */ s32 mAmplitudeMaxOrFrameCount;
    /* 20 */ s32 mOffsetLimit;
} LineScrollLayer;

extern LineScrollLayer gLineScrollLayers[];

s32 GetLineScrollLayerType(s32 layer);
void SetLineScrollLayerState(s32 layer, s32 state);
s32 GetLineScrollLayerState(s32 layer);

s32 GetMainBgMode();
void GetSubBg3Offset(u32 *outX, u32 *outY);
void GetSubBg2Offset(u32 *outX, u32 *outY);
void GetSubBg1Offset(u32 *outX, u32 *outY);
void GetSubBg0Offset(u32 *outX, u32 *outY);
void GetMainBg3Offset(u32 *outX, u32 *outY);
void GetMainBg2Offset(u32 *outX, u32 *outY);
void GetMainBg1Offset(u32 *outX, u32 *outY);
void GetMainBg0Offset(u32 *outX, u32 *outY);
