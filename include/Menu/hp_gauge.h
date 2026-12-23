#pragma once

#include "types.h"
#include "Sprite/obj.h"
#include "Sprite/obj_attr_bits_and_parked.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Sprite/obj_anim_set_get.h"

struct InfoHpGauge;

struct InfoHpGaugeObj : public Obj {
    InfoHpGaugeObj(u16 flags) : Obj(flags) {}
    InfoHpGaugeObj(InfoHpGaugeObj &source) : Obj(source) {}
    virtual ~InfoHpGaugeObj();
};

struct InfoHpGaugePointObj : public InfoHpGaugeObj {
    InfoHpGaugePointObj(u16 flags);
    InfoHpGaugePointObj(InfoHpGaugePointObj &source);
    virtual ~InfoHpGaugePointObj() {}
    virtual void UpdateObj();
    /* 4c */ s32 mScale;
    /* 50 */ u8 mRestAnimId;
    /* 51 */ u8 mState;
    /* 52 */ u8 mTimer;
};

void FillHpPoint(InfoHpGaugePointObj *point, s32 restAnimId, BOOL gradual);
void EmptyHpPoint(InfoHpGaugePointObj *point, BOOL dropping, BOOL gradual);

#define HP_GAUGE_HP_MAX 90
// HP shown by one row of points.
#define HP_GAUGE_POINT_COUNT 15
#define PARTNER_GAUGE_SEGMENT_COUNT 5
#define HP_GAUGE_SLIDE_NONE 0
#define HP_GAUGE_SLIDE_OUT 1
#define HP_GAUGE_SLIDE_PART_OUT 2
#define HP_GAUGE_SLIDE_BACK 3
#define HP_GAUGE_SLIDE_HOLD 4
#define HP_LEVEL_LOWEST 0
#define HP_LEVEL_LOW 1
#define HP_LEVEL_FIRST_BAR 2
#define HP_POINT_EMPTY 0
#define HP_POINT_FULL 1
#define HP_POINT_EMPTYING 2
#define HP_POINT_FILLING 3
// States while HP falls by several points.
#define HP_POINT_DROP_EMPTYING 4
#define HP_POINT_DROP_EMPTIED 5
void LoadHpGaugeFiles(InfoHpGauge *gauge);

void RefreshHpMaxDigits(InfoHpGauge *view);

#include "Graphics/call_queue.h"

extern CallQueue *gCallQueue;

void RefreshHpGaugePartner(InfoHpGauge *view, u16 filledCount);

u8 GetHpGaugeLevel(InfoHpGauge *view, u16 index);

void UpdateHpGaugeColors(InfoHpGauge *view, u16 hitPoints, s32 copy);
void RefreshHpGaugePoints(InfoHpGauge *view, u16 prevHitPoints, u16 hitPoints, BOOL gradual);

void SetHpGaugeParked(InfoHpGauge *view, BOOL parked);

#include "Memory/two_end_heap_init.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Sound/fgm_handle_class.h"

// The HP and partner gauge shown by the menu.
struct InfoHpGauge {
    InfoHpGauge();
    ~InfoHpGauge();
    s16 GetPartnerGaugeFraction();
    s8 GetPartnerGauge();

    /* 000 */ HSN::HeapExpBuf mHeap;

    /* 038 */ u8 *mBaseDesc;
    /* 03c */ u8 *mDiskDesc;
    /* 040 */ ObjDescEntry *mPointDesc;
    /* 044 */ ObjDescEntry *mBoostDesc;
    /* 048 */ void *mBaseFile;
    /* 04c */ void *mDiskFile;
    /* 050 */ void *mPointFile;
    /* 054 */ void *mBoostFile;
    /* 058 */ InfoHpGaugeObj *mBaseObj;
    /* 05c */ InfoHpGaugeObj *mDiskObj;
    /* 060 */ Obj *mHpDigitObjs[2];
    /* 068 */ Obj *mHpMaxDigitObjs[2];
    /* 070 */ InfoHpGaugeObj *mEffectObj;
    /* 074 */ InfoHpGaugePointObj *mPointObjs[HP_GAUGE_POINT_COUNT];
    /* 0b0 */ InfoHpGaugeObj *mPointBaseObjs[HP_GAUGE_POINT_COUNT];
    /* 0ec */ InfoHpGaugeObj *mPartnerGaugeObjs[PARTNER_GAUGE_SEGMENT_COUNT];
    /* 100 */ s16 mHp;
    /* 102 */ s16 mShownHp;
    /* 104 */ s16 mHpMax;
    /* 106 */ s16 mPrevHpMax;
    /* 108 */ u8 mPartnerGaugeFlashMask;
    /* 109 */ u8 mPartnerGaugeHopMask;
    /* 10a */ s8 mPartnerGauge;
    /* 10b */ s8 mPrevPartnerGauge;
    /* 10c */ s8 mPartnerGaugeMax;
    /* 10d */ s8 mPrevPartnerGaugeMax;
    /* 10e */ s16 mPrevPartnerGaugeFraction;
    /* 110 */ s16 mPartnerGaugeFraction;
    /* 112 */ u8 mPartnerGaugeTimers[PARTNER_GAUGE_SEGMENT_COUNT];
    /* 117 */ u8 pad_117[1];
    /* 118 */ s16 mUnk_118;
    /* 11a */ u16 mUnk_11a;
    /* 11c */ s16 mSlideX;
    /* 11e */ s16 mSlideY;
    /* 120 */ s32 mShakeOffsetX;
    /* 124 */ s32 mShakeOffsetY;
    /* 128 */ s32 mUnk_128;
    /* 12c */ s32 mPartnerGaugeHopOffset;
    /* 130 */ u16 mSlideState;
    /* 132 */ u8 pad_132[2];
    /* 134 */ HSN::FgmHandle mFgmHandle;
    /* 144 */ s32 mLevelFgmId;
    /* 148 */ u8 mLevelFgmTimer;
    /* 149 */ u8 mLevel;
    /* 14a */ u8 mHpStepTimer;
    /* 14b */ u8 mColorFrames;
    /* 14c */ u8 mEffectVisible;
    /* 14d */ u8 mShakeOffsetSet;
    /* 14e */ u8 mDiskTouchEnabled;
    /* 14f */ u8 mDropping;
};

void UpdateHpGaugePositions(InfoHpGauge *gauge);

void SetHpGaugeEffectVisible(InfoHpGauge *gauge, BOOL visible);

BOOL IsHpGaugeParked(InfoHpGauge *gauge);

void AddHpGaugePartnerFraction(InfoHpGauge *gauge, s32 amount);
void StartHpGaugePartnerHop(InfoHpGauge *gauge, s32 segment);
void SetHpGaugePartnerMax(InfoHpGauge *gauge, u32 max);
void SetHpGaugePartnerFraction(InfoHpGauge *gauge, u32 fraction);
void SetHpGaugePartnerValue(InfoHpGauge *gauge, u32 value);
void DecrementHpGaugeHp(InfoHpGauge *gauge);
void SetHpGaugeHpMax(InfoHpGauge *gauge, s32 hpMax);

void SetHpGaugeHp(InfoHpGauge *gauge, s32 hitPoints);

void SetHpGaugeHpNow(InfoHpGauge *gauge, s32 hitPoints, s32 hpMax);
void UpdateHpGauge(InfoHpGauge *gauge);
BOOL IsPointOnHpGaugeDisk(InfoHpGauge *gauge, s32 pointX, s32 pointY);
void GetHpGaugeDiskPosition(InfoHpGauge *gauge, s32 *outX, s32 *outY);
void ReleaseHpGaugeObjs(InfoHpGauge *gauge);

void SetupHpGaugeObjs(InfoHpGauge *gauge);

void ClearHpGaugeShakeOffset(InfoHpGauge *gauge);
void SetHpGaugeShakeOffset(InfoHpGauge *gauge, Vec3 *shake);

void PlaceHpGaugeOffScreen(InfoHpGauge *gauge);
