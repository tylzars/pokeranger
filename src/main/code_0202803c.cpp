#include "main/code_0202803c.h"
#include "main/code_02028da8.h"
#include "main/code_02022808.h"
#include "main/code_02027124.h"
#include "main/code_02006fc8.h"
#include "main/code_01ff8000.h"
#include "main/code_020b11c4.h"
#include "main/code_02006e80.h"
#include "main/code_02002274.h"
#include "main/code_02007574.h"
#include "main/code_02006f38.h"
#include "main/code_020b62ac.h"
#include "main/code_020dab14.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_0206fd84.h"
#include "fixed_vector_math.h"
#include "registers.h"
#include "main/code_020070c8.h"
#include "main/code_020b44a0.h"
#include "main/code_02047210.h"

#pragma thumb on

inline Billboard::Billboard() {
    ConstructTextureVram(&mUnk_3c);
    InitPaletteBlend(&mUnk_8c);
    InitAnimPlayer(&mUnk_2a0);
    InitBillboard(this);
}

static inline s32 IsNumberFileOpen(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void AdvanceTimeBonuses(TimeBonusMgr *views) {
    s32 i;
    for (i = 0; i < 4; i++) {
        views->mNumbers[i].AdvanceTimeBonusNumber();
    }
}

void DrawTimeBonuses(TimeBonusMgr *views) {
    s32 i;
    for (i = 0; i < 4; i++) {
        views->mNumbers[i].DrawTimeBonusNumber();
    }
}

void DrawNumberBillboard(Billboard *billboard) {
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    billboard->vfunc_0c();
}

void LoadNumberData(const char *path, void **outFile, Unk02007048B **outData) {
    CompressibleFile file;
    DataFile dataFile;
    u32 size;
    u8 *bytes;
    InitAndOpenFile(&file, path);
    *outFile = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
    ReadFileData(&file, *outFile, 0);
    DC_FlushRange(*outFile, GetFileDataSize(&file));
    size = GetFileDataSize(&file);
    bytes = (u8 *) *outFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, bytes, size);
    *outData = (Unk02007048B *) GetDataFileEntry(&dataFile, 0);
    if (IsNumberFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

s32 LookupOkScale(u32 timer) {
    switch (timer) {
        case 15:
            return 5242;
        case 14:
            return 5958;
        case 13:
            return 6530;
        case 3:
            return 6530;
        case 2:
            return 5958;
        case 1:
            return 5242;
        default:
            return 6960;
    }
}

inline CaptureEffect::CaptureEffect() {}

CaptureNumber::CaptureNumber() {}

CaptureNumberMgr::CaptureNumberMgr() : mColor(0x7dc0), mMarkedColor(0x25f) {
    ResetCaptureNumbers(this);
    LoadNumberData("num.dat", &mDigitFile, &mDigitData);
    LoadNumberData("num_ok.dat", &mOkFile, &mOkData);
    LoadNumberData("num_mark.dat", &mMarkFile, &mMarkData);
    mCurrentDigitData = mDigitData;
}

s32 GetNumberOffsetY(CaptureNumberMgr *mgr) {
    return -1024;
}

static inline Vec3 GetNumberMapOrigin(Unk02003260C *p) {
    return p->mUnk_19ec;
}

void GetNumberPosition(CaptureNumberMgr *mgr, Vec3 *outPos, UnkStruct_020346f0 *character) {
    Vec3 mapOrigin;
    Vec3 *worldPos;
    if (character) {
        mapOrigin = GetNumberMapOrigin(data_020f44bc->mUnk_6f30);
        worldPos = character->vfunc_76();
        outPos->x = worldPos->x;
        outPos->y = worldPos->y;
        outPos->z = worldPos->z;
        outPos->x = (outPos->x - mapOrigin.x) >> 9;
        outPos->y = ((outPos->z - mapOrigin.z) - outPos->y) >> 9;
        outPos->z = 10;
        outPos->x = (outPos->x - 128) << 5;
        outPos->y = (outPos->y - 96) << 5;
        outPos->y = outPos->y + GetNumberOffsetY(mgr);
        outPos->x = outPos->x - 0x100;
    } else {
        outPos->z = 0;
        outPos->y = outPos->z;
        outPos->x = outPos->y;
    }
}

void ClampNumberPosition(Vec3 *pos, u32 value, BOOL hasMark) {
    s32 glyphCount;
    s32 posX;
    s32 halfWidth;
    if (value > 999) {
        glyphCount = 4;
    } else if (value > 99) {
        glyphCount = 3;
    } else if (value > 9) {
        glyphCount = 2;
    } else {
        glyphCount = 1;
    }
    if (hasMark) {
        glyphCount++;
    }
    posX = pos->x;
    halfWidth = glyphCount << 8;
    if (posX - halfWidth < -0x1000) {
        pos->x = halfWidth - 0x1000;
    } else if (posX + halfWidth > 0x1000) {
        pos->x = 0x1000 - halfWidth;
    }
    if (pos->y < -0xa00) {
        pos->y = -0xa00;
    }
}

void StartCaptureNumber(CaptureNumberMgr *mgr, CaptureNumber *number, UnkStruct_020346f0 *character, s32 frames) {
    u32 i;
    number->mFlags |= CAPTURE_NUMBER_VISIBLE;
    for (i = 0; i < 4; i++) {
        SetBillboardDataAndRestart(&number->mDigits[i], mgr->mCurrentDigitData);
    }
    SetBillboardDataAndRestart(&number->mOkBillboard, mgr->mOkData);
    number->mOkBillboard.mUnk_80 = -0x8000;
    number->mOkBillboard.mUnk_70 = -0x1000;
    number->mOkBillboard.mUnk_74 = 0x1000;
    number->mOkBillboard.mUnk_78 = 0x1000;
    SetBillboardDataAndRestart(&number->mMark, mgr->mMarkData);
    number->mMark.mUnk_80 = -0x8000;
    number->mShowTimer = frames;
    number->mFlashTimer = 7;
    number->mScaleTimer = 0;
    number->mCountLimit = (u8) character->GetRecordCaptureCountNeeded();
    StartNumberBounce(mgr, number);
}

enum Unk020288b0A { Unk020288b0A_0 };

void ShowCaptureNumber(CaptureNumberMgr *mgr, UnkStruct_020346f0 *character) {
    u32 i;
    u32 j;
    for (i = 0; i < 8; i++) {
        if (mgr->mNumbers[i].mOwner == NULL) {
            continue;
        }
        Unk020288b0A k = (Unk020288b0A) mgr->mNumbers[i].mOwnerSerial;
        if ((s32) k == *(s32 *) character->mUnk_04) {
            StartCaptureNumber(mgr, &mgr->mNumbers[i], character, 0x3c);
            return;
        }
    }
    for (j = 0; j < 8; j++) {
        if (mgr->mNumbers[j].mOwner == NULL) {
            mgr->mNumbers[j].mOwner = character;
            mgr->mNumbers[j].mOwnerSerial = *(s32 *) character->mUnk_04;
            mgr->mNumbers[j].mFlags = 0;
            StartCaptureNumber(mgr, &mgr->mNumbers[j], character, 0x3c);
            return;
        }
    }
}

enum Unk02028814A { Unk02028814A_0 };

void ShowCaptureOk(CaptureNumberMgr *mgr, UnkStruct_020346f0 *character) {
    u32 i;
    Vec3 pos;
    for (i = 0; i < 8; i++) {
        if (mgr->mNumbers[i].mOwner == NULL) {
            continue;
        }
        Unk02028814A k = (Unk02028814A) mgr->mNumbers[i].mOwnerSerial;
        if ((s32) k == *(s32 *) character->mUnk_04) {
            mgr->mNumbers[i].mFlags = CAPTURE_NUMBER_OK;
            StartCaptureNumber(mgr, &mgr->mNumbers[i], character, 0xf0);
            mgr->mNumbers[i].mScaleTimer = 0x34;
            GetNumberPosition(mgr, &pos, character);
            ClampNumberPosition(&pos, 999, FALSE);
            mgr->mNumbers[i].mOkPosX = pos.x;
            mgr->mNumbers[i].mOkPosY = pos.y;
            SetCaptureNumberColor(mgr, &mgr->mNumbers[i], 0x25f);
            break;
        }
    }
}

s32 ComputeDigitOffsetX(u32 lastIndex, s32 index) {
    u32 count = lastIndex + 1;
    s32 halfSteps = (index - (count >> 1)) << 1;
    if ((count & 1) == 0) {
        halfSteps++;
    }
    return halfSteps << 8;
}

void PlaceCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, Vec3 *center, s32 lastDigit, u8 hasMark) {
    Vec3 pos = *center;
    u32 lastIndex = lastDigit;
    s32 digit = lastDigit;
    u32 i;
    lastIndex++;
    if (hasMark) {
        i = 1;
        pos.x = center->x + ComputeDigitOffsetX(lastIndex, 0);
        SetBillboardPosition(&number->mMark, &pos);
    } else {
        i = 0;
        lastIndex--;
    }
    for (; i <= lastIndex; i++) {
        pos.x = center->x + ComputeDigitOffsetX(lastIndex, i);
        SetBillboardPosition(&number->mDigits[digit--], &pos);
    }
}

void AdvanceCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, s32 lastDigit, s32 scale) {
    u32 i;
    for (i = 0; i <= lastDigit; i++) {
        Billboard *billboard = &number->mDigits[i];
        if (IsAnimEnding(&billboard->mUnk_2a0, number->mDigits[i].mUnk_30) == 0) {
            AdvanceBillboardAnim(billboard);
        }
        number->mDigits[i].mUnk_80 = -0x8000;
        number->mDigits[i].mUnk_70 = -scale;
        number->mDigits[i].mUnk_74 = scale;
        number->mDigits[i].mUnk_78 = 0x1000;
    }
}

void SetCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, Vec3 *center, s32 scale, u8 hasMark) {
    u32 value = number->mValue;
    u32 quotient;
    u32 remainder;
    if (value > 999) {
        StartDivide(value, 1000);
        PlaceCaptureDigits(mgr, number, center, 3, hasMark);
        GetDivideResults(&quotient, &remainder);
        SetAnim(&number->mDigits[3].mUnk_2a0, (u32) number->mDigits[3].mUnk_30, quotient);
        StartDivide(remainder, 100);
        AdvanceCaptureDigits(mgr, number, 3, scale);
        GetDivideResults(&quotient, &remainder);
        SetAnim(&number->mDigits[2].mUnk_2a0, (u32) number->mDigits[2].mUnk_30, quotient);
        StartDivide(remainder, 10);
        GetDivideResults(&quotient, &remainder);
        SetAnim(&number->mDigits[1].mUnk_2a0, (u32) number->mDigits[1].mUnk_30, quotient);
        SetAnim(&number->mDigits[0].mUnk_2a0, (u32) number->mDigits[0].mUnk_30, remainder);
    } else if (value > 99) {
        StartDivide(value, 100);
        PlaceCaptureDigits(mgr, number, center, 2, hasMark);
        GetDivideResults(&quotient, &remainder);
        SetAnim(&number->mDigits[2].mUnk_2a0, (u32) number->mDigits[2].mUnk_30, quotient);
        StartDivide(remainder, 10);
        AdvanceCaptureDigits(mgr, number, 2, scale);
        GetDivideResults(&quotient, &remainder);
        SetAnim(&number->mDigits[1].mUnk_2a0, (u32) number->mDigits[1].mUnk_30, quotient);
        SetAnim(&number->mDigits[0].mUnk_2a0, (u32) number->mDigits[0].mUnk_30, remainder);
    } else if (value > 9) {
        StartDivide(value, 10);
        PlaceCaptureDigits(mgr, number, center, 1, hasMark);
        AdvanceCaptureDigits(mgr, number, 1, scale);
        GetDivideResults(&quotient, &remainder);
        SetAnim(&number->mDigits[1].mUnk_2a0, (u32) number->mDigits[1].mUnk_30, quotient);
        SetAnim(&number->mDigits[0].mUnk_2a0, (u32) number->mDigits[0].mUnk_30, remainder);
    } else {
        PlaceCaptureDigits(mgr, number, center, 0, hasMark);
        AdvanceCaptureDigits(mgr, number, 0, scale);
        SetAnim(&number->mDigits[0].mUnk_2a0, (u32) number->mDigits[0].mUnk_30, number->mValue);
    }
}

void AdvanceCaptureOk(CaptureNumberMgr *mgr, CaptureNumber *number) {
    s32 posZ;
    s32 scale;
    s32 posX = number->mOkPosX;
    s32 posY = number->mOkPosY;
    posZ = number->mDigits[0].mUnk_4c.z;
    Vec3 pos;
    if (IsAnimEnding(&number->mOkBillboard.mUnk_2a0, number->mOkBillboard.mUnk_30) == 0) {
        AdvanceBillboardAnim(&number->mOkBillboard);
    }
    pos.x = posX;
    pos.y = posY - AdvanceNumberBounce(mgr, number);
    pos.z = posZ;
    SetBillboardPosition(&number->mOkBillboard, &pos);
    scale = AdvanceOkScale(mgr, number);
    number->mOkBillboard.mUnk_70 = -scale;
    number->mOkBillboard.mUnk_74 = scale;
    number->mOkBillboard.mUnk_78 = 0x1000;
    if (number->mShowTimer != 0) {
        number->mShowTimer = number->mShowTimer - 1;
    } else {
        ResetCaptureNumber(mgr, number);
    }
}

u8 UnkStruct_020346f0::func_020284c8() {
    return mUnk_635;
}

void AdvanceCaptureCountNumber(CaptureNumberMgr *mgr, CaptureNumber *number) {
    Vec3 pos;
    s32 remaining;
    s32 timer;
    UnkStruct_020346f0 *owner = number->mOwner;
    if (owner->mUnk_63d == 0 || owner->vfunc_36() != 0) {
        ResetCaptureNumber(mgr, number);
        return;
    }
    timer = number->mShowTimer;
    number->mShowTimer = timer - 1;
    if (timer != 0 && number->mShowTimer == 0) {
        number->mFlags &= ~CAPTURE_NUMBER_VISIBLE;
        return;
    }
    remaining = number->mCountLimit - number->mOwner->mUnk_63d;
    if (remaining > 0) {
        number->mValue = remaining;
        number->mFlags &= ~CAPTURE_NUMBER_MARKED;
    } else {
        if (data_020f18c8->vfunc_24(0)) {
            number->mValue = -remaining;
            if (number->mValue > 10) {
                number->mValue = 10;
            }
        } else {
            number->mValue = number->mOwner->GetExperienceReward();
        }
        number->mFlags |= CAPTURE_NUMBER_MARKED;
    }
    if (number->mValue > 9999) {
        number->mValue = 9999;
    }
    AdvanceCaptureNumberColor(mgr, number);
    GetNumberPosition(mgr, &pos, number->mOwner);
    pos.y = pos.y - AdvanceNumberBounce(mgr, number);
    if ((number->mFlags & CAPTURE_NUMBER_MARKED) == 0) {
        ClampNumberPosition(&pos, number->mValue, FALSE);
        SetCaptureDigits(mgr, number, &pos, 0x1000, FALSE);
    } else {
        ClampNumberPosition(&pos, number->mValue, TRUE);
        SetCaptureDigits(mgr, number, &pos, 0x1000, TRUE);
    }
}

void AdvanceCaptureNumbers(CaptureNumberMgr *mgr) {
    u32 i;
    for (i = 0; i < 8; i++) {
        u32 flags = mgr->mNumbers[i].mFlags;
        if ((flags & CAPTURE_NUMBER_VISIBLE) != 0) {
            if ((flags & CAPTURE_NUMBER_OK) != 0) {
                AdvanceCaptureOk(mgr, &mgr->mNumbers[i]);
            } else {
                AdvanceCaptureCountNumber(mgr, &mgr->mNumbers[i]);
            }
        }
    }
}

void DrawCaptureDigits(CaptureNumberMgr *mgr, CaptureNumber *number, BOOL hasMark) {
    if (number->mValue > 999) {
        DrawNumberBillboard(&number->mDigits[3]);
    }
    if (number->mValue > 99) {
        DrawNumberBillboard(&number->mDigits[2]);
    }
    if (number->mValue > 9) {
        DrawNumberBillboard(&number->mDigits[1]);
    }
    DrawNumberBillboard(&number->mDigits[0]);
    if (hasMark) {
        DrawNumberBillboard(&number->mMark);
    }
}

void DrawCaptureNumbers(CaptureNumberMgr *mgr) {
    u32 i;
    u32 hasMark = FALSE;
    for (i = 0; i < 8; i++) {
        u32 flags = mgr->mNumbers[i].mFlags;
        if ((flags & CAPTURE_NUMBER_VISIBLE) != 0) {
            if ((flags & CAPTURE_NUMBER_OK) != 0) {
                DrawNumberBillboard(&mgr->mNumbers[i].mOkBillboard);
            } else if ((flags & CAPTURE_NUMBER_MARKED) != 0) {
                if (data_020f44bc->mUnk_6f30->mUnk_1a2b == 0 && mgr->mNumbers[i].mValue != 0) {
                    DrawCaptureDigits(mgr, &mgr->mNumbers[i], TRUE);
                }
            } else if (mgr->mNumbers[i].mValue != 0) {
                DrawCaptureDigits(mgr, &mgr->mNumbers[i], hasMark);
            }
        }
    }
}

s32 AdvanceNumberBounce(CaptureNumberMgr *mgr, CaptureNumber *number) {
    s32 offset = 0;
    if (number->mBounceHeight != 0) {
        s32 floor = -GetNumberOffsetY(mgr);
        number->mBounceSpeed = number->mBounceSpeed - 56;
        number->mBounceHeight = number->mBounceHeight + number->mBounceSpeed;
        if (number->mBounceSpeed < 0 && number->mBounceHeight <= floor) {
            number->mBounceHeight = offset;
        } else {
            offset = number->mBounceHeight - floor;
        }
    }
    return offset;
}

s32 AdvanceOkScale(CaptureNumberMgr *mgr, CaptureNumber *number) {
    s32 scale;
    if (number->mScaleTimer != 0) {
        scale = LookupOkScale(number->mScaleTimer);
        number->mScaleTimer = number->mScaleTimer - 1;
        return scale;
    }
    return 0x1000;
}

u8 func_0202817c(Unk0202817c *a) {
    return a->mUnk_4b8->mUnk_30->mUnk_0c;
}

void AdvanceCaptureNumberColor(CaptureNumberMgr *mgr, CaptureNumber *number) {
    u16 color;
    u32 flashTimer;
    if ((number->mFlags & CAPTURE_NUMBER_MARKED) != 0) {
        if (data_020f18c8->vfunc_24(0)) {
            if (number->mOwner && number->mOwner->vfunc_33() == 11) {
                color = 0x3ff;
            } else {
                color = 0x3e0;
            }
        } else {
            color = mgr->mMarkedColor;
        }
    } else {
        color = mgr->mColor;
    }
    flashTimer = number->mFlashTimer;
    if (flashTimer != 0) {
        if (flashTimer < 5) {
            color = 0x7fff;
        }
        number->mFlashTimer = flashTimer - 1;
    }
    SetCaptureNumberColor(mgr, number, color);
}

void StartNumberBounce(CaptureNumberMgr *mgr, CaptureNumber *number) {
    number->mBounceHeight = 1;
    number->mBounceSpeed = 0x1b8;
}

void SetCaptureNumberColor(CaptureNumberMgr *mgr, CaptureNumber *number, u16 color) {
    u32 i;
    for (i = 0; i < 4; i++) {
        SetBillboardColor((Unk02006fc8 *) &number->mDigits[i], color);
    }
    SetBillboardColor((Unk02006fc8 *) &number->mMark, color);
}

void ResetCaptureNumber(CaptureNumberMgr *mgr, CaptureNumber *number) {
    number->mOwner = NULL;
    number->mOwnerSerial = 0;
    number->mFlags = 0;
    number->mValue = 0;
    number->mScaleTimer = 0;
    number->mFlashTimer = 0;
    number->mShowTimer = 0;
    number->mBounceSpeed = 0;
    number->mBounceHeight = 0;
}

void ResetCaptureNumbers(CaptureNumberMgr *mgr) {
    u32 i;
    for (i = 0; i < 8; i++) {
        ResetCaptureNumber(mgr, &mgr->mNumbers[i]);
    }
}
