#pragma once

#include "types.h"
#include "Sprite/billboard_anim_restart.h"
#include "Effect/effect_sound_queue_and_flight.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Sprite/billboard_position_colors.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/anim_player.h"
#include "Sprite/anim_player_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Graphics/vblank_interrupt.h"

class TimeBonusMgr;

class CaptureEffect : public Billboard {
public:
    CaptureEffect();
};

#define CAPTURE_NUMBER_VISIBLE 1
#define CAPTURE_NUMBER_MARKED 2
#define CAPTURE_NUMBER_OK 4
// One popup of a CaptureNumberMgr: decimal digits over a character, or the OK mark.
struct CaptureNumber {
    CaptureNumber();
    ~CaptureNumber() {}

    /* 0x000 */ s32 mOwnerSerial;
    /* 0x004 */ Pokemon *mOwner;
    /* 0x008 */ u32 mFlags : 3;
    u32 mFlashTimer : 3;
    u32 mScaleTimer : 6;
    u32 mCountLimit : 8;
    u32 mShowTimer : 12;
    /* 0x00c */ u16 mValue;
    /* 0x00e */ s16 mBounceHeight;
    /* 0x010 */ s32 mBounceSpeed : 10;
    u32 pad_010b : 22;
    /* 0x014 */ s32 mOkPosY;
    /* 0x018 */ s32 mOkPosX;
    /* 0x01c */ CaptureEffect mDigits[4];
    /* 0xadc */ CaptureEffect mOkBillboard;
    /* 0xd8c */ CaptureEffect mMark;
};

// Number popups shown over characters on a CaptureLine.
struct CaptureNumberMgr {
    CaptureNumberMgr();
    ~CaptureNumberMgr();

    /* 0x00 */ ObjDescEntry *mDigitData;
    /* 0x04 */ ObjDescEntry *mCurrentDigitData;
    /* 0x08 */ ObjDescEntry *mOkData;
    /* 0x0c */ ObjDescEntry *mMarkData;
    /* 0x10 */ void *mDigitFile;
    /* 0x14 */ void *mOkFile;
    /* 0x18 */ void *mMarkFile;
    /* 0x1c */ u16 mColor;
    /* 0x1e */ u16 mMarkedColor;
    /* 0x20 */ CaptureNumber mNumbers[8];
};

void ResetCaptureNumbers(CaptureNumberMgr *mgr);
void ResetCaptureNumber(CaptureNumberMgr *mgr, CaptureNumber *number);
void SetCaptureNumberColor(CaptureNumberMgr *mgr, CaptureNumber *number, u16 color);
void StartNumberBounce(CaptureNumberMgr *mgr, CaptureNumber *number);
void AdvanceCaptureNumberColor(CaptureNumberMgr *mgr, CaptureNumber *number);
s32 AdvanceOkScale(CaptureNumberMgr *mgr, CaptureNumber *number);
s32 AdvanceNumberBounce(CaptureNumberMgr *mgr, CaptureNumber *number);
void DrawCaptureNumbers(CaptureNumberMgr *mgr);
void DrawCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, BOOL hasMark);
void AdvanceCaptureNumbers(CaptureNumberMgr *mgr);
void AdvanceCaptureCountNumber(CaptureNumberMgr *mgr, CaptureNumber *number);
void AdvanceCaptureOk(CaptureNumberMgr *mgr, CaptureNumber *number);
void SetCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, Vec3 *center, s32 scale, u8 hasMark);
void AdvanceCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, s32 lastDigit, s32 scale);
void PlaceCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, Vec3 *center, s32 lastDigit, u8 hasMark);
s32 ComputeDigitOffsetX(u32 lastIndex, s32 index);
void ShowCaptureOk(CaptureNumberMgr *mgr, Pokemon *character);
void ShowCaptureNumber(CaptureNumberMgr *mgr, Pokemon *character);
void StartCaptureNumber(CaptureNumberMgr *mgr, CaptureNumber *number, Pokemon *character, s32 frames);
void ClampNumberPosition(Vec3 *pos, u32 value, BOOL hasMark);
void GetNumberPosition(CaptureNumberMgr *mgr, Vec3 *outPos, Pokemon *character);
s32 GetNumberOffsetY(CaptureNumberMgr *mgr);
s32 LookupOkScale(u32 timer);
void LoadNumberData(const char *path, void **outFile, ObjDescEntry **outData);
void DrawNumberBillboard(Billboard *billboard);
void DrawTimeBonuses(TimeBonusMgr *views);
void AdvanceTimeBonuses(TimeBonusMgr *views);
