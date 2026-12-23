#pragma once

#include "types.h"

class Anchor;
class LineFlash;
#include "main/code_02007048.h"
#include "main/code_0206fa70.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02027124.h"
#include "main/code_0204307c.h"
#include "main/code_020b1064.h"

class TimeBonusMgr;

class CaptureEffect : public Billboard {
public:
    CaptureEffect();
    virtual ~CaptureEffect();
};

#define CAPTURE_NUMBER_VISIBLE 1
#define CAPTURE_NUMBER_MARKED 2
#define CAPTURE_NUMBER_OK 4
// One popup of a CaptureNumberMgr: decimal digits over a character, or the OK mark.
struct CaptureNumber {
    CaptureNumber();
    ~CaptureNumber();

    /* 0x000 */ s32 mOwnerSerial;
    /* 0x004 */ UnkStruct_020346f0 *mOwner;
    /* 0x008 */ u32 mFlags : 3;
    u32 mFlashTimer : 3;
    u32 mScaleTimer : 6;
    u32 mCountLimit : 8;
    u32 mShowTimer : 12;
    /* 0x00c */ u16 mValue;
    /* 0x00e */ s16 mBounceHeight;
    /* 0x010 */ s32 mBounceSpeed : 10;
    u32 mUnk_010b : 22;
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

    /* 0x00 */ Unk02007048B *mDigitData;
    /* 0x04 */ Unk02007048B *mCurrentDigitData;
    /* 0x08 */ Unk02007048B *mOkData;
    /* 0x0c */ Unk02007048B *mMarkData;
    /* 0x10 */ void *mDigitFile;
    /* 0x14 */ void *mOkFile;
    /* 0x18 */ void *mMarkFile;
    /* 0x1c */ u16 mColor;
    /* 0x1e */ u16 mMarkedColor;
    /* 0x20 */ CaptureNumber mNumbers[8];
};

struct Unk0202817cC {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ u8 mUnk_0c;
};

struct Unk0202817cB {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ Unk0202817cC *mUnk_30;
};

struct Unk0202817c {
    /* 0x000 */ u8 pad_000[0x4b8];
    /* 0x4b8 */ Unk0202817cB *mUnk_4b8;
};

void ResetCaptureNumbers(CaptureNumberMgr *mgr);
void ResetCaptureNumber(CaptureNumberMgr *mgr, CaptureNumber *number);
void SetCaptureNumberColor(CaptureNumberMgr *mgr, CaptureNumber *number, u16 color);
void StartNumberBounce(CaptureNumberMgr *mgr, CaptureNumber *number);
void AdvanceCaptureNumberColor(CaptureNumberMgr *mgr, CaptureNumber *number);
u8 func_0202817c(Unk0202817c *a);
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
void ShowCaptureOk(CaptureNumberMgr *mgr, UnkStruct_020346f0 *character);
void ShowCaptureNumber(CaptureNumberMgr *mgr, UnkStruct_020346f0 *character);
void StartCaptureNumber(CaptureNumberMgr *mgr, CaptureNumber *number, UnkStruct_020346f0 *character, s32 frames);
void ClampNumberPosition(Vec3 *pos, u32 value, BOOL hasMark);
void GetNumberPosition(CaptureNumberMgr *mgr, Vec3 *outPos, UnkStruct_020346f0 *character);
s32 GetNumberOffsetY(CaptureNumberMgr *mgr);
s32 LookupOkScale(u32 timer);
void LoadNumberData(const char *path, void **outFile, Unk02007048B **outData);
void DrawNumberBillboard(Billboard *billboard);
void DrawTimeBonuses(TimeBonusMgr *views);
void AdvanceTimeBonuses(TimeBonusMgr *views);
