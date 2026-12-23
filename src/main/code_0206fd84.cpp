#include "main/code_020dc684.h"
#include "main/code_0206fd84.h"
#include "main/code_02029ee4.h"
#include "main/code_0201f8d4.h"
#include "fixed_vector_math.h"
#include "main/code_02097f4c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020d93b4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill_2.h"
#include "main/code_02029f5c.h"
#include "main/code_0201c424.h"
#include "main/code_02092d04.h"
#include "main/code_02029d60.h"
#include "main/code_02029ab4.h"
#include "main/code_02029640.h"
#include "main/code_0202a088.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_020b44a0.h"
#include "main/code_02029e68.h"
#include "main/code_02006e80.h"
#include "main/code_02095d48.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "main/code_020b6508.h"
#include "main/code_0201dba4.h"
#include "main/code_02003260.h"
#include "main/code_0202a140.h"
#include "file_archive_access_7.h"
#include "main/code_0200140c.h"
#include "main/code_020b46d8.h"
#include "main/code_020296f4.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_020020d4.h"
#include "main/code_020b7ac8.h"
#include "main/code_020346f0.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_020b2690.h"
#include "main/code_020621d8.h"
#include "main/code_02000b88.h"
#include "main/code_02065c30.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "registers.h"
#include "main/code_0206facc.h"
#include "main/code_02047210.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_0202a074.h"
#include "main/code_02029e84.h"
#include "main/code_0202c408.h"
#include "main/code_0201c21c.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202b61c.h"
#include "sound_archive_load.h"
#include "main/code_0202b680.h"
#include "main/code_02097b48.h"
#include "main/code_0209abc0.h"
#include "main/code_0201a5c8.h"
#include "main/code_02048acc.h"
#include "main/code_0201cf50.h"
#include "main/code_0201a654.h"
#include "main/code_02003e88.h"
#include "code_020c4954.h"
#include "main/code_02029eb4.h"
#include "types.h"
#include "code_020c4468.h"
#include "main/code_020a8bb4.h"
#include "main/code_0200f410.h"
#include "main/code_0201d5c4.h"
#include "code_020c1f28.h"
#include "main/code_0201f150.h"
#include "main/code_02021cc0.h"
#include "main/code_020295fc.h"
#include "main/code_02090c28.h"
#include "main/code_0201d5a8.h"
#include "main/code_02065b34.h"
#include "main/code_02065d68.h"
#include "main/code_0201a3d8.h"
#include "main/code_02096af4.h"
#include "main/code_0206b4ac.h"
#include "main/code_0201a104.h"
#include "main/code_0201a2ec.h"
#include "main/code_02000dd8.h"
#include "main/code_0202ad04.h"
#include "main/code_0202c370.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206ec18.h"
#include "main/code_0206a390.h"
#include "main/code_020b2bd4.h"
#include "fixed_vector_math.h"
#include "main/code_0206672c.h"

// One step of a straight move that reaches the target in framesRemaining steps.
s16 ComputeNextTowardTarget(s32 current, s32 target, s32 framesRemaining) {
    if (framesRemaining != 0) {
        current += FX_DivS32(target - current, framesRemaining);
    }
    return current;
}

// Copies text into dest from pos, stopping before APPEND_TEXT_LIMIT; returns the end position.
s32 AppendTextAt(s32 pos, u16 *dest, u16 *text, BOOL addsTerminator) {
    s32 i;
    for (i = 0; pos < APPEND_TEXT_LIMIT; pos++, i++) {
        u16 code = text[i];
        if (code != 0) {
            dest[pos] = code;
        } else {
            if (addsTerminator == TRUE) {
                dest[pos] = code;
            }
            return pos;
        }
    }
    return APPEND_TEXT_LIMIT;
}

s32 AppendMenuMessageAt(s32 pos, u16 *dest, u32 messageId, BOOL addsTerminator) {
    return AppendTextAt(pos, dest, GetKindText(gMessageTextMgr, 22, messageId), addsTerminator);
}

// Decimal of digitCount places; leading zeros become spaces unless kept.
s32 AppendNumberAt(s32 pos, u16 *dest, s32 value, s32 digitCount, u8 keepsZeros, u8 addsTerminator) {
    u16 digits[10];
    int i;
    __clear(digits, 20);
    if (digitCount < 1) {
        digitCount = 1;
    }
    for (i = digitCount - 1; i >= 0; i--) {
        digits[i] = value % 10 + '0';
        value = value / 10;
    }
    if (keepsZeros == 0) {
        for (i = 0; i < digitCount - 1; i++) {
            if (digits[i] != '0') {
                break;
            }
            digits[i] = ' ';
        }
    }
    return AppendTextAt(pos, dest, digits, addsTerminator);
}

// As AppendNumberAt, but each leading zero that is not kept becomes two spaces.
s32 AppendTwoSpacePaddedNumberAt(s32 pos, u16 *dest, s32 value, s32 digitCount, u8 keepsZeros, u8 addsTerminator) {
    s32 i;
    u16 *digits;
    u16 *padded;
    s32 spaceCount;
    s32 restIndex;
    s32 digitIndex;
    s32 endPos;
    digits = (u16 *) AllocBlock(20);
    MI_CpuFill8(digits, 0, 20);
    if (digitCount < 1) {
        digitCount = 1;
    }
    for (i = digitCount - 1; i >= 0; i--) {
        digits[i] = value % 10 + '0';
        value = value / 10;
    }
    if (keepsZeros == 0) {
        padded = (u16 *) AllocBlock(60);
        MI_CpuFill8(padded, 0, 60);
        spaceCount = 0;
        for (digitIndex = 0; digitIndex < digitCount - 1; digitIndex++) {
            if (digits[digitIndex] != '0') {
                break;
            }
            spaceCount += 2;
        }
        for (i = 0; i < spaceCount; i++) {
            padded[i] = ' ';
        }
        for (restIndex = 0; digitIndex < digitCount; restIndex++, digitIndex++) {
            padded[spaceCount + restIndex] = digits[digitIndex];
        }
        endPos = AppendTextAt(pos, dest, padded, addsTerminator);
        FreeBlock(padded);
    } else {
        endPos = AppendTextAt(pos, dest, digits, addsTerminator);
    }
    FreeBlock(digits);
    return endPos;
}

s32 AppendUnpaddedNumberAt(s32 pos, u16 *dest, s32 value, u8 addsTerminator) {
    s32 digitCount = 0;
    s32 rest = value;
    for (; rest != 0; digitCount++) {
        rest = rest / 10;
    }
    return AppendNumberAt(pos, dest, value, digitCount, FALSE, addsTerminator);
}

TouchObj::TouchObj(u32 flags) : Obj(flags) {
    mTouchLeft = 0;
    mTouchTop = 0;
    mTouchRight = 0;
    mTouchBottom = 0;
    mPressOriginX = 0;
    mPressOriginY = 0;
    mPressOffsetX = 0;
    mPressOffsetY = 0;
    mPressTargetOffsetX = 0;
    mPressTargetOffsetY = 0;
    mPressTimer = 0;
    mReturnFrameCount = 0;
    mPaletteTimer = 0;
    mRestorePaletteOffset = 0;
    mTouchAreaKind = 0;
    mTouchEnabled = FALSE;
    mPressHold = FALSE;
}

TouchObj::TouchObj(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags) : Obj(flags) {
    mPressOriginX = 0;
    mPressOriginY = 0;
    mPressOffsetX = 0;
    mPressOffsetY = 0;
    mPressTargetOffsetX = 0;
    mPressTargetOffsetY = 0;
    mPressTimer = 0;
    mReturnFrameCount = 0;
    mPaletteTimer = 0;
    mRestorePaletteOffset = 0;
    mTouchAreaKind = 0;
    mTouchEnabled = FALSE;
    mPressHold = FALSE;
    SetTouchObjArea(this, areaKind, left, top, right, bottom);
}

TouchObj::TouchObj(TouchObj &source) : Obj(source) {
    mTouchLeft = source.mTouchLeft;
    mTouchTop = source.mTouchTop;
    mTouchRight = source.mTouchRight;
    mTouchBottom = source.mTouchBottom;
    mPressOriginX = source.mPressOriginX;
    mPressOriginY = source.mPressOriginY;
    mPressOffsetX = source.mPressOffsetX;
    mPressOffsetY = source.mPressOffsetY;
    mPressTargetOffsetX = source.mPressTargetOffsetX;
    mPressTargetOffsetY = source.mPressTargetOffsetY;
    mPressTimer = source.mPressTimer;
    mReturnFrameCount = source.mReturnFrameCount;
    mPaletteTimer = source.mPaletteTimer;
    mRestorePaletteOffset = source.mRestorePaletteOffset;
    mTouchAreaKind = source.mTouchAreaKind;
    mTouchEnabled = source.mTouchEnabled;
    mPressHold = source.mPressHold;
}

void TouchObj::UpdateObj() {
    if (mPressTimer != 0) {
        if (mPressHold == FALSE || mPressTimer > mReturnFrameCount) {
            mPressTimer--;
        }
        if (mPressTargetOffsetX != 0 || mPressTargetOffsetY != 0) {
            s32 timer = mPressTimer;
            if (timer == 0) {
                mPressOffsetX = 0;
                mPressOffsetY = 0;
            } else {
                s32 targetX = 0;
                s32 targetY = 0;
                if (timer >= mReturnFrameCount) {
                    targetX = mPressTargetOffsetX;
                    targetY = mPressTargetOffsetY;
                }
                if (mPressOffsetX < targetX) {
                    mPressOffsetX = mPressOffsetX + 1;
                } else if (mPressOffsetX > targetX) {
                    mPressOffsetX = mPressOffsetX - 1;
                }
                if (mPressOffsetY < targetY) {
                    mPressOffsetY = mPressOffsetY + 1;
                } else if (mPressOffsetY > targetY) {
                    mPressOffsetY = mPressOffsetY - 1;
                }
            }
            SetObjPosition(this, mPressOriginX + mPressOffsetX, mPressOriginY + mPressOffsetY);
        }
    }
    if (mPaletteTimer != 0) {
        mPaletteTimer = mPaletteTimer - 1;
        if (mPaletteTimer == 0) {
            mPaletteOffset = mRestorePaletteOffset;
        }
    }
}

void SetTouchObjParked(TouchObj *touchObj, BOOL parked) {
    SetObjParked(touchObj, parked);
    if (parked != 0) {
        ResetTouchObjPress(touchObj);
    }
}

void SetTouchObjArea(TouchObj *touchObj, u8 areaKind, s32 left, s32 top, s32 right, s32 bottom) {
    touchObj->mTouchAreaKind = areaKind;
    touchObj->mTouchLeft = left;
    touchObj->mTouchTop = top;
    touchObj->mTouchRight = right;
    touchObj->mTouchBottom = bottom;
}

BOOL IsPointInTouchArea(TouchObj *touchObj, s32 x, s32 y) {
    if (touchObj->mTouchEnabled == TRUE) {
        switch (touchObj->mTouchAreaKind) {
            case TOUCH_AREA_AT_OBJ: {
                s32 objX = GetObjX(touchObj);
                s32 objY = GetObjY(touchObj);
                if (x >= objX + touchObj->mTouchLeft && x <= objX + touchObj->mTouchRight &&
                    y >= objY + touchObj->mTouchTop && y <= objY + touchObj->mTouchBottom) {
                    return TRUE;
                }
                break;
            }
            case TOUCH_AREA_ON_SCREEN:
                if (x >= touchObj->mTouchLeft && x <= touchObj->mTouchRight && y >= touchObj->mTouchTop &&
                    y <= touchObj->mTouchBottom) {
                    return TRUE;
                }
                break;
        }
    }
    return FALSE;
}

// Shifts the object by the offset and back; sets the palette offset and, half the push later, the restore offset.
void StartTouchObjPress(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                        signed char returnFrameCount, signed char paletteOffset) {
    if (touchObj->mPressTimer == 0) {
        touchObj->mPressOriginX = GetObjX(touchObj);
        touchObj->mPressOriginY = GetObjY(touchObj);
        touchObj->mPressOffsetX = 0;
        touchObj->mPressOffsetY = 0;
        touchObj->mPressTargetOffsetX = targetOffsetX;
        touchObj->mPressTargetOffsetY = targetOffsetY;
    }
    touchObj->mPaletteTimer = pushFrameCount >> 1;
    touchObj->mPaletteOffset = paletteOffset;
    touchObj->mPressTimer = pushFrameCount + returnFrameCount;
    touchObj->mReturnFrameCount = returnFrameCount;
}

void StartTouchObjPressEx(TouchObj *touchObj, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                          signed char returnFrameCount, signed char paletteOffset, signed char restorePaletteOffset,
                          u8 holdsPress) {
    touchObj->mRestorePaletteOffset = restorePaletteOffset;
    SetTouchObjPressHold(touchObj, holdsPress);
    StartTouchObjPress(touchObj, targetOffsetX, targetOffsetY, pushFrameCount, returnFrameCount, paletteOffset);
}

// While held, the press stays pushed in.
void SetTouchObjPressHold(TouchObj *touchObj, u8 holdsPress) {
    touchObj->mPressHold = holdsPress;
}

void ClearTouchObjRestorePaletteOffset(TouchObj *touchObj) {
    touchObj->mRestorePaletteOffset = 0;
}

void ResetTouchObjPress(TouchObj *touchObj) {
    touchObj->mPressOriginX = 0;
    touchObj->mPressOriginY = 0;
    touchObj->mPressOffsetX = 0;
    touchObj->mPressOffsetY = 0;
    touchObj->mPressTargetOffsetX = 0;
    touchObj->mPressTargetOffsetY = 0;
    touchObj->mPressTimer = 0;
    touchObj->mReturnFrameCount = 0;
    touchObj->mPaletteTimer = 0;
    touchObj->mPressHold = FALSE;
    touchObj->mPaletteOffset = 0;
}

static MenuIconData gMenuIconDataTable[37] = {
    {"menu/icon_profile.dat", 0, 0, 0, 0, 0, 0, 0, 0},
    {"menu/icon_memo.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_profile.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_poke2.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_config.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_save.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_return.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_mission.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_jiten.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_prize.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_profile.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_profile.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_profile.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_bye.dat", -20, -20, 20, 20, 2, 1, 0, 0},
    {"menu/icon_yes.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_no.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/cursor_bigarrow.dat", -16, -24, 16, 24, 0, 0, 0, 0},
    {"menu/cursor_bigarrowr.dat", -16, -24, 16, 24, 0, 0, 0, 0},
    {"menu/icon_escape.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_pen.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_poke.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_modoru.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_escape2.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_pen2.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_modoru2.dat", -16, -16, 16, 16, 1, 0, 0, 0},
    {"menu/icon_rangermark.dat", -20, -20, 20, 20, 0, 0, 0, 0},
    {"menu/icon_rangertest.dat", -20, -20, 20, 20, 0, 0, 0, 0},
    {"menu/icon_capturecompe.dat", -20, -20, 20, 20, 0, 0, 0, 0},
    {"menu/icon_ringtown.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_folcity.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_samaland.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_wintown.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_yameru.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_retire.dat", -20, -20, 20, 20, 0, 1, 0, 0},
    {"menu/icon_tukau.dat", -40, -20, 40, 20, 2, 1, 0, 0},
    {"mainmenu/icon_rnet8.dat", -24, -20, 24, 20, 2, 1, 0, 0},
    {"mainmenu/icon_rnet8.dat", -24, -20, 24, 20, 2, 1, 0, 0},
};
static u8 gMenuIconSet4Positions[16] = {0x4e, 0x89, 0x38, 0x5c, 0x4e, 0x2f, 0x80, 0x1c,
                                        0xb2, 0x2f, 0xc8, 0x5c, 0xb2, 0x89, 0x80, 0x9c};
static u8 gMenuIconSet1Kinds[6] = {4, 1, 0x14, 8, 2, 6};
static u8 gMenuIconSet16Kinds[3] = {0x16, 0x13, 0x18};
static u8 gMenuIconSet28Positions[4] = {0x38, 0x54, 0xc8, 0x54};
static u8 gMenuIconSet26Positions[4] = {0x5a, 0x6e, 0xa4, 0x6e};
static u8 gFilePageIconAnims[10] = {0, 0, 1, 2, 3, 4, 5, 6, 9, 0x10};
static u8 gMenuIconSet16Positions[6] = {0x10, 0xae, 0xee, 0xae, 0xee, 0x10};
static u8 gMenuIconSet24Kinds[2] = {0x1a, 6};
static u8 gMenuIconSet2Positions[14] = {0x49, 0x84, 0x3a, 0x4f, 0x5f, 0x23, 0xa1,
                                        0x23, 0xc6, 0x4f, 0xb7, 0x84, 0x80, 0x9c};
static u32 gFilePage8ButtonTextIds[6] = {0xd4002f, 0xd40031, 0xd4005f, 0xd40037, 0xd40062, 0xd40065};
static u8 gMenuIconSet6Kinds[8] = {4, 1, 7, 9, 0x14, 8, 2, 6};
static u8 gMenuIconSet2Kinds[7] = {4, 1, 7, 0x14, 8, 2, 6};
static MenuFileButtonPosition gFilePage11ButtonPositions[3] = {{0xb0, 0x85}, {0xb0, 0x19}, {0xb0, 0x34}};
static u8 gMenuIconSet17Kinds[3] = {0x16, 0x17, 0x18};
static u8 gMenuIconSet1Positions[12] = {0x42, 0x7c, 0x42, 0x3c, 0x80, 0x1c, 0xbe, 0x3c, 0xbe, 0x7c, 0x80, 0x9c};
static u8 gMenuIconSet20Positions[2] = {0x10, 0xae};
static u8 gMenuIconSet32Positions[8] = {0x80, 0x1c, 0x38, 0x5c, 0xc8, 0x5c, 0x80, 0x9c};
static u8 gMenuIconSet15Kinds[2] = {0xe, 0xf};
static u8 gMenuIconSet27Kinds[2] = {0x23, 0x24};
static u8 gMenuIconSet12Positions[2] = {0xee, 0x10};
static u8 gMenuIconSet20Kinds[1] = {0x16};
static u8 gMenuIconSet31Positions[6] = {0x38, 0x3c, 0xc8, 0x3c, 0x80, 0x9c};
static WazaKindAnim gWazaKindAnims[18] = {
    {2, 0},  {3, 1},   {4, 2},   {5, 3},   {6, 4},   {7, 5},   {10, 6},  {9, 7},   {13, 8},
    {14, 9}, {28, 10}, {28, 11}, {17, 12}, {48, 13}, {18, 14}, {24, 15}, {23, 16}, {30, 17},
};
static u8 gMenuIconSet10Positions[4] = {0x80, 0x1c, 0x80, 0x9c};
static u32 gFilePage0ButtonTextIds[1] = {0xd40030};
static u8 gMenuIconSet19Positions[2] = {0xee, 0xae};
static u8 gMenuIconSet31Kinds[3] = {0x1c, 0x1d, 0x20};
static u8 gMenuIconSet8Positions[18] = {0x52, 0x8d, 0x3a, 0x67, 0x42, 0x3c, 0x67, 0x20, 0x99,
                                        0x20, 0xbe, 0x3c, 0xc6, 0x67, 0xae, 0x8d, 0x80, 0x9c};
static u8 gMenuIconSet10Kinds[2] = {0x21, 6};
static u32 gFilePage1ButtonTextIds[5] = {0xd40068, 0xd40030, 0xd40031, 0xd40036, 0xd40032};
static const u8 data_0206fd84_a[11] = {0};
static u8 gMenuIconSet13Kinds[1] = {0xd};
static u8 gMenuIconSet8Kinds[9] = {4, 1, 7, 9, 0x14, 8, 2, 5, 6};
static u8 gMenuIconSet5Kinds[7] = {4, 1, 9, 0x14, 8, 2, 6};
static const char *gColorPaletteFileNames[2] = {"menubg/menu_capcolPalt.dat", "menubg/menu_capcol_bPalt.dat"};
static const MenuYakumonoWazaKinds gEmptyWazaKinds = {{0x32, 0x32, 0x32, 0x32}};
static u8 gMenuIconSet32Kinds[4] = {0x1c, 0x1d, 0x1e, 0x20};
static u8 gMenuIconSet4Kinds[8] = {4, 1, 7, 0x14, 8, 2, 5, 6};
static u8 gMenuIconSet30Kinds[2] = {0x1c, 0x20};
static MenuCaptureColor gCaptureColors[20] = {{0, -1}, {1, 8},  {0, 2}, {1, 4},  {0, 4},  {1, 2},  {1, 6},
                                              {0, 8},  {0, -1}, {0, 0}, {0, 6},  {1, 10}, {0, 10}, {0, 12},
                                              {0, 14}, {0, -1}, {1, 0}, {0, -1}, {0, -1}, {0, 0}};
static u8 gMenuIconSet18Kinds[1] = {0x22};
static u8 gMenuIconSet12Kinds[1] = {0x18};
static ClearCheckerRow gClearCheckerRows[19] = {
    {0x12f0001, 0x12f0016, 0x3b9ac9ff, 0},       {0x12f0002, 0x12f0017, 0x1869f, 0x1100000b},
    {0x12f0003, 0x12f0017, 0x1869f, 0x1100000e}, {0x12f0004, 0x12f0017, 0x1869f, 0x11000000},
    {0x12f0006, 0x12f0018, 0x1869f, 0x11000002}, {0x12f0007, 0x12f0017, 0x1869f, 0x11000004},
    {0x12f0008, 0x12f0019, 0x98967f, 0},         {0x12f0009, 0x12f0017, 0x3b9ac9ff, 0x11000006},
    {0x12f000a, 0x12f0017, 0x1869f, 0x1100000a}, {0x12f000b, 0x12f0017, 0x1869f, 0},
    {0x12f000c, 0x12f0017, 0x1869f, 0x11000007}, {0x12f000d, 0x12f0017, 0x1869f, 0x11000013},
    {0x12f000f, 0x12f001b, 0x98967f, 0},         {0x12f0010, 0x12f001a, 0x98967f, 0x11200016},
    {0x12f0011, 0x12f0018, 0x270f, 0x11200017},  {0x12f0012, 0x12f001a, 0x98967f, 0x11200018},
    {0x12f0013, 0x12f0018, 0x270f, 0x11200019},  {0x12f0014, 0x12f001a, 0x98967f, 0x11200014},
    {0x12f0015, 0x12f0018, 0x270f, 0x11200015},
};
static u8 gTownMenuIconPairs[8] = {0x1b, 0x1c, 3, 0x1d, 0x16, 0x1e, 0x10, 0x1f};
static u8 gMenuIconSet13Positions[2] = {0x80, 0x18};
static const char *gCapture3PaletteFileNames[19] = {
    "menubg/menu_capture3_nPalt.dat",  "menubg/menu_capture3_fPalt.dat",  "menubg/menu_capture3_pPalt.dat",
    "menubg/menu_capture3_gPalt.dat",  "menubg/menu_capture3_fyPalt.dat", "menubg/menu_capture3_inPalt.dat",
    "menubg/menu_capture3_rPalt.dat",  "menubg/menu_capture3_ghPalt.dat", "menubg/menu_capture3_nPalt.dat",
    "menubg/menu_capture3_frPalt.dat", "menubg/menu_capture3_wPalt.dat",  "menubg/menu_capture3_elPalt.dat",
    "menubg/menu_capture3_grPalt.dat", "menubg/menu_capture3_iPalt.dat",  "menubg/menu_capture3_espPalt.dat",
    "menubg/menu_capture3_nPalt.dat",  "menubg/menu_capture3_evPalt.dat", "menubg/menu_capture3_nPalt.dat",
    "menubg/menu_capture3_nPalt.dat",
};
static u8 gMenuIconSet9Positions[2] = {0x80, 0x9c};
static u8 gMenuIconSet21Kinds[2] = {0xd, 6};
MenuMgr *gMenuMgr;
static MapIconPosition gMapIconPositions[21] = {
    {0x28, 0x7b}, {0x2c, 0x67}, {0x15, 0x5c}, {0x3d, 0x7f}, {0x5e, 0x5c}, {0x8c, 0x5c}, {0xac, 0x64},
    {0xc5, 0x5c}, {0xc5, 0x6c}, {0xac, 0x7d}, {0xac, 0xb1}, {0x73, 0xa0}, {0x87, 0x9c}, {0x87, 0x90},
    {0x64, 0x84}, {0x64, 0x6c}, {0x64, 0x4c}, {0x68, 0x3c}, {0x6d, 0x27}, {0x62, 0x17}, {0x78, 0x17},
};
static u16 data_020e8548[2] = {0x20, 0};
static MenuFileButtonPosition gFilePage14ButtonPositions[12] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19}, {0x60, 0x34},
                                                                {0x60, 0x4f}, {0x60, 0x6a}, {0x60, 0x85}, {0xb0, 0x19},
                                                                {0xb0, 0x34}, {0xb0, 0x4f}, {0xb0, 0x6a}, {0xb0, 0x85}};
static u8 gMenuIconSet25Kinds[2] = {0x1b, 6};
static u32 gLineTypeTextIds[19] = {0xd40056, 0xd40045, 0xd40046, 0xd40047, 0xd40048, 0xd40049, 0xd4004a,
                                   0xd4004b, 0xd4004c, 0xd4004d, 0xd4004e, 0xd4004f, 0xd40050, 0xd40051,
                                   0xd40052, 0xd40053, 0xd40054, 0xd40055, 0xd40055};
static SetUpLabel gSetUpLabels[10] = {
    {0xd40007, 9, 2, 1, 6, 0}, {0xd4000b, 9, 2, 1, 6, 0}, {0xd4000e, 9, 2, 1, 6, 0}, {0xd40008, 4, 2, 1, 4, 0},
    {0xd40009, 4, 2, 1, 4, 0}, {0xd4000a, 4, 2, 1, 4, 0}, {0xd4000c, 7, 2, 1, 4, 0}, {0xd4000d, 7, 2, 1, 4, 0},
    {0xd4000f, 7, 2, 1, 4, 0}, {0xd40010, 7, 2, 1, 4, 0},
};
static u32 gFilePage3ButtonTextIds[11] = {0xd4002f, 0xd40033, 0xd40039, 0xd4003a, 0xd4003b, 0xd4003c,
                                          0xd4003d, 0xd4003e, 0xd4003f, 0xd40040, 0xd40041};
static u32 gFilePage4ButtonTextIds[4] = {0xd4002f, 0xd40035, 0xd40042, 0xd40043};
static u32 gFilePage2ButtonTextIds[5] = {0xd4002f, 0xd40030, 0xd40033, 0xd40035, 0xd40038};
static const u8 data_0206fd84_b[40] = {0};
static u32 gFilePage7ButtonTextIds[11] = {0xd4002f, 0xd40038, 0xd40001, 0xd40001, 0xd40001, 0xd40001,
                                          0xd40001, 0xd40001, 0xd40001, 0xd40001, 0xd40001};
static u32 gListFilterTextIds[9] = {0xd40039, 0xd4003a, 0xd4003b, 0xd4003c, 0xd4003d,
                                    0xd4003e, 0xd4003f, 0xd40040, 0xd40041};
static u8 gMenuIconSet15Positions[4] = {0x38, 0x5c, 0xc8, 0x5c};
static u32 gFilePage9ButtonTextIds[4] = {0xd4002f, 0xd40062, 0xd40063, 0xd40064};
static u8 gMenuIconSet7Kinds[8] = {4, 1, 9, 0x14, 8, 2, 5, 6};
static u32 gFilePage6ButtonTextIds[9] = {0xd4002f, 0xd40043, 0xd40049, 0xd40047, 0xd4004a,
                                         0xd40048, 0xd40054, 0xd4004b, 0xd40051};
static MenuFileButtonPosition gFilePage1ButtonPositions[5] = {
    {0xb0, 0x85}, {0xb0, 0x19}, {0xb0, 0x34}, {0xb0, 0x4f}, {0xb0, 0x6a}};
static u32 gFilePage5ButtonTextIds[10] = {0xd4002f, 0xd40042, 0xd4004d, 0xd4004f, 0xd4004e,
                                          0xd40050, 0xd40045, 0xd40046, 0xd40052, 0xd40055};
static MenuFileButtonPosition gFilePage2ButtonPositions[5] = {
    {8, 0x85}, {8, 0x19}, {0x60, 0x19}, {0x60, 0x34}, {0x60, 0x4f}};
static u32 gTypeNameTextIds[17] = {0xd40044, 0xd40045, 0xd40046, 0xd40047, 0xd40048, 0xd40049,
                                   0xd4004a, 0xd4004b, 0xd4004c, 0xd4004d, 0xd4004e, 0xd4004f,
                                   0xd40050, 0xd40051, 0xd40052, 0xd40053, 0xd40054};
static u8 gMenuIconSet19Kinds[1] = {0x12};
static MenuFileButtonPosition gFilePage6ButtonPositions[9] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19},
                                                              {0x60, 0x34}, {0x60, 0x4f}, {0x60, 0x6a},
                                                              {0xb0, 0x19}, {0xb0, 0x34}, {0xb0, 0x4f}};
static u32 gFilePage10ButtonTextIds[4] = {0xd4002f, 0xd40065, 0xd40066, 0xd40067};
static MenuFileButtonPosition gFilePage8ButtonPositions[6] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19},
                                                              {0x60, 0x34}, {0x60, 0x4f}, {0x60, 0x6a}};
static MenuFileButtonPosition gFilePage5ButtonPositions[10] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19}, {0x60, 0x34},
                                                               {0x60, 0x4f}, {0x60, 0x6a}, {0xb0, 0x19}, {0xb0, 0x34},
                                                               {0xb0, 0x4f}, {0xb0, 0x6a}};
static MenuFileButtonPosition gFilePage3ButtonPositions[11] = {{8, 0x85},    {8, 0x19},    {0x60, 0x19}, {0x60, 0x34},
                                                               {0x60, 0x4f}, {0x60, 0x6a}, {0x60, 0x85}, {0xb0, 0x19},
                                                               {0xb0, 0x34}, {0xb0, 0x4f}, {0xb0, 0x6a}};
static u32 gFilePage12ButtonTextIds[4] = {0xd4002f, 0xd40030, 0xd40033, 0xd40038};
static MenuFileButtonPosition gFilePage4ButtonPositions[4] = {{8, 0x85}, {8, 0x19}, {0x60, 0x19}, {0x60, 0x34}};
static u8 gMenuIconSet3Kinds[7] = {4, 1, 0x14, 8, 2, 5, 6};
static u8 gMapStatIconIndices[29] = {0,    4,    0xf,  6, 6,    6,   0,    0xd, 0x13, 7,   1,   2, 3, 9, 0xc,
                                     0x12, 0x11, 0x11, 5, 0x10, 0xa, 0x14, 0xb, 0xb,  0xe, 0xd, 8, 0, 0};
static u32 gFilePage16ButtonTextIds[4] = {0xd4002f, 0xd4005f, 0xd40060, 0xd40061};
static MenuFileButtonPosition gFilePage0ButtonPositions[1] = {{0xb0, 0x85}};
static MenuFileButtonPosition gFilePage15ButtonPositions[3] = {{8, 0x85}, {8, 0x19}, {0x60, 0x19}};
static MenuFilePageLayout gFilePageLayouts[17] = {
    {0, 1, {0, 0, 0}, gFilePage0ButtonPositions, gFilePage0ButtonTextIds},
    {1, 5, {0, 0, 0}, gFilePage1ButtonPositions, gFilePage1ButtonTextIds},
    {2, 5, {0, 0, 0}, gFilePage2ButtonPositions, gFilePage2ButtonTextIds},
    {3, 11, {0, 0, 0}, gFilePage3ButtonPositions, gFilePage3ButtonTextIds},
    {4, 4, {0, 0, 0}, gFilePage4ButtonPositions, gFilePage4ButtonTextIds},
    {5, 10, {0, 0, 0}, gFilePage5ButtonPositions, gFilePage5ButtonTextIds},
    {6, 9, {0, 0, 0}, gFilePage6ButtonPositions, gFilePage6ButtonTextIds},
    {7, 11, {0, 0, 0}, gFilePage3ButtonPositions, gFilePage7ButtonTextIds},
    {8, 6, {0, 0, 0}, gFilePage8ButtonPositions, gFilePage8ButtonTextIds},
    {9, 4, {0, 0, 0}, gFilePage4ButtonPositions, gFilePage9ButtonTextIds},
    {10, 4, {0, 0, 0}, gFilePage4ButtonPositions, gFilePage10ButtonTextIds},
    {11, 3, {0, 0, 0}, gFilePage11ButtonPositions, gFilePage1ButtonTextIds},
    {12, 4, {0, 0, 0}, gFilePage2ButtonPositions, gFilePage12ButtonTextIds},
    {13, 11, {0, 0, 0}, gFilePage3ButtonPositions, gFilePage3ButtonTextIds},
    {14, 11, {0, 0, 0}, gFilePage14ButtonPositions, gFilePage7ButtonTextIds},
    {15, 3, {0, 0, 0}, gFilePage15ButtonPositions, gFilePage8ButtonTextIds},
    {16, 3, {0, 0, 0}, gFilePage15ButtonPositions, gFilePage16ButtonTextIds},
};
static u8 gMenuIconSet9Kinds[1] = {6};
static u8 gMenuIconSet29Kinds[1] = {0x20};
static MenuIconSet gMenuIconSetTable[33] = {
    {0, 0, 0, 1},
    {gMenuIconSet1Positions, gMenuIconSet1Kinds, 6, 1},
    {gMenuIconSet2Positions, gMenuIconSet2Kinds, 7, 1},
    {gMenuIconSet2Positions, gMenuIconSet3Kinds, 7, 1},
    {gMenuIconSet4Positions, gMenuIconSet4Kinds, 8, 1},
    {gMenuIconSet2Positions, gMenuIconSet5Kinds, 7, 1},
    {gMenuIconSet4Positions, gMenuIconSet6Kinds, 8, 1},
    {gMenuIconSet4Positions, gMenuIconSet7Kinds, 8, 1},
    {gMenuIconSet8Positions, gMenuIconSet8Kinds, 9, 1},
    {gMenuIconSet9Positions, gMenuIconSet9Kinds, 1, 1},
    {gMenuIconSet10Positions, gMenuIconSet10Kinds, 2, 1},
    {0, 0, 0, 1},
    {gMenuIconSet12Positions, gMenuIconSet12Kinds, 1, 1},
    {gMenuIconSet13Positions, gMenuIconSet13Kinds, 1, 1},
    {0, 0, 0, 1},
    {gMenuIconSet15Positions, gMenuIconSet15Kinds, 2, 1},
    {gMenuIconSet16Positions, gMenuIconSet16Kinds, 3, 2},
    {gMenuIconSet16Positions, gMenuIconSet17Kinds, 3, 2},
    {gMenuIconSet13Positions, gMenuIconSet18Kinds, 1, 2},
    {gMenuIconSet19Positions, gMenuIconSet19Kinds, 1, 2},
    {gMenuIconSet20Positions, gMenuIconSet20Kinds, 1, 2},
    {gMenuIconSet10Positions, gMenuIconSet21Kinds, 2, 1},
    {0, 0, 0, 1},
    {0, 0, 0, 1},
    {gMenuIconSet10Positions, gMenuIconSet24Kinds, 2, 1},
    {gMenuIconSet10Positions, gMenuIconSet25Kinds, 2, 1},
    {gMenuIconSet26Positions, gMenuIconSet15Kinds, 2, 0},
    {gMenuIconSet26Positions, gMenuIconSet27Kinds, 2, 0},
    {gMenuIconSet28Positions, gMenuIconSet15Kinds, 2, 0},
    {gMenuIconSet9Positions, gMenuIconSet29Kinds, 1, 1},
    {gMenuIconSet10Positions, gMenuIconSet30Kinds, 2, 1},
    {gMenuIconSet31Positions, gMenuIconSet31Kinds, 3, 1},
    {gMenuIconSet32Positions, gMenuIconSet32Kinds, 4, 1},
};

struct MiniMapIcon {
    s32 mKind;
    s16 mPosX;
    s16 mPosZ;
};

static inline void ReopenPokemonMenuIcon(MenuIconGroup *group, s32 index, s32 startScale);

static inline MapParams *GetYakumonoMapMgrRecord(s32 mapIndex);

static inline void QueueYakumonoTextChars(s32 pixels, u16 size, s32 dest);

static inline YakumonoRow *GetMenuYakumonoRow(EnumInt yakumonoIndex);

static inline void SetFileShadowOffset(TouchShadowObj *shadow, s16 offset);

static inline u32 GetClearCheckerBufferSize(CompressibleFile *file, s32 count);

static inline BOOL IsDictionaryPrintFileOpen(CompressibleFile *file);

MenuIcon::~MenuIcon() {
    if (mCopyObj != 0) {
        delete mCopyObj;
    }
    if (mShadowObj != 0) {
        delete mShadowObj;
    }
}

void SetMenuIconPosition(MenuIcon *icon, s32 x, s32 y) {
    SetObjPosition(&icon->mObj, x, y);
    if (icon->mCopyObj != 0) {
        SetObjPosition(icon->mCopyObj, x, y);
    }
}

void MenuIcon::ReleaseIcon() {
    if (mShadowObj != 0) {
        delete mShadowObj;
        mShadowObj = 0;
    }
    FreeObjCharsVram(&mObj);
    FreeObjPaletteVram(&mObj);
    if (mCopyObj != 0) {
        FreeObjCharsVram(mCopyObj);
        FreeObjPaletteVram(mCopyObj);
        delete mCopyObj;
        mCopyObj = 0;
    }
    mLoaded = 0;
}

static inline BOOL IsMenuIconFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void MenuIcon::LoadIcon(s32 kind, signed char paletteRow, s32 hasShadow, u8 enabled, u8 priority) {
    u8 priorityCopy;
    DataFile data;
    CompressibleFile file;
    s32 i;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, gMenuIconDataTable[kind].mFileName);
    ReadFileData(&file, &mFile, 0);
    DC_FlushRange(&mFile, GetFileDataSize(&file));
    LoadDataFileData(&data, &mFile, GetFileDataSize(&file));
    mStandObjDesc = (Unk020295fcE *) FindDataFileEntry(&data, "standObjDesc");
    SetObjDesc(&mObj, (u8 *) mStandObjDesc, 1, 0);
    if ((mObjFlags & 0x20) != 0) {
        QueueSubObjChars(&mObj, mStandObjDesc->mChars->mData, mStandObjDesc->mChars->mSize);
    } else {
        QueueMainObjChars(&mObj, mStandObjDesc->mChars->mData, mStandObjDesc->mChars->mSize);
    }
    SetObjAnim(&mObj, 0);
    FreeObjMatrix(&mObj);
    RewindObjAnim(&mObj);
    SetObjAnimPaused(&mObj, 0);
    priorityCopy = priority;
    SetObjPriority(&mObj, priorityCopy);
    SetObjReverseParts(&mObj, 1);
    MIi_CpuCopy16(mStandObjDesc->mPalette->mData, &mDimPalette, 0x20);
    for (i = 0; i < 16; i++) {
        u16 color = mDimPalette[i];
        mDimPalette[i] = (((color & 0x7c00) >> 11) << 10) | (((color & 0x1f) >> 1) | (((color & 0x3e0) >> 6) << 5));
    }
    {
        HeapReuseFreedScope v;
        mCopyVisible = gMenuIconDataTable[kind].mCopyVisible;
        if (mCopyObj == 0) {
            mCopyObj = new Obj(mObj);
        }
        FreeObjMatrix(mCopyObj);
        RewindObjAnim(mCopyObj);
        SetObjPriority(mCopyObj, priorityCopy);
        if (mCopyVisible == 1) {
            SetObjAnimPaused(mCopyObj, 0);
            SetObjAnim(mCopyObj, 1);
        } else {
            SetObjAnim(mCopyObj, 0);
            SetObjAnimPaused(mCopyObj, 1);
            SetMenuIconCopyParked(this, 1);
        }
        if (hasShadow != 0) {
            if (mShadowObj == 0) {
                mShadowObj = new TouchShadowObj(mObj);
            }
            SetObjAnim(mShadowObj, gMenuIconDataTable[kind].mShadowAnimId);
            FreeObjMatrix(mShadowObj);
            RewindObjAnim(mShadowObj);
            SetObjPriority(mShadowObj, priorityCopy);
            if (gMenuIconDataTable[kind].mShadowAnimId == 0) {
                mShadowObj->mPaletteOffset =
                    paletteRow - (signed char) (mShadowObj->mPaletteVram->mEntry->mBlock->mStart >> 5);
            }
        }
        mLoaded = 1;
        SetMenuIconEnabled(this, enabled);
    }
    if (IsMenuIconFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void SetMenuIconParked(MenuIcon *icon, s32 parked) {
    if (icon->mShadowObj != 0) {
        SetObjParked(icon->mShadowObj, parked);
    }
    SetTouchObjParked(&icon->mObj, parked);
    if (icon->mCopyObj != 0) {
        if (icon->mCopyVisible != 0) {
            SetObjParked(icon->mCopyObj, parked);
        } else {
            SetObjParked(icon->mCopyObj, 1);
        }
    }
}

void SetMenuIconCopyParked(MenuIcon *icon, s32 parked) {
    Obj *copyObj = icon->mCopyObj;
    if (copyObj != 0) {
        if (icon->mCopyVisible != 0) {
            SetObjParked(copyObj, parked);
        } else {
            SetObjParked(copyObj, 1);
        }
    }
}

void SetMenuIconShadowParked(MenuIcon *icon, s32 parked) {
    if (icon->mShadowObj != 0) {
        SetObjParked(icon->mShadowObj, parked);
    }
}

void SetMenuIconKind(MenuIcon *icon, u8 kind) {
    icon->mKind = kind;
    SetTouchObjArea(&icon->mObj, TOUCH_AREA_AT_OBJ, gMenuIconDataTable[kind].mTouchLeft,
                    gMenuIconDataTable[kind].mTouchTop, gMenuIconDataTable[kind].mTouchRight,
                    gMenuIconDataTable[kind].mTouchBottom);
}

void SetMenuIconTimers(MenuIcon *icon, u16 moveTimer, u16 delayTimer) {
    icon->mMoveTimer = moveTimer;
    icon->mDelayTimer = delayTimer;
}

void StartMenuIconScale(MenuIcon *icon, s32 scale, s32 targetScale, s32 scalePerFrame) {
    s32 matrix[4];
    if (icon->mLoaded != 0) {
        icon->mScale = scale;
        __clear(matrix, 16);
        matrix[0] = icon->mScale;
        matrix[3] = icon->mScale;
        FreeObjMatrix(&icon->mObj);
        SetObjMatrix(&icon->mObj, matrix);
        if (icon->mShadowObj != 0) {
            FreeObjMatrix(icon->mShadowObj);
            SetObjMatrix(icon->mShadowObj, matrix);
        }
        icon->mScalePerFrame = scalePerFrame;
        icon->mTargetScale = targetScale;
    }
}

void SetMenuIconAttrBits(MenuIcon *icon, s32 attrBits) {
    if (icon->mLoaded == 1) {
        SetObjAttrBits(&icon->mObj, attrBits);
        if (icon->mShadowObj != 0) {
            SetObjAttrBits(icon->mShadowObj, attrBits);
        }
    }
}

void PressMenuIcon(MenuIcon *icon, s32 pressOffset, signed char paletteRow, s32 pushFrameCount,
                   signed char returnFrameCount) {
    StartTouchObjPress(
        &icon->mObj, pressOffset, pressOffset, pushFrameCount, returnFrameCount,
        (signed char) (paletteRow - (signed char) (icon->mObj.mPaletteVram->mEntry->mBlock->mStart >> 5)));
}

void SetMenuIconEnabled(MenuIcon *icon, u8 enabled) {
    if (icon->mLoaded == 1) {
        icon->mObj.mTouchEnabled = enabled;
        if ((icon->mObjFlags & 0x20) != 0) {
            if (enabled == 0) {
                QueueSubObjPalette(&icon->mObj, icon->mDimPalette, 0x20);
            } else {
                QueueSubObjPalette(&icon->mObj, icon->mStandObjDesc->mPalette->mData, 0x20);
            }
        } else {
            if (enabled == 0) {
                QueueMainObjPalette(&icon->mObj, icon->mDimPalette, 0x20);
            } else {
                QueueMainObjPalette(&icon->mObj, icon->mStandObjDesc->mPalette->mData, 0x20);
            }
        }
    }
}

BOOL UpdateMenuIconPress(MenuIcon *icon) {
    if (icon->mLoaded == 0) {
        return FALSE;
    }
    if (icon->mCopyObj != 0) {
        s16 y = GetObjY(&icon->mObj);
        s16 x = GetObjX(&icon->mObj);
        SetObjPosition(icon->mCopyObj, x, y);
    }
    if (icon->mObj.mPressTimer != 0) {
        return TRUE;
    }
    return FALSE;
}

void SetMenuIconTarget(MenuIcon *icon, u16 x, u16 y) {
    icon->mTargetX = x;
    icon->mTargetY = y;
}

void SetMenuIconOrigin(MenuIcon *icon, s16 x, s16 y) {
    icon->mOriginX = x;
    icon->mOriginY = y;
}

int UpdateMenuIcon(MenuIcon *icon) {
    s32 scalePerFrame = icon->mScalePerFrame;
    s32 matrix[4];
    s32 targetScale;
    s32 scaleOrX;
    s32 y;
    if (scalePerFrame != 0) {
        targetScale = icon->mTargetScale;
        scaleOrX = icon->mScale;
        if ((scaleOrX > targetScale && scaleOrX + scalePerFrame <= targetScale) ||
            (scaleOrX < targetScale && scaleOrX + scalePerFrame >= targetScale)) {
            icon->mScale = targetScale;
            icon->mTargetScale = icon->mScalePerFrame = 0;
        } else {
            icon->mScale += scalePerFrame;
        }
        __clear(matrix, 16);
        matrix[0] = icon->mScale;
        matrix[3] = icon->mScale;
        FreeObjMatrix(&icon->mObj);
        SetObjMatrix(&icon->mObj, matrix);
        if (icon->mShadowObj != 0) {
            FreeObjMatrix(icon->mShadowObj);
            SetObjMatrix(icon->mShadowObj, matrix);
        }
    }
    switch (icon->mState) {
        case 1:
            if (&gMenuIconSetTable[icon->mSetIndex] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mObj), icon->mTargetX, icon->mMoveTimer);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mObj), icon->mTargetY, icon->mMoveTimer);
                SetMenuIconPosition(icon, scaleOrX, y);
                if (icon->mMoveTimer == 0) {
                    if (icon->mLoaded == 1) {
                        icon->mState = 2;
                    }
                    SetMenuIconAttrBits(icon, 0);
                    if (icon->mSetIndex == 16 && IsObjParked(&icon->mObj) == 1) {
                    } else if (IsObjParked(&icon->mObj) == 0) {
                        SetMenuIconCopyParked(icon, 0);
                    }
                    return 1;
                }
                icon->mMoveTimer -= 1;
            }
            break;
        case 3:
            scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mObj), 24, icon->mMoveTimer);
            y = ComputeNextTowardTarget((s16) GetObjY(&icon->mObj), -205, icon->mMoveTimer);
            if (icon->mMoveTimer == 0) {
                SetMenuIconPosition(icon, scaleOrX, y);
                if (icon->mLoaded == 1) {
                    icon->mState = 0;
                }
                icon->ReleaseIcon();
                return 1;
            }
            if (icon->mDelayTimer != 0) {
                icon->mDelayTimer -= 1;
                break;
            }
            SetMenuIconPosition(icon, scaleOrX, y);
            icon->mMoveTimer -= 1;
            if (y < -32) {
                if (icon->mLoaded == 1) {
                    icon->mState = 0;
                }
                SetMenuIconParked(icon, 1);
                icon->ReleaseIcon();
                return 1;
            }
            break;
        case 4:
            if (&gMenuIconSetTable[icon->mSetIndex] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mObj), icon->mOriginX, icon->mMoveTimer);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mObj), icon->mOriginY, icon->mMoveTimer);
                if (icon->mMoveTimer == 0) {
                    SetMenuIconPosition(icon, scaleOrX, y);
                    if (icon->mLoaded == 1) {
                        icon->mState = 0;
                    }
                    return 1;
                }
                if (icon->mDelayTimer != 0) {
                    icon->mDelayTimer -= 1;
                    if (icon->mDelayTimer == 0) {
                        SetMenuIconCopyParked(icon, 1);
                        SetMenuIconAttrBits(icon, 0x100);
                        StartMenuIconScale(icon, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                SetMenuIconPosition(icon, scaleOrX, y);
                icon->mMoveTimer -= 1;
                if (icon->mMoveTimer == 0) {
                    SetMenuIconAttrBits(icon, 0);
                    SetMenuIconParked(icon, 1);
                }
            }
            break;
        case 5:
            if (&gMenuIconSetTable[icon->mSetIndex] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mObj), icon->mOriginX, icon->mMoveTimer);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mObj), icon->mOriginY, icon->mMoveTimer);
                if (icon->mMoveTimer == 0) {
                    SetMenuIconPosition(icon, scaleOrX, y);
                    if (icon->mLoaded == 1) {
                        icon->mState = 0;
                    }
                    return 1;
                }
                if (icon->mDelayTimer != 0) {
                    icon->mDelayTimer -= 1;
                    if (icon->mDelayTimer == 0) {
                        SetMenuIconCopyParked(icon, 1);
                    }
                    break;
                }
                SetMenuIconPosition(icon, scaleOrX, y);
                icon->mMoveTimer -= 1;
                if (icon->mMoveTimer == 0) {
                    SetMenuIconParked(icon, 1);
                }
            }
            break;
        case 6:
            if (&gMenuIconSetTable[icon->mSetIndex] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mObj), icon->mOriginX, icon->mMoveTimer);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mObj), icon->mOriginY, icon->mMoveTimer);
                if (icon->mMoveTimer == 0) {
                    SetMenuIconPosition(icon, scaleOrX, y);
                    if (icon->mLoaded == 1) {
                        icon->mState = 0;
                    }
                    icon->mSetIndex = 0;
                    SetMenuIconKind(icon, 0);
                    icon->ReleaseIcon();
                    return 1;
                }
                if (icon->mDelayTimer != 0) {
                    icon->mDelayTimer -= 1;
                    if (icon->mDelayTimer == 0) {
                        SetMenuIconCopyParked(icon, 1);
                        SetMenuIconAttrBits(icon, 0x100);
                        StartMenuIconScale(icon, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                SetMenuIconPosition(icon, scaleOrX, y);
                icon->mMoveTimer -= 1;
                if (icon->mMoveTimer == 0) {
                    SetMenuIconAttrBits(icon, 0);
                    SetMenuIconParked(icon, 1);
                }
            }
            break;
        case 7:
            if (icon->mMoveTimer == 0) {
                if (icon->mLoaded == 1) {
                    icon->mState = 0;
                }
                icon->ReleaseIcon();
                return 1;
            }
            if (icon->mMoveTimer != 0) {
                icon->mMoveTimer -= 1;
                if (icon->mMoveTimer == 0) {
                    SetMenuIconCopyParked(icon, 1);
                    SetMenuIconShadowParked(icon, 1);
                }
            }
            break;
    }
    return 0;
}

MenuIconGroup::MenuIconGroup(u16 objFlags, s32 iconCount) {
    s32 i;
    s32 j;
    mShadowPaletteRef = 0;
    mWhitePaletteRef = 0;
    mOpenTimer = 0;
    for (i = 0; i < 9; i++) {
        mIcons[i] = 0;
    }
    for (j = 0; j < iconCount; j++) {
        MenuIcon *icon = new MenuIcon(objFlags);
        mIcons[j] = icon;
    }
    if (mShadowPaletteRef == 0) {
        for (i = 0; i < 16; i++) {
            mShadowPalette[i] = 0x2529;
        }
        if ((objFlags & 0x20) != 0) {
            mShadowPaletteRef = AllocPaletteVram(&gObjSubMgr->mPlttVramMgr, (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            QueueCallThreeArgs(gCallQueue, 0x68, (s32) this, mShadowPaletteRef->mEntry->mBlock->mStart, 32);
        } else {
            mShadowPaletteRef = AllocPaletteVram(&gObjMainMgr->mPlttVramMgr, (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            QueueCallThreeArgs(gCallQueue, 0x37, (s32) this, mShadowPaletteRef->mEntry->mBlock->mStart, 32);
        }
    }
    if (mWhitePaletteRef == 0) {
        for (i = 0; i < 16; i++) {
            mWhitePalette[i] = 0x7fff;
        }
        if ((objFlags & 0x20) != 0) {
            mWhitePaletteRef = AllocPaletteVram(&gObjSubMgr->mPlttVramMgr, (signed char *) mWhitePalette, 16, 32);
            DC_FlushRange(mWhitePalette, 32);
            QueueCallThreeArgs(gCallQueue, 0x68, (s32) mWhitePalette, mWhitePaletteRef->mEntry->mBlock->mStart, 32);
        } else {
            mWhitePaletteRef = AllocPaletteVram(&gObjMainMgr->mPlttVramMgr, (signed char *) mWhitePalette, 16, 32);
            DC_FlushRange(mWhitePalette, 32);
            QueueCallThreeArgs(gCallQueue, 0x37, (s32) mWhitePalette, mWhitePaletteRef->mEntry->mBlock->mStart, 32);
        }
    }
    for (i = 0; i < 9; i++) {
        if (mIcons[i] != 0) {
            SetMenuIconParked(mIcons[i], 1);
        }
    }
}

MenuIconGroup::~MenuIconGroup() {
    s32 i;
    if (mShadowPaletteRef != 0) {
        if (mShadowPaletteRef != 0) {
            FreePaletteVramRef(mShadowPaletteRef);
        }
    }
    if (mWhitePaletteRef != 0) {
        if (mWhitePaletteRef != 0) {
            FreePaletteVramRef(mWhitePaletteRef);
        }
    }
    for (i = 0; i < 9; i++) {
        MenuIcon *icon = mIcons[i];
        if (icon != 0) {
            if (icon != 0) {
                icon->~MenuIcon();
                ::operator delete(icon);
            }
        }
    }
}

static inline MenuIconSet *GetMenuIconSet(s32 setIndex) {
    return &gMenuIconSetTable[setIndex];
}

void OpenMenuIcons(MenuIconGroup *group, s32 setIndex, s16 originX, s16 originY, s32 openTimer, u8 enabledKind) {
    group->mOpenTimer = openTimer;
    SetupMenuIcons(group, setIndex, originX, originY, 1, enabledKind);
}

void ShowMenuIcons(MenuIconGroup *group, s32 setIndex, s32 openTimer) {
    group->mOpenTimer = openTimer;
    SetupMenuIcons(group, setIndex, 0, 0, 0, 0);
}

void LoadMenuIconSlot(MenuIconGroup *group, s32 slot, s32 kind, u8 enabled, u8 priority) {
    s32 paletteRow;
    MenuIcon *icon = group->mIcons[slot];
    if (icon != 0) {
        if (group->mShadowPaletteRef != 0) {
            paletteRow =
                group->mShadowPaletteRef->mEntry->mBlock->mStart / (group->mShadowPaletteRef->mEntry->mColorCount * 2);
        } else {
            paletteRow = 0;
        }
        icon->LoadIcon(kind, paletteRow, 1, enabled, priority);
    }
}

void SetupMenuIcons(MenuIconGroup *group, s32 setIndex, s16 originX, s16 originY, s32 moveOut, s32 enabledKind) {
    s32 iconIndex;
    s32 delayTimer;
    u8 defaultEnabled;
    s32 parked;
    s32 copyParked;
    s32 zero;
    s32 slot;
    u8 enabled;
    s32 pairOffset;
    MenuIconSet *iconSet;
    iconSet = &gMenuIconSetTable[setIndex];
    if (iconSet != 0) {
        delayTimer = 0;
        defaultEnabled = 0;
        parked = 0;
        copyParked = 0;
        zero = 0;
        for (iconIndex = 0; iconIndex < iconSet->mCount; iconIndex++) {
            slot = FindFreeMenuIcon(group);
            if (slot != ~zero) {
                if (enabledKind == iconSet->mKinds[iconIndex] || enabledKind == 0) {
                    enabled = 1;
                } else {
                    enabled = defaultEnabled;
                }
                LoadMenuIconSlot(group, slot, iconSet->mKinds[iconIndex], enabled, iconSet->mPriority);
                if (group->mIcons[slot] != 0) {
                    SetMenuIconOrigin(group->mIcons[slot], originX, originY);
                }
                if (group->mIcons[slot] != 0) {
                    SetMenuIconParked(group->mIcons[slot], parked);
                }
                if (group->mIcons[slot] != 0) {
                    group->mIcons[slot]->mSetIndex = setIndex;
                }
                u8 kind = iconSet->mKinds[iconIndex];
                if (group->mIcons[slot] != 0) {
                    SetMenuIconKind(group->mIcons[slot], kind);
                }
                if (moveOut != 0) {
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconPosition(group->mIcons[slot], originX, originY);
                    }
                    u8 targetY = *(iconSet->mPositions + iconIndex * 2 + 1);
                    u8 targetX = iconSet->mPositions[iconIndex * 2];
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconTarget(group->mIcons[slot], targetX, targetY);
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconCopyParked(group->mIcons[slot], 1);
                    }
                    if (group->mIcons[slot] != 0 && group->mIcons[slot]->mLoaded == 1) {
                        group->mIcons[slot]->mState = 1;
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconTimers(group->mIcons[slot], 8, delayTimer);
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconAttrBits(group->mIcons[slot], 0x100);
                    }
                    if (group->mIcons[slot] != 0) {
                        StartMenuIconScale(group->mIcons[slot], 0x5000, 0x1000, -0x800);
                    }
                } else {
                    pairOffset = iconIndex * 2;
                    u8 posY = *(iconSet->mPositions + pairOffset + 1);
                    u8 posX = iconSet->mPositions[pairOffset];
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconPosition(group->mIcons[slot], posX, posY);
                    }
                    u8 targetY = *(iconSet->mPositions + pairOffset + 1);
                    u8 targetX = iconSet->mPositions[pairOffset];
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconTarget(group->mIcons[slot], targetX, targetY);
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconCopyParked(group->mIcons[slot], copyParked);
                    }
                    if (group->mIcons[slot] != 0 && group->mIcons[slot]->mLoaded == 1) {
                        group->mIcons[slot]->mState = 2;
                    }
                }
            }
        }
    }
}

void OpenOtherTownMenuIcons(MenuIconGroup *group, s32 townStatIndex) {
    u8 townKinds[3];
    u8 townCount = 0;
    s32 i;
    s32 parked;
    s32 delayTimer;
    s32 zero;
    u8 kind;
    MenuIconSet *iconSet;
    s32 iconIndex;
    s32 slot;
    u8 targetX;
    u8 targetY;
    __clear(townKinds, 3);
    for (i = 0; i < 4; i++) {
        if (townStatIndex != gTownMenuIconPairs[i * 2]) {
            townKinds[townCount++] = *(gTownMenuIconPairs + i * 2 + 1);
        }
    }

    EnumInt setIndex = (EnumInt) 32;
    iconSet = GetMenuIconSet(setIndex);
    if (iconSet != 0) {
        parked = 0;
        delayTimer = 0;
        zero = 0;
        for (iconIndex = 0; iconIndex < iconSet->mCount; iconIndex++) {
            {
                slot = FindFreeMenuIcon(group);
                if (slot != ~zero) {
                    if (iconSet->mKinds[iconIndex] == 32) {
                        kind = 32;
                    } else {
                        kind = townKinds[iconIndex];
                    }
                    LoadMenuIconSlot(group, slot, kind, 1, iconSet->mPriority);
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconOrigin(group->mIcons[slot], 128, 96);
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconParked(group->mIcons[slot], parked);
                    }
                    if (group->mIcons[slot] != 0) {
                        group->mIcons[slot]->mSetIndex = 32;
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconKind(group->mIcons[slot], kind);
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconPosition(group->mIcons[slot], 128, 96);
                    }
                    targetY = *(iconSet->mPositions + iconIndex * 2 + 1);
                    targetX = iconSet->mPositions[iconIndex * 2];
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconTarget(group->mIcons[slot], targetX, targetY);
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconCopyParked(group->mIcons[slot], 1);
                    }
                    if (group->mIcons[slot] != 0 && group->mIcons[slot]->mLoaded == 1) {
                        group->mIcons[slot]->mState = 1;
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconTimers(group->mIcons[slot], 8, delayTimer);
                    }
                    if (group->mIcons[slot] != 0) {
                        SetMenuIconAttrBits(group->mIcons[slot], 0x100);
                    }
                    if (group->mIcons[slot] != 0) {
                        StartMenuIconScale(group->mIcons[slot], 0x5000, 0x1000, -0x800);
                    }
                }
            }
        }
    }
}

s32 FindFreeMenuIcon(MenuIconGroup *group) {
    s32 i;
    for (i = 0; i < 9; i++) {
        MenuIcon *icon = group->mIcons[i];
        if (icon != 0 && icon->mState == 0) {
            return i;
        }
    }
    return -1;
}

s32 FindMenuIcon(MenuIconGroup *group, s32 kind) {
    s32 i;
    for (i = 0; i < 9; i++) {
        MenuIcon *icon = group->mIcons[i];
        if (icon != 0 && kind == icon->mKind) {
            return i;
        }
    }
    return -1;
}

u8 GetTouchedMenuIcon(MenuIconGroup *group, s32 x, s32 y) {
    u8 i;
    for (i = 0; i < 9; i++) {
        MenuIcon *icon = group->mIcons[i];
        if (icon && icon->mState == 2 && IsPointInTouchArea(&icon->mObj, x, y)) {
            return group->mIcons[i]->mKind;
        }
    }
    return 0;
}

s32 UpdateMenuIcons(MenuIconGroup *group) {
    s32 finishedState = 0;
    s32 i;
    s32 firstIndex = 0;
    s32 prevState;
    for (i = 0; i < 9; i++) {
        MenuIconGroup *shiftedGroup = (MenuIconGroup *) ((u8 *) group + i * 4);
        if (shiftedGroup->mIcons[0] != 0 && UpdateMenuIconPress(shiftedGroup->mIcons[0]) == 0) {
            prevState = shiftedGroup->mIcons[0]->mState;
            if (UpdateMenuIcon(shiftedGroup->mIcons[0]) != 0) {
                s32 k;
                for (k = firstIndex; k < 9; k++) {
                    if (prevState == shiftedGroup->mIcons[0]->mState) {
                        break;
                    }
                }
                if (k == 9) {
                    finishedState = prevState;
                }
            }
        }
    }
    if (group->mOpenTimer != 0) {
        group->mOpenTimer--;
    }
    return finishedState;
}

void CloseMenuIcons(MenuIconGroup *group, signed char kind, s32 chosenState, s32 otherState, signed char pressOffset,
                    signed char pressFrames, signed char returnFrames) {
    s32 chosenIndex;
    s32 i;
    s32 defaultRow;
    s32 delayTimer;
    s32 paletteRow;
    MenuIcon *icon;
    if (kind != 0) {
        chosenIndex = FindMenuIcon(group, kind);
    } else {
        chosenIndex = -1;
    }
    defaultRow = 0;
    delayTimer = 0;
    for (i = 0; i < 9; i++) {
        icon = group->mIcons[i];
        if (icon != 0) {
            if (i == chosenIndex) {
                if (group->mWhitePaletteRef != 0) {
                    paletteRow = group->mWhitePaletteRef->mEntry->mBlock->mStart /
                                 (group->mWhitePaletteRef->mEntry->mColorCount * 2);
                } else {
                    paletteRow = defaultRow;
                }
                PressMenuIcon(icon, *OFFSET_PTR(s8, &pressOffset, 0), paletteRow, *OFFSET_PTR(s8, &pressFrames, 0),
                              *OFFSET_PTR(s8, &returnFrames, 0));
                if (group->mIcons[i]->mLoaded == 1) {
                    group->mIcons[i]->mState = chosenState;
                }
                if (chosenState == 3) {
                    SetMenuIconTimers(group->mIcons[i], 30, 8);
                } else if (chosenState == 7) {
                    SetMenuIconTimers(group->mIcons[i], 9, delayTimer);
                } else {
                    SetMenuIconTimers(group->mIcons[i], 8, 8);
                }
            } else {
                if (icon->mLoaded == 1) {
                    icon->mState = otherState;
                }
                SetMenuIconTimers(group->mIcons[i], 8, 1);
            }
        }
    }
}

s32 IsAnyMenuIconPressing(MenuIconGroup *group) {
    s32 i;
    MenuIcon *icon;
    for (i = 0; i < 9; i++) {
        icon = group->mIcons[i];
        if (icon != 0 && icon->mObj.mPressTimer != 0) {
            return 1;
        }
    }
    return 0;
}

BOOL IsAnyMenuIconUsed(MenuIconGroup *group) {
    s32 i;
    for (i = 0; i < 9; i++) {
        MenuIcon *icon = group->mIcons[i];
        if (icon != 0 && icon->mState != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsAnyMenuIconOpen(MenuIconGroup *group) {
    u8 i;
    for (i = 0; i < 9; i++) {
        MenuIcon *icon = group->mIcons[i];
        if (icon != 0 && icon->mState == 2) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL IsMenuTitleIconFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void LoadMenuTitleIcon(MenuTitleIcon *icon, const char *path) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, path);
    ReadFileData(&file, icon, 0);
    DC_FlushRange(icon, GetFileDataSize(&file));
    LoadDataFileData(&data, icon, GetFileDataSize(&file));
    SetObjDesc(&icon->mObj, FindDataFileEntry(&data, "standObjDesc"), 1, 1);
    SetObjAnim(&icon->mObj, 0);
    FreeObjMatrix(&icon->mObj);
    RewindObjAnim(&icon->mObj);
    SetObjAnimPaused(&icon->mObj, 0);
    if (IsMenuTitleIconFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void UpdateMenuTitleIcon(MenuTitleIcon *icon) {
    s32 x;
    s32 y;

    if (icon->mDelayTimer != 0) {
        icon->mDelayTimer = icon->mDelayTimer - 1;
        return;
    }
    switch (icon->mState) {
        case 3:
            if (icon->mMoveTimer == 0) {
                SetObjPosition(&icon->mObj, icon->mTargetX, icon->mTargetY);
                SetObjPriority(&icon->mObj, 1);
                icon->mState = 2;
                return;
            }
            x = ComputeNextTowardTarget((s16) GetObjX(&icon->mObj), icon->mTargetX, *OFFSET_PTR(u16, icon, 0xe50));
            y = ComputeNextTowardTarget((s16) GetObjY(&icon->mObj), icon->mTargetY, *OFFSET_PTR(u16, icon, 0xe50));
            SetObjPosition(&icon->mObj, x, y);
            if (y < 192) {
                SetObjParked(&icon->mObj, 0);
            }
            icon->mMoveTimer = icon->mMoveTimer - 1;
            break;
        case 4:
            if (icon->mMoveTimer == 0) {
                SetObjPosition(&icon->mObj, 24, -32);
                icon->mState = 0;
                return;
            }
            x = ComputeNextTowardTarget((s16) GetObjX(&icon->mObj), 24, *OFFSET_PTR(u16, icon, 0xe50));
            y = ComputeNextTowardTarget((s16) GetObjY(&icon->mObj), -32, icon->mMoveTimer);
            SetObjPosition(&icon->mObj, x, y);
            icon->mMoveTimer = icon->mMoveTimer - 1;
            break;
    }
}

void SetMenuTitleIconTarget(MenuTitleIcon *icon, s16 targetX, s16 targetY) {
    icon->mTargetX = targetX;
    icon->mTargetY = targetY;
}

CursorObjBase::CursorObjBase(u32 flags) : TouchObj(flags) {
    mFollowObj = 0;
    mFollowOffsetX = 0;
    mFollowOffsetY = 0;
    mTargetX = 0;
    mTargetY = 0;
    mMoveSpeed = 0;
    mDelayTimer = 0;
    mMoving = 0;
    mDelayed = 0;
}

CursorObjBase::CursorObjBase(u8 areaKind, s32 left, s32 top, s32 right, s32 bottom, u32 flags)
    : TouchObj(areaKind, left, top, right, bottom, flags) {
    mFollowObj = 0;
    mFollowOffsetX = 0;
    mFollowOffsetY = 0;
    mTargetX = 0;
    mTargetY = 0;
    mMoveSpeed = 0;
    mDelayTimer = 0;
    mMoving = 0;
    mDelayed = 0;
}

CursorObjBase::CursorObjBase(CursorObjBase &source) : TouchObj(source) {
    mFollowObj = source.mFollowObj;
    mFollowOffsetX = source.mFollowOffsetX;
    mFollowOffsetY = source.mFollowOffsetY;
    mTargetX = source.mTargetX;
    mTargetY = source.mTargetY;
    mMoveSpeed = source.mMoveSpeed;
    mDelayTimer = source.mDelayTimer;
    mMoving = source.mMoving;
    mDelayed = source.mDelayed;
}

void CursorObjBase::UpdateObj() {
    s16 x;
    s16 y;
    s32 cursorX;
    s32 cursorY;
    TouchObj::UpdateObj();
    if (mDelayed == 1) {
        if (mDelayTimer != 0) {
            mDelayTimer--;
            if (mDelayTimer == 0) {
                mDelayed = 0;
            }
        } else {
            mDelayed = 0;
        }
    } else if (mMoving == 1) {
        x = GetObjX(this);
        y = GetObjY(this);
        if (mTargetX != x || mTargetY != y) {
            if (mTargetX > x) {
                x = x + mMoveSpeed;
                if (mTargetX < x) {
                    x = mTargetX;
                }
            } else if (mTargetX < x) {
                x = x - mMoveSpeed;
                if (mTargetX > x) {
                    x = mTargetX;
                }
            }
            if (mTargetY > y) {
                y = y + mMoveSpeed;
                if (mTargetY < y) {
                    y = mTargetY;
                }
            } else if (mTargetY < y) {
                y = y - mMoveSpeed;
                if (mTargetY > y) {
                    y = mTargetY;
                }
            }
            SetObjPosition(this, x, y);
            if (mTargetX == x && mTargetY == y) {
                mMoving = 0;
            }
        } else {
            mMoving = 0;
        }
    }
    if (mFollowObj != 0) {
        cursorX = GetObjX(this);
        cursorY = GetObjY(this);
        SetObjPosition(mFollowObj, mFollowOffsetX + cursorX, mFollowOffsetY + cursorY);
    }
}

void StartCursorObjMove(CursorObjBase *cursor, s16 x, s16 y, u8 delayTimer, s16 moveSpeed) {
    cursor->mTargetX = x;
    cursor->mTargetY = y;
    cursor->mMoveSpeed = moveSpeed;
    cursor->mMoving = 1;
    if (delayTimer != 0) {
        cursor->mDelayTimer = delayTimer;
        cursor->mDelayed = 1;
    } else {
        cursor->mDelayed = 0;
    }
}

void StopCursorObjMove(CursorObjBase *cursor) {
    cursor->mMoving = 0;
    cursor->mDelayed = 0;
}

void SetCursorObjFollowObj(CursorObjBase *cursor, Obj *followObj, s32 offsetX, s32 offsetY) {
    cursor->mFollowObj = followObj;
    cursor->mFollowOffsetX = offsetX;
    cursor->mFollowOffsetY = offsetY;
}

ZukanIcon::~ZukanIcon() {
    TouchShadowObj *shadow = mObj.mShadowObj;
    if (shadow != 0) {
        delete shadow;
        mObj.mShadowObj = 0;
    }
}

void SetZukanIconAnim(ZukanIcon *icon, s32 animId) {
    s32 paletteOffset;
    TouchShadowObj *shadow;
    SetObjAnim(&icon->mObj, animId);
    SetObjAnim(icon->mObj.mShadowObj, animId);
    switch (animId) {
        case 0:
            paletteOffset = 5;
            break;
        case 1:
            paletteOffset = 3;
            break;
        case 2:
            paletteOffset = 4;
            break;
        case 3:
        case 6:
            paletteOffset = 2;
            break;
        case 4:
        case 7:
            paletteOffset = 1;
            break;
        case 5:
        case 8:
            paletteOffset = 0;
            break;
    }
    icon->mObj.mShadowObj->mPaletteOffset = paletteOffset;
    shadow = icon->mObj.mShadowObj;
    shadow->mOffsetX = 2;
    shadow->mOffsetY = 2;
}

void SetZukanIconParked(ZukanIcon *icon, s32 parked) {
    SetTouchObjParked(&icon->mObj, parked);
    SetObjParked(icon->mObj.mShadowObj, parked);
}

void SetZukanIconPosition(ZukanIcon *icon, s32 x, s32 y) {
    TouchShadowObj *shadow;
    SetObjPosition(&icon->mObj, x, y);
    GetObjAnim(icon->mObj.mShadowObj);
    SetObjPosition(icon->mObj.mShadowObj, x + 2, y + 2);
    shadow = icon->mObj.mShadowObj;
    shadow->mOffsetX = 2;
    shadow->mOffsetY = 2;
}

void SetZukanIconPriority(ZukanIcon *icon, u8 priority) {
    SetObjPriority(&icon->mObj, priority);
    if (icon->mObj.mFollowObj != 0) {
        SetObjPriority(icon->mObj.mFollowObj, priority);
    }
    if (icon->mObj.mShadowObj != 0) {
        if (priority == 3) {
            SetObjPriority(icon->mObj.mShadowObj, priority);
        } else {
            SetObjPriority(icon->mObj.mShadowObj, priority + 1);
        }
    }
}

void InitZukanIcon(ZukanIcon *icon, u8 *desc, s32 paletteCount) {
    SetObjDesc(&icon->mObj, desc, paletteCount, 1);
    CreateZukanIconShadow(icon);
    SetZukanIconPriority(icon, 1);
}

void CreateZukanIconShadow(ZukanIcon *icon) {
    s32 y;
    s32 x;
    TouchShadowObj *shadow;
    if (icon->mObj.mShadowObj == 0) {
        shadow = new TouchShadowObj(icon->mObj);
        icon->mObj.mShadowObj = shadow;
        y = GetObjY(&icon->mObj);
        x = GetObjX(&icon->mObj);
        SetObjPosition(icon->mObj.mShadowObj, x + 2, y + 2);
        SetObjPriority(icon->mObj.mShadowObj, 2);
    }
}

void PressZukanIcon(ZukanIcon *icon, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                    signed char returnFrameCount) {
    signed char paletteOffset;
    switch (GetObjAnim(&icon->mObj)) {
        case 0:
            paletteOffset = 6;
            break;
        case 1:
            paletteOffset = 4;
            break;
        case 2:
            paletteOffset = 4;
            break;
        case 3:
        case 6:
            paletteOffset = 3;
            break;
        case 4:
        case 7:
            paletteOffset = 2;
            break;
        case 5:
        case 8:
            paletteOffset = 1;
            break;
    }
    StartTouchObjPress(&icon->mObj, targetOffsetX, targetOffsetY, pushFrameCount, returnFrameCount, paletteOffset);
}

inline CursorObjBase::~CursorObjBase() {}

WhitePaletteCursorObj::~WhitePaletteCursorObj() {
    TouchShadowObj *shadow = mCursorObj.mShadowObj;
    if (shadow != 0) {
        delete shadow;
        mCursorObj.mShadowObj = 0;
    }
}

void SetCursorObjAnim(CursorObjBase *cursor, s32 animId) {
    SetObjAnim(cursor, animId);
    if (cursor->mShadowObj != 0) {
        SetObjAnim(cursor->mShadowObj, animId + 1);
    }
}

void SetCursorObjPosition(CursorObjBase *cursor, s32 x, s32 y) {
    SetObjPosition(cursor, x, y);
    if (cursor->mShadowObj != 0) {
        SetObjPosition(cursor->mShadowObj, x + 2, y + 2);
    }
}

static inline BOOL IsSubTextureObjFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void SetCursorObjPriority(CursorObjBase *cursor, u32 priority, s32 offsetShadowPriority) {
    SetObjPriority(cursor, priority);
    if (cursor->mShadowObj != 0) {
        if (offsetShadowPriority == 0 || priority == 3) {
            SetObjPriority(cursor->mShadowObj, priority);
        } else {
            SetObjPriority(cursor->mShadowObj, priority + 1);
        }
    }
}

void InitCursorObjWithWhitePalette(CursorObjBase *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY,
                                   s32 paletteCount, u8 upload, u8 hasShadow) {
    s32 i;
    InitCursorObj(cursor, desc, shadowOffsetX, shadowOffsetY, paletteCount, upload, hasShadow);
    for (i = 0; i < 16; i++) {
        OFFSET_PTR(u16, cursor, 0x84)[i] = 0x7fff;
    }
    DC_FlushRange(OFFSET_PTR(u16, cursor, 0x84), 32);
    if ((cursor->mDesc != 0 && (cursor->mFlags & OBJ_FLAG_SUB_SCREEN) != 0 ? 1 : 0) == 0) {
        QueueCallThreeArgs(gCallQueue, 0x37, (s32) OFFSET_PTR(u16, cursor, 0x84),
                           ((paletteCount - 1) << 5) + cursor->mPaletteVram->mEntry->mBlock->mStart, 32);
    } else {
        QueueCallThreeArgs(gCallQueue, 0x68, (s32) OFFSET_PTR(u16, cursor, 0x84),
                           ((paletteCount - 1) << 5) + cursor->mPaletteVram->mEntry->mBlock->mStart, 32);
    }
}

void InitCursorObj(CursorObjBase *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY, s32 paletteCount, u8 upload,
                   u8 hasShadow) {
    SetObjDesc(cursor, desc, paletteCount, upload);
    SetObjReverseParts(cursor, 1);
    if (hasShadow != 0) {
        CreateCursorObjShadow(cursor, shadowOffsetX, shadowOffsetY, -1);
    }
}

void SetCursorObjParked(CursorObjBase *cursor, s32 parked) {
    SetTouchObjParked(cursor, parked);
    if (cursor->mShadowObj != 0) {
        SetObjParked(cursor->mShadowObj, parked);
    }
}

void CreateCursorObjShadow(CursorObjBase *cursor, s32 shadowOffsetX, s32 shadowOffsetY, s32 animId) {
    s32 y;
    s32 x;
    TouchShadowObj *newShadow;
    TouchShadowObj *shadow;
    if (cursor->mShadowObj == 0) {
        newShadow = new TouchShadowObj(*cursor);
        cursor->mShadowObj = newShadow;
        y = GetObjY(cursor);
        x = GetObjX(cursor);
        SetObjPosition(cursor->mShadowObj, x + 2, y + 2);
        SetObjPriority(cursor->mShadowObj, 1);
        if (animId == -1) {
            SetObjAnim(cursor->mShadowObj, GetObjAnim(cursor) + 1);
        } else {
            SetObjAnim(cursor->mShadowObj, animId);
        }
        shadow = cursor->mShadowObj;
        shadow->mOffsetX = shadowOffsetX;
        shadow->mOffsetY = shadowOffsetY;
        cursor->mShadowObj->mPaletteOffset = 0;
    }
}

void PressCursorObj(CursorObjBase *cursor, s32 targetOffsetX, s32 targetOffsetY, signed char paletteOffset,
                    signed char restorePaletteOffset, u8 holdsPress) {
    StartTouchObjPressEx(cursor, targetOffsetX, targetOffsetY, 10, 5, paletteOffset, restorePaletteOffset, holdsPress);
}

void SetCursorObjPressHold(CursorObjBase *cursor, u8 holdsPress) {
    SetTouchObjPressHold(cursor, holdsPress);
}

void SetCursorObjPaletteOffset(CursorObjBase *cursor, s32 paletteOffset) {
    cursor->mPaletteOffset = paletteOffset;
}

void ClearCursorObjRestorePaletteOffset(CursorObjBase *cursor) {
    ClearTouchObjRestorePaletteOffset(cursor);
}

void LoadSubTextureObjEntry(SubTextureObj *obj, const char *path, const char *entryName, s32 paletteCount) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    obj->mLoaded = 1;
    InitAndOpenFile(&file, path);
    if (GetFileDataSize(&file) <= obj->mFileBufferSize) {
        ReadFileData(&file, obj->mFileBuffer, 0);
        DC_FlushRange(obj->mFileBuffer, GetFileDataSize(&file));
        LoadDataFileData(&data, obj->mFileBuffer, GetFileDataSize(&file));
        obj->mLoadedDesc = FindDataFileEntry(&data, entryName);
    }
    SetObjDesc(obj, obj->mLoadedDesc, paletteCount, 1);
    if (IsSubTextureObjFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void LoadSubTextureObj(SubTextureObj *obj, const char *path, s32 paletteCount) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    obj->mLoaded = 1;
    InitAndOpenFile(&file, path);
    if (GetFileDataSize(&file) <= obj->mFileBufferSize) {
        ReadFileData(&file, obj->mFileBuffer, 0);
        DC_FlushRange(obj->mFileBuffer, GetFileDataSize(&file));
        LoadDataFileData(&data, obj->mFileBuffer, GetFileDataSize(&file));
        obj->mLoadedDesc = GetDataFileEntry(&data, 0);
    }
    SetObjDesc(obj, obj->mLoadedDesc, paletteCount, 1);
    if (IsSubTextureObjFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void SetSubTextureObjDesc(SubTextureObj *obj, s32 paletteCount) {
    obj->mLoaded = 1;
    SetObjDesc(obj, obj->mLoadedDesc, paletteCount, 1);
}

void SubTextureObj::AnimateObj() {
    if (IsObjParked(this) == 0) {
        AdvanceObjAnim(this);
    }
}

void ReleaseSubTextureObj(SubTextureObj *obj) {
    FreeObjCharsVram(obj);
    FreeObjPaletteVram(obj);
    obj->mLoaded = 0;
}

static inline u32 GetScrollBarBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsScrollBarFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void UpdateScrollBar(ScrollBarBase *scrollBar, s32 touchX, s32 touchY) {
    s32 input;
    s32 draggedScroll;
    if (scrollBar->mEnabled != 0) {
        if (scrollBar->mKnobGrabbed != 0) {
            if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
                scrollBar->mKnobGrabbed = 0;
            }
            scrollBar->UpdateParts(0, touchY);
        } else {
            input = scrollBar->GetInput(touchX, touchY);
            switch (input) {
                case 0:
                    scrollBar->mKnobGrabbed = 1;
                    scrollBar->UpdateParts(input, touchY);
                    break;
                case 1:
                    if (MoveScrollBarUp(scrollBar, 1) != 0) {
                        scrollBar->UpdateParts(input, touchY);
                        scrollBar->mFgm.Play(34);
                    }
                    break;
                case 2:
                    if (MoveScrollBarDown(scrollBar, 1) != 0) {
                        scrollBar->UpdateParts(input, touchY);
                        scrollBar->mFgm.Play(34);
                    }
                    break;
                case 3:
                    if (MoveScrollBarUp(scrollBar, scrollBar->mPageRows) != 0) {
                        scrollBar->UpdateParts(input, touchY);
                        scrollBar->mFgm.Play(34);
                    }
                    break;
                case 4:
                    if (MoveScrollBarDown(scrollBar, scrollBar->mPageRows) != 0) {
                        scrollBar->UpdateParts(input, touchY);
                        scrollBar->mFgm.Play(34);
                    }
                    break;
            }
            draggedScroll = scrollBar->GetDraggedScroll(touchX, touchY);
            if (draggedScroll != -1) {
                if (scrollBar->mDragDirection == 0) {
                    if (draggedScroll > scrollBar->mScroll) {
                        MoveScrollBarDown(scrollBar, 1);
                        scrollBar->mFgm.Play(37);
                        scrollBar->mDragDirection = 2;
                    } else if (draggedScroll < scrollBar->mScroll) {
                        MoveScrollBarUp(scrollBar, 1);
                        scrollBar->mFgm.Play(37);
                        scrollBar->mDragDirection = 1;
                    }
                } else if (scrollBar->mDragDirection == 2) {
                    if (draggedScroll > scrollBar->mScroll) {
                        MoveScrollBarDown(scrollBar, 1);
                        scrollBar->mFgm.Play(37);
                    }
                } else if (scrollBar->mDragDirection == 1) {
                    if (draggedScroll < scrollBar->mScroll) {
                        MoveScrollBarUp(scrollBar, 1);
                        scrollBar->mFgm.Play(37);
                    }
                }
            }
        }
        if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
            scrollBar->mDragDirection = 0;
        }
    }
}

void SetupScrollBar(ScrollBarBase *scrollBar, u8 scrollMax, u8 scroll) {
    scrollBar->mScrollMax = scrollMax;
    scrollBar->mScroll = scroll;
    scrollBar->RefreshKnob();
    scrollBar->SetParked(0);
}

s32 MoveScrollBarDown(ScrollBarBase *scrollBar, s32 rows) {
    if (scrollBar->mScroll < scrollBar->mScrollMax) {
        scrollBar->mScroll = scrollBar->mScroll + rows;
        if (scrollBar->mScroll > scrollBar->mScrollMax) {
            scrollBar->mScroll = scrollBar->mScrollMax;
        }
        scrollBar->RefreshKnob();
        return 1;
    }
    return 0;
}

s32 MoveScrollBarUp(ScrollBarBase *scrollBar, s32 rows) {
    if (scrollBar->mScroll > 0) {
        scrollBar->mScroll = scrollBar->mScroll - rows;
        if (scrollBar->mScroll < 0) {
            scrollBar->mScroll = 0;
        }
        scrollBar->RefreshKnob();
        return 1;
    }
    return 0;
}

u8 ComputeScrollFromTouch(ScrollBarBase *scrollBar, u32 touchY, s32 top, s32 bottom) {
    s32 scrollMax;
    s32 scroll;
    if (touchY <= top) {
        return 0;
    }
    if (touchY >= bottom) {
        return scrollBar->mScrollMax;
    }
    scrollMax = scrollBar->mScrollMax;
    if (scrollMax != 0) {
        scroll = (s32) ((float) scrollMax * ((float) (touchY - top) / (float) (bottom - top)));
        if (scrollMax >= scroll) {
            return scroll;
        }
        return scrollMax;
    }
    return 0;
}

void ScrollBarBase::ArrowObj::UpdateObj() {
    TouchObj::UpdateObj();
    if (mPressTimer == 0) {
        SetObjAnim(this, mRestAnimId);
    }
}

void SetScrollArrowRestAnim(ScrollBarBase::ArrowObj *arrow, s32 animId) {
    arrow->mRestAnimId = animId;
    SetObjAnim(arrow, arrow->mRestAnimId);
}

void PressScrollArrow(ScrollBarBase::ArrowObj *arrow, s32 animId, s32 targetOffsetX, s32 targetOffsetY) {
    SetObjAnim(arrow, animId);
    StartTouchObjPress(arrow, targetOffsetX, targetOffsetY, 10, 5, 0);
}

ScrollBarCtrl::ScrollBarCtrl(s32 pageRows) : ScrollBarBase(pageRows) {
    s32 i;
    mFile = 0;
    mStandObjDesc = 0;
    mX = 236;
    for (i = 0; i < 3; i++) {
        mArrows[i] = 0;
    }
}

ScrollBarCtrl::~ScrollBarCtrl() {
    s32 i;
    for (i = 2; i >= 0; i--) {
        if (mArrows[i] != 0) {
            delete mArrows[i];
        }
    }
    if (mFile != 0) {
        FreeBlock(mFile);
    }
}

void ScrollBarCtrl::UpdateParts(s32 input, s32 touchY) {
    switch (input) {
        case 0:
            if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
                SetScrollArrowRestAnim(mArrows[0], 4);
            } else {
                mScroll = ComputeScrollFromTouch(this, touchY, 73, 150);
                if (mScrollMax != 0) {
                    if ((u32) touchY < 73) {
                        SetObjPosition(mArrows[0], mX, 73);
                    } else if ((u32) touchY > 150) {
                        SetObjPosition(mArrows[0], mX, 150);
                    } else {
                        SetObjPosition(mArrows[0], mX, touchY);
                    }
                }
                SetScrollArrowRestAnim(mArrows[0], 5);
            }
            break;
        case 1:
            PressScrollArrow(mArrows[1], 1, 0, 0);
            break;
        case 2:
            PressScrollArrow(mArrows[2], 3, 0, 0);
            break;
    }
}

void ScrollBarCtrl::InitArrows() {
    DataFile data;
    CompressibleFile file;
    ScrollBarBase::ArrowObj *arrow;
    ClearDataFile(&data);
    InitFile(&file);
    if (mFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_record3.dat");
        mFile = AllocBlock(GetScrollBarBufferSize(&file, 1));
        ReadFileData(&file, mFile, 0);
        DC_FlushRange(mFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mFile, GetFileDataSize(&file));
        mStandObjDesc = FindDataFileEntry(&data, "standObjDesc");
    }
    if (mArrows[0] == 0) {
        arrow = new ScrollBarBase::ArrowObj(0);
        mArrows[0] = arrow;
        SetObjDesc(mArrows[0], mStandObjDesc, 3, 1);
        SetScrollArrowRestAnim(mArrows[0], 4);
        SetObjPosition(mArrows[0], mX, 73);
        SetTouchObjArea(mArrows[0], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
        mArrows[0]->mTouchEnabled = 1;
        SetTouchObjParked(mArrows[0], 1);
        SetObjPriority(mArrows[0], 0);
    }
    if (mArrows[1] == 0) {
        arrow = new ScrollBarBase::ArrowObj(*mArrows[0]);
        mArrows[1] = arrow;
        SetScrollArrowRestAnim(mArrows[1], 0);
        SetObjPosition(mArrows[1], mX, 53);
        SetTouchObjArea(mArrows[1], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (mArrows[2] == 0) {
        arrow = new ScrollBarBase::ArrowObj(*mArrows[0]);
        mArrows[2] = arrow;
        SetScrollArrowRestAnim(mArrows[2], 2);
        SetObjPosition(mArrows[2], mX, 171);
        SetTouchObjArea(mArrows[2], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (IsScrollBarFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void ScrollBarCtrl::SetParked(s32 parked) {
    SetTouchObjParked(mArrows[0], parked);
    SetTouchObjParked(mArrows[1], parked);
    SetTouchObjParked(mArrows[2], parked);
    mEnabled = parked == 0 ? 1 : 0;
}

void ScrollBarCtrl::RefreshKnob() {
    SetObjPosition(mArrows[0], mX, mScroll * 77 / mScrollMax + 73);
}

s32 ScrollBarCtrl::GetInput(s32 touchX, s32 touchY) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        if (IsPointInTouchArea(mArrows[0], touchX, touchY) != 0) {
            return 0;
        }
    }
    if ((mArrowHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mArrowHeld != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (IsPointInTouchArea(mArrows[i], touchX, touchY) != 0) {
                mArrowHeld = 1;
                return i;
            }
        }
        mArrowHeld = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mArrowHeld = 0;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x40) != 0) {
        return 1;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x80) != 0) {
        return 2;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x20) != 0) {
        return 3;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x10) != 0) {
        return 4;
    }
    return -1;
}

static inline u32 GetDictionaryScrollBarBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsDictionaryScrollBarFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

s32 ScrollBarCtrl::GetDraggedScroll(u32 touchX, u32 touchY) {
    if ((mBarHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mBarHeld != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        if (touchY >= 65 && touchY <= 158 && touchX >= mX - 12 && touchX <= mX + 12) {
            mBarHeld = 1;
            return ComputeScrollFromTouch(this, touchY, 65, 158);
        }
        mBarHeld = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mBarHeld = 0;
    }
    return -1;
}

DictionaryScrollBarCtrl::DictionaryScrollBarCtrl(s32 pageRows) : ScrollBarBase(pageRows) {
    s32 i;
    mFile = 0;
    mStandObjDesc = 0;
    mX = 236;
    for (i = 0; i < 3; i++) {
        mArrows[i] = 0;
    }
}

DictionaryScrollBarCtrl::~DictionaryScrollBarCtrl() {
    s32 i;
    for (i = 2; i >= 0; i--) {
        if (mArrows[i] != 0) {
            delete mArrows[i];
        }
    }
    if (mFile != 0) {
        FreeBlock(mFile);
    }
}

void DictionaryScrollBarCtrl::UpdateParts(s32 input, s32 touchY) {
    switch (input) {
        case 0:
            mScroll = ComputeScrollFromTouch(this, touchY, 65, 152);
            if (mScrollMax != 0) {
                if ((u32) touchY < 65) {
                    SetObjPosition(mArrows[0], mX, 65);
                } else if ((u32) touchY > 152) {
                    SetObjPosition(mArrows[0], mX, 152);
                } else {
                    SetObjPosition(mArrows[0], mX, touchY);
                }
            }
            break;
        case 1:
            PressScrollArrow(mArrows[1], 3, 0, -2);
            break;
        case 2:
            PressScrollArrow(mArrows[2], 4, 0, 2);
            break;
    }
}

void DictionaryScrollBarCtrl::InitArrows() {
    DataFile data;
    CompressibleFile file;
    ScrollBarBase::ArrowObj *arrow;
    ClearDataFile(&data);
    InitFile(&file);
    if (mFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict3.dat");
        mFile = AllocBlock(GetDictionaryScrollBarBufferSize(&file, 1));
        ReadFileData(&file, mFile, 0);
        DC_FlushRange(mFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mFile, GetFileDataSize(&file));
        mStandObjDesc = FindDataFileEntry(&data, "standObjDesc");
    }
    if (mArrows[0] == 0) {
        arrow = new ScrollBarBase::ArrowObj(0);
        mArrows[0] = arrow;
        SetObjDesc(mArrows[0], mStandObjDesc, 2, 1);
        SetScrollArrowRestAnim(mArrows[0], 0);
        SetObjPosition(mArrows[0], mX, 65);
        SetTouchObjArea(mArrows[0], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
        mArrows[0]->mTouchEnabled = 1;
        SetTouchObjParked(mArrows[0], 1);
        SetObjPriority(mArrows[0], 0);
    }
    if (mArrows[1] == 0) {
        arrow = new ScrollBarBase::ArrowObj(*mArrows[0]);
        mArrows[1] = arrow;
        SetScrollArrowRestAnim(mArrows[1], 1);
        SetObjPosition(mArrows[1], mX, 46);
        SetTouchObjArea(mArrows[1], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (mArrows[2] == 0) {
        arrow = new ScrollBarBase::ArrowObj(*mArrows[0]);
        mArrows[2] = arrow;
        SetScrollArrowRestAnim(mArrows[2], 2);
        SetObjPosition(mArrows[2], mX, 171);
        SetTouchObjArea(mArrows[2], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (IsDictionaryScrollBarFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void DictionaryScrollBarCtrl::SetParked(s32 parked) {
    SetTouchObjParked(mArrows[0], parked);
    SetTouchObjParked(mArrows[1], parked);
    SetTouchObjParked(mArrows[2], parked);
    mEnabled = parked == 0 ? 1 : 0;
}

void DictionaryScrollBarCtrl::RefreshKnob() {
    SetObjPosition(mArrows[0], mX, mScroll * 87 / mScrollMax + 65);
}

s32 DictionaryScrollBarCtrl::GetInput(s32 touchX, s32 touchY) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        if (IsPointInTouchArea(mArrows[0], touchX, touchY) != 0) {
            return 0;
        }
    }
    if ((mArrowHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mArrowHeld != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (IsPointInTouchArea(mArrows[i], touchX, touchY) != 0) {
                mArrowHeld = 1;
                return i;
            }
        }
        mArrowHeld = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mArrowHeld = 0;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x40) != 0) {
        return 1;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x80) != 0) {
        return 2;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x20) != 0) {
        return 3;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x10) != 0) {
        return 4;
    }
    return -1;
}

s32 DictionaryScrollBarCtrl::GetDraggedScroll(u32 touchX, u32 touchY) {
    if ((mBarHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mBarHeld != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        if (touchY >= 57 && touchY <= 160 && touchX >= mX - 12 && touchX <= mX + 12) {
            mBarHeld = 1;
            return ComputeScrollFromTouch(this, touchY, 57, 160);
        }
        mBarHeld = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mBarHeld = 0;
    }
    return -1;
}

MenuCompeTimer::MenuCompeTimer() : mHeap(0xf80) {
    s32 i;
    mFile = 0;
    mShowMode = -1;
    mState = 0;
    mOffsetX = 0;
    mOffsetY = 0;
    for (i = 0; i < 7; i++) {
        mDigitObjs[i] = 0;
    }
}

MenuCompeTimer::~MenuCompeTimer() {
    DeleteMenuCompeTimerObjs(this);
    if (mFile != 0) {
        FreeBlock(mFile);
    }
}

void SetMenuCompeTimerDigits(MenuCompeTimer *timer, s32 frames) {
    s32 subFrames;
    s32 hundredths;
    s32 seconds;
    Obj *minuteObj = timer->mDigitObjs[0];
    if (minuteObj != 0) {
        subFrames = frames % 60;
        hundredths = subFrames * 100 / 60;
        frames = frames - subFrames;
        seconds = frames % 3600 / 60;
        SetObjAnim(minuteObj, frames / 3600);
        SetObjAnim(timer->mDigitObjs[1], 11);
        SetObjAnim(timer->mDigitObjs[2], seconds / 10);
        SetObjAnim(timer->mDigitObjs[3], seconds % 10);
        SetObjAnim(timer->mDigitObjs[4], 10);
        SetObjAnim(timer->mDigitObjs[5], hundredths / 10);
        SetObjAnim(timer->mDigitObjs[6], hundredths % 10);
    }
}

void MenuCompeTimer::UpdateTimer() {
    if (mDigitObjs[0] != 0) {
        SetMenuCompeTimerDigits(this, gModeMgr->GetCompeTimer(0));
        switch (mState) {
            case 0:
                mOffsetY = 0;
                mOffsetX = mOffsetY;
                break;
            case 1:
                if (mOffsetY > 0) {
                    mOffsetY = mOffsetY - 3;
                    mOffsetX = mOffsetX - 3;
                } else {
                    mOffsetY = 0;
                    mOffsetX = 0;
                    mState = 0;
                }
                break;
            case 2:
                break;
            case 3:
                if (mOffsetY < 30) {
                    mOffsetY = mOffsetY + 3;
                    mOffsetX = mOffsetX + 3;
                } else {
                    mOffsetY = 30;
                    mOffsetX = 30;
                    mState = 2;
                }
                break;
        }
        PlaceMenuCompeTimerObjs(this);
    }
}

void LoadMenuCompeTimer(MenuCompeTimer *timer) {
    HSN::HeapExpBase *heaps[3];
    DataFile data;
    CompressibleFile file;
    heaps[1] = &timer->mHeap;
    heaps[0] = ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[1]);
    if (timer->mFile == 0) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "menu/icon_capcompe.dat");
        timer->mFile = AllocBlock(GetDictionaryScrollBarBufferSize(&file, 1));
        ReadFileData(&file, timer->mFile, 0);
        DC_FlushRange(timer->mFile, GetFileDataSize(&file));
        LoadDataFileData(&data, timer->mFile, GetFileDataSize(&file));
        timer->mStandObjDesc = FindDataFileEntry(&data, "standObjDesc");
        if (IsDictionaryScrollBarFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
    heaps[2] = heaps[0];
    ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[2]);
}

void CreateMenuCompeTimerObjs(MenuCompeTimer *timer, s32 showMode) {
    HSN::HeapExpBase *heaps[3];
    s32 i;
    timer->mShowMode = showMode;
    heaps[1] = &timer->mHeap;
    heaps[0] = ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[1]);
    if (timer->mDigitObjs[0] == 0) {
        timer->mDigitObjs[0] = new Obj(0);
        SetObjDesc(timer->mDigitObjs[0], timer->mStandObjDesc, 1, 1);
        SetObjPriority(timer->mDigitObjs[0], 2);
        SetObjParked(timer->mDigitObjs[0], 0);
        for (i = 1; i < 7; i++) {
            timer->mDigitObjs[i] = new Obj(*timer->mDigitObjs[0]);
        }
    }
    SetMenuCompeTimerDigits(timer, gModeMgr->GetCompeTimer(0));
    PlaceMenuCompeTimerObjs(timer);
    heaps[2] = heaps[0];
    ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[2]);
}

void DeleteMenuCompeTimerObjs(MenuCompeTimer *timer) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (timer->mDigitObjs[i] != 0) {
            SetObjParked(timer->mDigitObjs[i], 1);
            delete timer->mDigitObjs[i];
            timer->mDigitObjs[i] = 0;
        }
    }
    timer->mShowMode = -1;
}

void PlaceMenuCompeTimerObjs(MenuCompeTimer *timer) {
    s32 i;
    for (i = 0; i < 7; i++) {
        SetObjPosition(timer->mDigitObjs[i], timer->mOffsetX + (i * 16 + 140), timer->mOffsetY + 164);
    }
}

void ClearMenuParams(MenuParams *params) {
    params->mMapId = 0;
    params->mIconOriginX = 0;
    params->mIconOriginY = 0;
    params->mTitleIconX = 0;
    params->mTitleIconY = 0;
    params->mNoInKind = 0;
    params->mSpecies = 0;
    params->mCaptureSpeciesNo = 0;
    params->mCaptureCharacterId = 0;
    params->mTrialIndex = 0;
    params->mFadeInMainScreen = 0;
    params->mFadeInSubScreen = 0;
    params->mDetailsHidden = 0;
    params->mPokeIconOnly = 0;
    params->mCloseRequested = 0;
}

void FadeOutMenuScreens(MenuBase *menu, int fadeMain, int fadeSub, int frames, int skipsFadeOut) {
    menu->mParams.mFadeInMainScreen = fadeMain;
    menu->mParams.mFadeInSubScreen = fadeSub;
    menu->mSkipsFadeOut = skipsFadeOut;
    menu->mFadeFrameCount = frames;
    if (menu->mSkipsFadeOut == 0) {
        if (menu->mParams.mFadeInMainScreen != 0) {
            StartMainFadeToBlack(menu, frames);
        }
        if (menu->mParams.mFadeInSubScreen != 0) {
            StartSubFadeToBlack(menu, frames);
        }
    }
}

void FadeInMenuScreens(MenuBase *menu, int frames) {
    if (menu->mParams.mFadeInMainScreen != 0) {
        FadeInMainScreen(menu, frames);
    }
    if (menu->mParams.mFadeInSubScreen != 0) {
        FadeInSubScreen(menu, frames);
    }
}

s32 LookupWazaKindAnim(void *menu, s32 wazaKind) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (wazaKind == gWazaKindAnims[i].mWazaKind) {
            return gWazaKindAnims[i].mAnimId;
        }
    }
    return -1;
}

s32 AppendPokemonLimitCount(void *menu, s32 pos, u16 *text) {
    return AppendNumberAt(pos, text, CountPokemonTowardLimit(gGameData->mParties), 2, 0, 0);
}

s32 CountMenuPartyPokemon() {
    Party *party = gGameData->mParties;
    s32 count;
    s32 memberCount;
    s32 i;
    if (GetPlayerCharacter(party) == 0) {
        return 0;
    }
    count = 0;
    party = gGameData->mParties;
    memberCount = party->mMemberCount;
    i = count;
    if (memberCount > 0) {
        for (; i < memberCount; i++) {
            if (party->mMembers[i].mKind == 1) {
                count++;
            }
        }
    }
    if (FindExtraPokemonIndex(party) != -1) {
        count--;
    }
    return count;
}

s32 CountMenuPartyExceptPartner(void *menu) {
    s32 count = CountMenuPartyPokemon();
    if (FindPartnerIndex(gGameData->mParties) != -1) {
        count--;
    }
    return count;
}

s32 GetMenuPartyLimit() {
    s32 limit;
    if (GetPlayerCharacter(gGameData->mParties) == 0) {
        return 0;
    }
    limit = GetPokemonMemberLimit(gGameData->mParties);
    if (FindExtraPokemonIndex(gGameData->mParties) != -1) {
        limit--;
    }
    return limit;
}

s32 GetMenuLimitExceptPartner(void *menu) {
    s32 limit = GetMenuPartyLimit();
    if (FindPartnerIndex(gGameData->mParties) != -1) {
        limit--;
    }
    return limit;
}

void ChangeSelectedMember(MenuBase *menu, s32 moveKind) {
    s32 memberCount = gGameData->mParties[0].mMemberCount;
    s32 i;
    u16 prevIndex;
    Party *party;
    switch (moveKind) {
        case 0:
            menu->mMemberIndex = 0;
            for (i = 0; i < memberCount; i++) {
                if (gGameData->mParties[0].mMembers[menu->mMemberIndex].mKind == 1) {
                    return;
                }
                prevIndex = *(const u16 *) &menu->mMemberIndex;
                menu->mMemberIndex = prevIndex + 1;
                if (menu->mMemberIndex > memberCount) {
                    menu->mMemberIndex = 0;
                }
            }

            break;

        case 1:
            menu->mMemberIndex = menu->mMemberIndex + 1;
            if (menu->mMemberIndex >= memberCount) {
                menu->mMemberIndex = 0;
            }
            for (i = 0; i < memberCount; i++) {
                party = &gGameData->mParties[0];
                if (party->mMembers[menu->mMemberIndex].mKind == 1) {
                    return;
                }
                ++menu->mMemberIndex;
                if (menu->mMemberIndex >= memberCount) {
                    menu->mMemberIndex = 0;
                }
            }

            break;

        case 2:
            switch (*(const u16 *) &menu->mMemberIndex) {
                default:
                    menu->mMemberIndex = menu->mMemberIndex - 1;
                    break;

                case 0:
                    menu->mMemberIndex = (u8) (memberCount - 1);
                    break;
            }

            for (i = 0; i < memberCount; i++) {
                u16 memberIndex = menu->mMemberIndex;
                if (gGameData->mParties[0].mMembers[memberIndex].mKind == 1) {
                    return;
                }
                if (memberIndex != 0) {
                    menu->mMemberIndex -= 1;
                } else {
                    menu->mMemberIndex = (u8) (memberCount - 1);
                }
            }

            break;
    }
}

MenuMiniMapFirst::MenuMiniMapFirst(const MenuParams &a)
    : MenuBase(a), mFile(0), mUnk_0848(0), mMenuIcons(0, 2), mChoice(-1), mCloseRequested(0) {}

static inline u32 GetMiniMapBaseBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsMiniMapBaseFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

MenuMiniMapFirst::~MenuMiniMapFirst() {
    if (mFile != 0) {
        FreeBlock(mFile);
    }
}

s32 MenuMiniMapFirst::UpdateMenu() {
    s32 r;
    UpdateMenuIcons(&mMenuIcons);
    if (mCloseRequested == 0) {
        r = GetMiniMapFirstIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        switch (r) {
            case 14:
                mChoice = 0;
                mMenuFgm.Play(36);
                CloseMenuIcons(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mChoice = 1;
                mMenuFgm.Play(37);
                CloseMenuIcons(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    }
    return 1;
}

void MenuMiniMapFirst::StartMenuClose() {
    mParams.mFadeInSubScreen = 1;
    mCloseRequested = 1;
}

s32 MenuMiniMapFirst::IsMenuCloseDone() {
    return mCloseRequested;
}

s32 MenuMiniMapFirst::GetMenuPick(s32 x, s32 y) {
    u8 iconKind = GetTouchedMenuIcon(&mMenuIcons, x, y);
    if (iconKind == 0) {
        return -1;
    }
    return iconKind;
}

s32 GetMiniMapFirstIconInput(MenuMiniMapFirst *menu, s32 x, s32 y) {
    if (IsAnyMenuIconOpen(&menu->mMenuIcons) != 0) {
        u8 icon;
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = GetTouchedMenuIcon(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (menu->mMenuIcons.mOpenTimer == 0) {
                if ((GetPressedKeys(&gInputMgr->mInput) & 1) != 0) {
                    return 14;
                }
                if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return -1;
}

void MenuMiniMapFirst::OpenMenuIconSet(s32 setIndex) {
    if (setIndex == 15) {
        OpenMenuIcons(&mMenuIcons, setIndex, 128, 96, 30, 0);
    } else {
        OpenMenuIcons(&mMenuIcons, setIndex, 128, 96, 0, 0);
    }
    mChoice = -1;
}

MenuMiniMapBase::MenuMiniMapBase(const MenuParams &params)
    : MenuBase(params), mUnk_57a8(0), mRadarMesFile(0), mRadarFile(0), mRadarGridFile(0), mUnk_57b8(0), mRadarMesBg(0),
      mRadarBg(0), mRadarGridBg(0), mMenuIcons(0, 4), mChoice(-1), mPendingChoice(-1), mShownPokemonCount(0),
      mShownPokemonLimit(0), mState(0), mFirstDrawPending(1) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_radarmes.dat");
    mRadarMesFile = AllocBlock(GetMiniMapBaseBufferSize(&file, 1));
    ReadFileData(&file, mRadarMesFile, 0);
    DC_FlushRange(mRadarMesFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mRadarMesFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_radarmesDesc");
    SetBgScreenEntryCount(&mRadarMesBg, 0x400);
    SetBgScreenMap(&mRadarMesBg, mRadarMesScreenMap);
    InitBg(&mRadarMesBg, 4, 0x4000, 32, 0x400);
    SetupBg(&mRadarMesBg, bgDesc, 4, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_radar.dat");
    mRadarFile = AllocBlock(GetMiniMapBaseBufferSize(&file, 1));
    ReadFileData(&file, mRadarFile, 0);
    DC_FlushRange(mRadarFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mRadarFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_radarDesc");
    SetBgScreenEntryCount(&mRadarBg, 0x800);
    SetBgScreenMap(&mRadarBg, mRadarScreenMap);
    InitBg(&mRadarBg, 5, 0x3000, 0x60, 0x800);
    SetupBg(&mRadarBg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_radar1x1.dat");
    u32 maxSize = GetFileDataSize(&file);
    OpenCompressibleFile(&file, "menubg/menu_radar2x2.dat");
    if (maxSize < GetFileDataSize(&file)) {
        maxSize = GetFileDataSize(&file);
    }
    mRadarGridFile = AllocBlock(((maxSize >> 2) + 1) << 2);
    ReadFileData(&file, mRadarGridFile, 0);
    DC_FlushRange(mRadarGridFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mRadarGridFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_radar2x2Desc");
    SetBgScreenEntryCount(&mRadarGridBg, 0x400);
    SetBgScreenMap(&mRadarGridBg, mRadarGridScreenMap);
    InitBg(&mRadarGridBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mRadarGridBg, bgDesc, 6, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    SetSubVisiblePlanes(this, 23);
    mWazaIconFile = 0;
    mMapIconFile = 0;
    {
        s32 i;
        for (i = 0; i < 21; i++) {
            mWazaIconObjs[i] = 0;
        }
        for (i = 0; i < 30; i++) {
            mMapIconObjs[i] = 0;
        }
    }
    LoadMiniMapWazaIcons(this);
    LoadMiniMapIcons(this);
    *OFFSET_PTR(s32, this, 0x28) = 0;
    *OFFSET_PTR(s32, this, 0x2c) = 0;
    if (mParams.mReturnMenuId == 29) {
        mState = 1;
    }
    UpdateMiniMap(this);
    CloseLineScrollSplit(gLineScrollMgr, 16);
    FadeInMenuScreens(this, 10);
    if (IsMiniMapBaseFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

MenuMiniMapBase::~MenuMiniMapBase() {
    s32 i;
    if (mUnk_57a8 != 0) {
        FreeBlock(mUnk_57a8);
    }
    if (mRadarMesFile != 0) {
        FreeBlock(mRadarMesFile);
    }
    if (mRadarFile != 0) {
        FreeBlock(mRadarFile);
    }
    if (mRadarGridFile != 0) {
        FreeBlock(mRadarGridFile);
    }
    for (i = 0; i < 21; i++) {
        if (mWazaIconObjs[i] != 0) {
            delete mWazaIconObjs[i];
            mWazaIconObjs[i] = 0;
        }
    }
    for (i = 0; i < 30; i++) {
        if (mMapIconObjs[i] != 0) {
            delete mMapIconObjs[i];
            mMapIconObjs[i] = 0;
        }
    }
    if (mWazaIconFile != 0) {
        FreeBlock(mWazaIconFile);
    }
    if (mMapIconFile != 0) {
        FreeBlock(mMapIconFile);
    }
    QueueCallTwoArgs(gCallQueue, 129, 0, 0);
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
        MessageWindow *window = mMessageWindow;
        if (window != 0) {
            window->~MessageWindow();
            ::operator delete(window);
        }
    }
}

static inline BOOL IsMiniMapFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetMiniMapBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

s32 MenuMiniMapBase::UpdateMenu() {
    s32 menuPick;
    UpdateMenuIcons(&mMenuIcons);
    if (mFirstDrawPending != 0) {
        PrintList(1);
        PrintSummary();
        mFirstDrawPending = 0;
    } else {
        UpdateMiniMap(this);
        if (PrintList(0) != 0) {
            PrintSummary();
        }
        UpdateRadarAnim();
        switch (mState) {
            case 0:
                menuPick = GetMiniMapIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (menuPick) {
                    case 14:
                        mChoice = 0;
                        mMenuFgm.Play(36);
                        CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mChoice = 1;
                        mMenuFgm.Play(37);
                        CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                        break;
                }
                break;
            case 1:
                if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                    mState = 2;
                    OpenMenuIconSet(29);
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                        MessageWindow *window = mMessageWindow;
                        if (window != 0) {
                            window->~MessageWindow();
                            ::operator delete(window);
                        }
                    }
                }
                break;
            case 2:
                if (IsMenuChoiceOpen() != 0) {
                    menuPick = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    if (menuPick != -1) {
                        if (menuPick == 32) {
                            mChoice = 1;
                            mMenuFgm.Play(30);
                            CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                            mPendingChoice = 1;
                            mState = 5;
                        } else {
                            switch (menuPick) {
                                case 28:
                                    mPendingChoice = 2;
                                    break;
                                case 29:
                                    mPendingChoice = 3;
                                    break;
                                case 30:
                                    mPendingChoice = 4;
                                    break;
                                case 31:
                                    mPendingChoice = 5;
                                    break;
                            }
                            mMenuFgm.Play(36);
                            CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                            mState = 5;
                        }
                    }
                }
                break;
            case 5:
                if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                    if (IsHpGaugeParked(&gMenuMgr->mHpGauge) != 0) {
                        ShowMenuHpGauge(gMenuMgr);
                    }
                    mChoice = mPendingChoice;
                    mState = 0;
                }
                break;
            case 6:
                if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                    MessageWindow *window = mMessageWindow;
                    if (window != 0) {
                        window->~MessageWindow();
                        ::operator delete(window);
                    }
                }
                if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                    if (IsHpGaugeParked(&gMenuMgr->mHpGauge) != 0) {
                        ShowMenuHpGauge(gMenuMgr);
                    }
                }
                break;
        }
    }
    return 2;
}

void MenuMiniMapBase::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
    OpenLineScrollSplit(gLineScrollMgr, 16);
    mParams.mTitleIconX = 24;
    mParams.mTitleIconY = -32;
    NopMiniMapClose();
}

s32 MenuMiniMapBase::IsMenuCloseDone() {
    return IsSubScreenFadedOut(this);
}

void UpdateMiniMap(MenuMiniMapBase *menu) {
    MiniMapIcon entries[74];
    Vec3 centerCopy;
    Vec3 *pos;
    Map *map;
    s32 animId;
    Obj **objSlot;
    s32 iconKind;
    Pokemon *pokemon;
    Yakumono *yakumono;
    s32 playerMapX;
    s32 playerMapZ;
    s32 entryCount;
    s32 posZ;
    s32 i;
    s32 objIndex;
    s32 collEntryCount;
    s32 x;
    s32 y;
    s32 minX;
    s32 maxX;
    s32 minY;
    s32 maxY;
    Vec3 playerPos = *GetPlayerCharacter(gGameData->mParties)->GetPosition();
    Vec3 entryCenter;
    playerMapX = (u32) playerPos.x << 7 >> 16;
    playerMapZ = (u32) playerPos.z << 7 >> 16;
    QueueCallTwoArgs(gCallQueue, 129, (u16) (playerMapX >> 2 & 255), (u16) (playerMapZ >> 2 & 255));
    if (menu->mMapIconFile != 0) {
        SetObjAnim(menu->mMapIconObjs[0],
                   ((0x388c - GetPlayerCharacter(gGameData->mParties)->GetHeading()) / 0xc91 & 7) + 5);
        SetObjParked(menu->mMapIconObjs[0], IsCharacterShownOnMap(GetPlayerCharacter(gGameData->mParties)) == 0);
        entryCount = 0;
        map = GetPlayerCharacter(gGameData->mParties)->mAccessMap;
        collEntryCount = map->mCollEntryCount;
        for (i = 1; i < collEntryCount; i++) {
            if (IsMapCollEntryEnabled(map, i) != 0) {
                entryCenter = GetMapCollEntryCenter(map, i);
                centerCopy = entryCenter;
                entries[entryCount].mKind = 3;
                entries[entryCount].mPosX = centerCopy.x >> 9;
                entries[entryCount].mPosZ = centerCopy.z >> 9;
                entryCount++;
            }
        }

        for (pokemon = map->GetPokemonList()->mFirst; pokemon != 0; pokemon = pokemon->mNext) {
            iconKind = pokemon->GetMapIconKind();
            if (iconKind == 3) {
                entries[entryCount].mKind = 2;
            } else if (iconKind == 5) {
                entries[entryCount].mKind = 4;
            } else if (iconKind == 6) {
                entries[entryCount].mKind = 6;
            } else {
                continue;
            }
            pos = pokemon->GetPosition();
            posZ = pos->z;
            entries[entryCount].mPosX = pos->x >> 9;
            entries[entryCount].mPosZ = posZ >> 9;
            entryCount++;
        }

        for (yakumono = map->mYakumonoList.mHead; yakumono != 0; yakumono = yakumono->mNext) {
            iconKind = yakumono->GetMapIconKind();
            if (iconKind == 3) {
                entries[entryCount].mKind = 2;
            } else if (iconKind == 5) {
                entries[entryCount].mKind = 4;
            } else if (iconKind == 6) {
                entries[entryCount].mKind = 6;
            } else {
                continue;
            }
            pos = yakumono->GetPosition();
            posZ = pos->z;
            entries[entryCount].mPosX = pos->x >> 9;
            entries[entryCount].mPosZ = posZ >> 9;
            entryCount++;
        }

        objIndex = 1;
        i = 0;
        minX = playerMapX - 256;
        maxX = playerMapX + 256;
        minY = playerMapZ - 256;
        maxY = playerMapZ + 256;
        for (; i < entryCount; i++) {
            y = entries[i].mPosZ;
            x = entries[i].mPosX;
            if (x > minX && x < maxX && y > minY && y < maxY) {
                playerMapX = (u32) playerPos.x << 7 >> 16;
                playerMapZ = (u32) playerPos.z << 7 >> 16;
                objSlot = (Obj **) ((u8 *) menu + objIndex * 4 + 0x58b4);
                SetObjPosition(*objSlot, (s16) ((x - playerMapX >> 2) + 62), (s16) ((y - playerMapZ >> 2) + 88));
                animId = 0;
                switch (entries[i].mKind) {
                    case 2:
                        animId = 0;
                        break;
                    case 1:
                        animId = 1;
                        break;
                    case 3:
                        animId = 2;
                        break;
                    case 4:
                        animId = 3;
                        break;
                    case 5:
                        animId = 4;
                        break;
                    case 6:
                        animId = 1;
                        break;
                }

                if (animId != GetObjAnim(*objSlot)) {
                    ResetObjAnim(*objSlot);
                    SetObjAnim(*objSlot, animId);
                }
                objIndex++;
            }
        }

        for (; objIndex < 30; objIndex++) {
            SetObjPosition(menu->mMapIconObjs[objIndex], -32, -32);
        }
    }
}

void LoadMiniMapWazaIcons(MenuMiniMapBase *owner) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    s32 i;
    s32 j;

    InitFile(&file);
    ClearDataFile(&data);
    OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
    owner->mWazaIconFile = AllocBlock(GetMiniMapBufferSize(&file, 1));
    ReadFileData(&file, owner->mWazaIconFile, 0);
    DC_FlushRange(owner->mWazaIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, owner->mWazaIconFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    owner->mWazaIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
    SetObjDesc(owner->mWazaIconObjs[0], desc, 4, 1);
    SetObjParked(owner->mWazaIconObjs[0], 1);
    for (i = 1; i < 21; i++) {
        owner->mWazaIconObjs[i] = new Obj(*owner->mWazaIconObjs[0]);
        SetObjParked(owner->mWazaIconObjs[i], 1);
    }
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 3; j++) {
            SetObjPosition(owner->mWazaIconObjs[i * 3 + j], j * 16 + 192, i * 16 + 32);
        }
    }
    if (IsMiniMapFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void LoadMiniMapIcons(MenuMiniMapBase *owner) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    u32 i;

    InitFile(&file);
    ClearDataFile(&data);
    OpenCompressibleFile(&file, "menu/icon_minimap.dat");
    owner->mMapIconFile = AllocBlock(GetMiniMapBufferSize(&file, 1));
    ReadFileData(&file, owner->mMapIconFile, 0);
    DC_FlushRange(owner->mMapIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, owner->mMapIconFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    owner->mMapIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
    SetObjDesc(owner->mMapIconObjs[0], desc, 2, 1);
    SetObjPosition(owner->mMapIconObjs[0], 62, 88);
    SetObjAnim(owner->mMapIconObjs[0], 5);
    for (i = 1; i < 30; i++) {
        owner->mMapIconObjs[i] = new Obj(*owner->mMapIconObjs[0]);
        SetObjPriority(owner->mMapIconObjs[i], 2);
    }
    if (IsMiniMapFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

s32 MenuMiniMapBase::GetMenuPick(s32 x, s32 y) {
    u8 iconKind;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        iconKind = GetTouchedMenuIcon(&mMenuIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    if (gMenuKeysEnabled == 1 && mMenuIcons.mOpenTimer == 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
            return 32;
        }
    }
    return -1;
}

s32 GetMiniMapIconInput(MenuMiniMapBase *menu, s32 x, s32 y) {
    if (IsAnyMenuIconOpen(&menu->mMenuIcons) != 0) {
        s32 icon;
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = menu->GetMenuPick(x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mMenuIcons.mOpenTimer == 0) {
            if ((GetPressedKeys(&gInputMgr->mInput) & 1) != 0) {
                return 14;
            }
            if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                return 15;
            }
        }
    }
    return 0;
}

void MenuMiniMapBase::OpenMenuIconSet(s32 setIndex) {
    if (setIndex == 29) {
        ReleaseMenuHpGauge(gMenuMgr);
        OpenOtherTownMenuIcons(&mMenuIcons, gMapMgr->mMapParams[mParams.mMapId].mStatIndex);
        mState = 2;
        mChoice = -1;
    } else if (setIndex == 15) {
        OpenMenuIcons(&mMenuIcons, setIndex, 128, 96, 30, 0);
        mState = 0;
        mChoice = -1;
    } else {
        OpenMenuIcons(&mMenuIcons, setIndex, 128, 96, 0, 0);
        mState = 0;
        mChoice = -1;
    }
}

MenuMiniMapNormal::MenuMiniMapNormal(const MenuParams &params)
    : MenuMiniMapBase(params), mRadarIconFile(0), mRadarIconObj(0), mRadarAnimPlaying(0) {
    mShownPokemonCount = CountMenuPartyExceptPartner(this);
    mShownPokemonLimit = GetMenuLimitExceptPartner(this);
    ShowMenuCompeTimer(gMenuMgr, 1);
    ShowMenuHpGauge(gMenuMgr);
}

MenuMiniMapNormal::~MenuMiniMapNormal() {
    ReleaseRadarAnim();
}

void MenuMiniMapNormal::UpdateRadarAnim() {
    if (mRadarAnimPlaying != 0) {
        if (IsObjAnimFinished(mRadarIconObj) != 0) {
            ReleaseRadarAnim();
            mRadarAnimPlaying = 0;
        }
    }
}

void MenuMiniMapNormal::PrintSummary() {
    u16 *buf;
    const char *widthFileName;
    const char *secondWidthFileName;
    MapParams *mapParams;
    u16 *text;
    u16 *secondText;
    FontHolder *secondHolder;
    FontHolder *holder;
    u32 pixelsSize;
    u32 dest;
    s32 j;
    u32 size;
    u32 *pixels;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    FontData *font;
    const char *glyphFileName;
    FontTableRow *secondFontRow;
    FontTableRow *secondCandidate;
    FontData *secondFont;
    const char *secondGlyphFileName;
    s32 k;
    u32 secondSize;
    s32 secondTextIndex;
    CompressibleFile file;
    CompressibleFile secondFile;

    buf = (u16 *) AllocBlock(200);
    mapParams = &gMapMgr->mMapParams[mParams.mMapId];
    text = GetKindText(gMessageTextMgr, 5, mapParams->mNameTextIndex);
    pixels = mTextPixels;
    SetTextBuffer(&mTextPrinter, 14, 2, pixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (j = 0; j < 1; j++) {
            candidate = &gMenuFontTable[j];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsMiniMapFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x180;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, pixelsSize);
    SetTextBuffer(&mTextPrinter, 14, 2, (u32 *) ((u8 *) mTextPixels + 0x380));
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40014);
    PrintText(&mTextPrinter, text);
    AppendMenuMessageAt(AppendNumberAt(AppendMenuMessageAt(AppendPokemonLimitCount(this, 0, buf), buf, 0xd40015, 0),
                                       buf, GetMenuLimitExceptPartner(this), 1, 0, 0),
                        buf, 0xd40016, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, buf);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x500;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, pixelsSize);
    pixels = mTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 4, pixels + 0x1c0);
    secondHolder = gFontHolder;
    if (secondHolder->mFont == 0) {
        secondFontRow = gMenuFontTable;
        for (k = 0; k < 1; k++) {
            secondCandidate = &gMenuFontTable[k];
            if (secondCandidate->mId == 0) {
                secondFontRow = secondCandidate;
                break;
            }
        }
        secondFont = new FontData;
        if (secondFont != 0) {
            u8 glyphHeight = secondFontRow->mGlyphHeight;
            secondWidthFileName = secondFontRow->mWidthFileName;
            secondGlyphFileName = secondFontRow->mGlyphFileName;
            secondFont->mCellWidth = secondFontRow->mCellWidth;
            secondFont->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&secondFile, secondGlyphFileName);
            secondSize = GetFileDataSize(&secondFile);
            secondFont->mGlyphs = (u8 *) AllocBlock(secondSize);
            ReadFileData(&secondFile, secondFont->mGlyphs, 0);
            DC_FlushRange(secondFont->mGlyphs, secondSize);
            OpenCompressibleFile(&secondFile, secondWidthFileName);
            secondSize = GetFileDataSize(&secondFile);
            secondFont->mWidths = (u8 *) AllocBlock(secondSize);
            ReadFileData(&secondFile, secondFont->mWidths, 0);
            DC_FlushRange(secondFont->mWidths, secondSize);
            if (IsMiniMapFileOpen(&secondFile) != 0) {
                FS_CloseFile(&secondFile);
            }
        }
        secondHolder->mFont = secondFont;
    }
    SetTextFont(&mTextPrinter, secondHolder->mFont);
    secondTextIndex = mapParams->mSecondTextIndex;
    if ((secondTextIndex & 0xffff) == 13 && GetVariable(gMissionState, 0x100001) == 1) {
        secondTextIndex = 14;
    }
    secondText = GetKindText(gMessageTextMgr, 6, secondTextIndex);
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, secondText);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x880;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, pixelsSize);
    FreeBlock(buf);
}

s32 MenuMiniMapNormal::PrintList(s32 forced) {
    s32 printed = 1;
    u16 charTile;
    u16 pixelsTile;
    s32 i;
    s32 prevCount;
    s32 limitOrSpecies;
    u16 *buf;
    u16 *text;
    u16 *unused;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    FontData *font;
    const char *glyphFileName;
    const char *widthFileName;
    u32 size;
    u32 pixelsOffset;
    u32 pixelsSize;
    u32 dest;
    s32 j;
    s32 animId;
    s32 memberIndex;
    CompressibleFile file;

    prevCount = mShownPokemonCount;
    limitOrSpecies = mShownPokemonLimit;
    charTile = 71;
    pixelsTile = 0;
    mShownPokemonCount = CountMenuPartyExceptPartner(this);
    mShownPokemonLimit = GetMenuLimitExceptPartner(this);
    if (mShownPokemonLimit != limitOrSpecies) {
        StartRadarAnim(mShownPokemonLimit - 1);
    }
    if (mShownPokemonCount == prevCount && mShownPokemonLimit == limitOrSpecies && forced == 0) {
        return 0;
    }
    ChangeSelectedMember(this, 0);
    if (CountPokemonMembers(gGameData->mParties) != 0) {
        limitOrSpecies = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mMemberIndex * 0x68), 0x6134);
    } else {
        limitOrSpecies = 0;
    }
    if (limitOrSpecies == GetPartnerSpecies(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0])) {
        ChangeSelectedMember(this, 1);
    }
    for (i = 0; i < mShownPokemonLimit; i++) {
        pixelsOffset = pixelsTile << 5;
        pixelsOffset &= ~3;
        SetTextBuffer(&mTextPrinter, 15, 2, (u32 *) ((u8 *) this + 0x1544 + pixelsOffset));
        holder = gFontHolder;
        if (holder->mFont == 0) {
            fontRow = gMenuFontTable;
            for (j = 0; j < 1; j++) {
                candidate = &gMenuFontTable[j];
                if (candidate->mId == 0) {
                    fontRow = candidate;
                    break;
                }
            }
            font = new FontData;
            if (font != 0) {
                u8 glyphHeight = fontRow->mGlyphHeight;
                widthFileName = fontRow->mWidthFileName;
                glyphFileName = fontRow->mGlyphFileName;
                font->mCellWidth = fontRow->mCellWidth;
                font->mGlyphHeight = glyphHeight;
                InitAndOpenFile(&file, glyphFileName);
                size = GetFileDataSize(&file);
                font->mGlyphs = (u8 *) AllocBlock(size);
                ReadFileData(&file, font->mGlyphs, 0);
                DC_FlushRange(font->mGlyphs, size);
                OpenCompressibleFile(&file, widthFileName);
                size = GetFileDataSize(&file);
                font->mWidths = (u8 *) AllocBlock(size);
                ReadFileData(&file, font->mWidths, 0);
                DC_FlushRange(font->mWidths, size);
                if (IsMiniMapFileOpen(&file) != 0) {
                    FS_CloseFile(&file);
                }
            }
            holder->mFont = font;
        }
        SetTextFont(&mTextPrinter, holder->mFont);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 2, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        if (i < mShownPokemonCount) {
            memberIndex = mMemberIndex;
            if (memberIndex == FindExtraPokemonIndex(gGameData->mParties)) {
                ChangeSelectedMember(this, 1);
            }
            if (CountPokemonMembers(gGameData->mParties) != 0) {
                limitOrSpecies = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mMemberIndex * 0x68), 0x6134);
            } else {
                limitOrSpecies = 0;
            }
            animId =
                LookupWazaKindAnim(this, gPokemonDataTable->mEntries[limitOrSpecies].mRecord->mFieldParams->mWazaKind);
            if (animId != ~0) {
                for (j = 0; j < 3; j++) {
                    if (CountPokemonMembers(gGameData->mParties) != 0) {
                        limitOrSpecies = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mMemberIndex * 0x68), 0x6134);
                    } else {
                        limitOrSpecies = 0;
                    }
                    if (j < (s32) GetWazaIconCount(gPokemonDataTable, limitOrSpecies)) {
                        SetObjAnim(mWazaIconObjs[j + i * 3], animId);
                        SetObjParked(mWazaIconObjs[j + i * 3], 0);
                    } else {
                        SetObjParked(mWazaIconObjs[j + i * 3], 1);
                    }
                }
            } else {
                for (j = 0; j < 3; j++) {
                    SetObjParked(mWazaIconObjs[j + i * 3], 1);
                }
            }
            if (CountPokemonMembers(gGameData->mParties) != 0) {
                limitOrSpecies = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mMemberIndex * 0x68), 0x6134);
            } else {
                limitOrSpecies = 0;
            }
            text = GetPokemonName(gMessageTextMgr, gPokemonDataTable->mEntries[limitOrSpecies].mRecord->mSpeciesNo, 0);
            ChangeSelectedMember(this, 1);
        } else {
            for (j = 0; j < 3; j++) {
                SetObjParked(mWazaIconObjs[j + i * 3], 1);
            }
            text = data_020e8548;
        }
        if ((i & 1) != 0) {
            SetTextColors(&mTextPrinter, 1, 9, 7);
        } else {
            SetTextColors(&mTextPrinter, 1, 10, 8);
        }
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, text);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        pixelsSize = mTextPrinter.mPixelsSize;
        dest = GetBlockOffset(GetBgCharsBlock(&mRadarBg)) + (charTile << 5);
        QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, dest, pixelsSize);
        charTile += 30;
        pixelsTile += 30;
    }
    return printed;
}

static inline BOOL IsPlayerSubFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetPlayerSubBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void MenuMiniMapNormal::StartRadarAnim(s32 row) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;

    if (mRadarIconFile == 0) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "menu/icon_radar.dat");
        mRadarIconFile = AllocBlock(GetPlayerSubBufferSize(&file, 1));
        ReadFileData(&file, mRadarIconFile, 0);
        DC_FlushRange(mRadarIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mRadarIconFile, GetFileDataSize(&file));
        desc = FindDataFileEntry(&data, "standObjDesc");
        mRadarIconObj = new Obj(OBJ_FLAG_ANIM_ONCE | OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mRadarIconObj, desc, 1, 1);
        SetObjAnim(mRadarIconObj, 0);
        SetObjPriority(mRadarIconObj, 1);
        SetObjParked(mRadarIconObj, 0);
        SetObjPosition(mRadarIconObj, 188, row * 16 + 40);
        mRadarAnimPlaying = 1;
        if (IsPlayerSubFileOpen(&file) != 0) {
            FS_CloseFile(&file);
        }
    }
}

void MenuMiniMapNormal::ReleaseRadarAnim() {
    if (mRadarIconObj != 0) {
        delete mRadarIconObj;
        mRadarIconObj = 0;
    }
    if (mRadarIconFile != 0) {
        FreeBlock(mRadarIconFile);
        mRadarIconFile = 0;
    }
}

MenuMiniMapCapture::MenuMiniMapCapture(const MenuParams &params) : MenuMiniMapBase(params) {
    ShowMenuCompeTimer(gMenuMgr, 1);
    ShowMenuHpGauge(gMenuMgr);
}

MenuMiniMapCapture::~MenuMiniMapCapture() {}

void MenuMiniMapCapture::UpdateRadarAnim() {}

void MenuMiniMapCapture::NopMiniMapClose() {}

void MenuMiniMapCapture::PrintSummary() {
    const char *widthFileName;
    const char *secondWidthFileName;
    u16 *text;
    u16 *scoreLabel;
    FontHolder *secondHolder;
    FontHolder *holder;
    u32 pixelsSize;
    u32 dest;
    u16 *buf;
    s32 j;
    u32 size;
    u32 *pixels;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    FontData *font;
    const char *glyphFileName;
    FontTableRow *secondFontRow;
    FontTableRow *secondCandidate;
    FontData *secondFont;
    const char *secondGlyphFileName;
    s32 k;
    u32 secondSize;
    CompressibleFile file;
    CompressibleFile secondFile;
    u32 *textPixels;
    buf = (u16 *) AllocBlock(200);
    text = GetKindText(gMessageTextMgr, 5, gMapMgr->mMapParams[mParams.mMapId].mNameTextIndex);
    textPixels = mTextPixels;
    pixels = textPixels;
    SetTextBuffer(&mTextPrinter, 14, 2, pixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (j = 0; j < 1; j++) {
            candidate = &gMenuFontTable[j];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }

        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsPlayerSubFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x180;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, pixelsSize);
    AppendMenuMessageAt(AppendNumberAt(0, buf, gMenuMgr->mCapturedCount, 3, 0, 0), buf, 0xd40016, 1);
    pixels = mTextPixels;
    SetTextBuffer(&mTextPrinter, 14, 2, pixels + 0xe0);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd4008c);
    PrintText(&mTextPrinter, text);
    mTextPrinter.mPenX = 92;
    PrintText(&mTextPrinter, buf);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x500;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, pixelsSize);
    scoreLabel = GetKindText(gMessageTextMgr, 22, 0xd40017);
    pixels = mTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 4, pixels + 0x1c0);
    secondHolder = gFontHolder;
    if (secondHolder->mFont == 0) {
        secondFontRow = gMenuFontTable;
        for (k = 0; k < 1; k++) {
            secondCandidate = &gMenuFontTable[k];
            if (secondCandidate->mId == 0) {
                secondFontRow = secondCandidate;
                break;
            }
        }

        secondFont = new FontData;
        if (secondFont != 0) {
            u8 glyphHeight = secondFontRow->mGlyphHeight;
            secondWidthFileName = secondFontRow->mWidthFileName;
            secondGlyphFileName = secondFontRow->mGlyphFileName;
            secondFont->mCellWidth = secondFontRow->mCellWidth;
            secondFont->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&secondFile, secondGlyphFileName);
            secondSize = GetFileDataSize(&secondFile);
            secondFont->mGlyphs = (u8 *) AllocBlock(secondSize);
            ReadFileData(&secondFile, secondFont->mGlyphs, 0);
            DC_FlushRange(secondFont->mGlyphs, secondSize);
            OpenCompressibleFile(&secondFile, secondWidthFileName);
            secondSize = GetFileDataSize(&secondFile);
            secondFont->mWidths = (u8 *) AllocBlock(secondSize);
            ReadFileData(&secondFile, secondFont->mWidths, 0);
            DC_FlushRange(secondFont->mWidths, secondSize);
            if (IsPlayerSubFileOpen(&secondFile) != 0) {
                FS_CloseFile(&secondFile);
            }
        }
        secondHolder->mFont = secondFont;
    }
    SetTextFont(&mTextPrinter, secondHolder->mFont);
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, scoreLabel);
    PrintTextNewline(&mTextPrinter);
    AppendMenuMessageAt(AppendNumberAt(0, buf, gModeMgr->GetCompeScore(0), 6, 0, 0), buf, 0xd40018, 1);
    mTextPrinter.mPenX = 162;
    PrintText(&mTextPrinter, buf);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x880;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, pixelsSize);
    FreeBlock(buf);
}

s32 MenuMiniMapCapture::PrintList(s32 forced) {
    s32 printed = 1;
    u16 charTile;
    u16 pixelsTile;
    u32 pixelsSize;
    u32 dest;
    u16 *text;
    u16 *buf;
    u16 *scoreText;
    s32 i;
    s32 j;
    u32 pixelsOffset;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    FontData *font;
    const char *glyphFileName;
    const char *widthFileName;
    u32 size;
    CompressibleFile file;

    if (gMenuMgr->mCapturedChanged == 0 && forced == 0) {
        printed = 0;
    } else {
        charTile = 71;
        pixelsTile = 0;
        buf = (u16 *) AllocBlock(200);
        i = 0;
        gMenuMgr->mCapturedChanged = i;
        for (i = 0; i < 7; i++) {
            pixelsOffset = pixelsTile << 5;
            pixelsOffset &= ~3;
            SetTextBuffer(&mTextPrinter, 15, 2, (u32 *) ((u8 *) this + 0x1544 + pixelsOffset));
            holder = gFontHolder;
            if (holder->mFont == 0) {
                fontRow = gMenuFontTable;
                for (j = 0; j < 1; j++) {
                    candidate = &gMenuFontTable[j];
                    if (candidate->mId == 0) {
                        fontRow = candidate;
                        break;
                    }
                }
                font = new FontData;
                if (font != 0) {
                    u8 glyphHeight = fontRow->mGlyphHeight;
                    widthFileName = fontRow->mWidthFileName;
                    glyphFileName = fontRow->mGlyphFileName;
                    font->mCellWidth = fontRow->mCellWidth;
                    font->mGlyphHeight = glyphHeight;
                    InitAndOpenFile(&file, glyphFileName);
                    size = GetFileDataSize(&file);
                    font->mGlyphs = (u8 *) AllocBlock(size);
                    ReadFileData(&file, font->mGlyphs, 0);
                    DC_FlushRange(font->mGlyphs, size);
                    OpenCompressibleFile(&file, widthFileName);
                    size = GetFileDataSize(&file);
                    font->mWidths = (u8 *) AllocBlock(size);
                    ReadFileData(&file, font->mWidths, 0);
                    DC_FlushRange(font->mWidths, size);
                    if (IsPlayerSubFileOpen(&file) != 0) {
                        FS_CloseFile(&file);
                    }
                }
                holder->mFont = font;
            }
            SetTextFont(&mTextPrinter, holder->mFont);
            mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
            SetTextStart(&mTextPrinter, 2, 0);
            SetTextSpacing(&mTextPrinter, 0, 3);
            if (gMenuMgr->mCapturedSpeciesNos[i] != 0) {
                text = GetPokemonName(gMessageTextMgr, gMenuMgr->mCapturedSpeciesNos[i], 0);
                AppendTwoSpacePaddedNumberAt(0, buf, gMenuMgr->mCapturedScores[i], 4, 0, 1);
                scoreText = buf;
            } else {
                text = data_020e8548;
                scoreText = text;
            }
            if ((i & 1) != 0) {
                SetTextColors(&mTextPrinter, 1, 9, 7);
            } else {
                SetTextColors(&mTextPrinter, 1, 10, 8);
            }
            ClearTextBuffer(&mTextPrinter);
            PrintText(&mTextPrinter, text);
            mTextPrinter.mPenX = 82;
            PrintText(&mTextPrinter, scoreText);
            DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
            pixelsSize = mTextPrinter.mPixelsSize;
            dest = GetBlockOffset(GetBgCharsBlock(&mRadarBg)) + (charTile << 5);
            QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, dest, pixelsSize);
            charTile += 30;
            pixelsTile += 30;
        }
        FreeBlock(buf);
    }
    return printed;
}

MenuPlayerSub::MenuPlayerSub(const MenuParams &params)
    : MenuBase(params), mPlayerMenuFile(0), mBackFile(0), mPlayerMenuBg(0), mBackBg(0), mRankIconFile(0),
      mPlayerIconFile(0), mCompleteIconFile(0), mPlayerIconObj(0), mCompleteIconObj(0) {
    s32 i;
    mLoaded = 0;
    mCompleteShown = 0;
    for (i = 0; i < 10; i++) {
        mRankIconObjs[i] = 0;
    }
    QueueCallTwoArgs(gCallQueue, 128, 0, 0);
    QueueCallTwoArgs(gCallQueue, 129, 0, 0);
}

MenuPlayerSub::~MenuPlayerSub() {
    s32 i;
    Obj *obj;
    for (i = 0; i < 10; i++) {
        obj = mRankIconObjs[i];
        if (obj != 0) {
            delete obj;
            mRankIconObjs[i] = 0;
        }
    }
    obj = mPlayerIconObj;
    if (obj != 0) {
        delete obj;
    }
    obj = mCompleteIconObj;
    if (obj != 0) {
        delete obj;
    }
    if (mRankIconFile != 0) {
        FreeBlock(mRankIconFile);
    }
    if (mPlayerIconFile != 0) {
        FreeBlock(mPlayerIconFile);
    }
    if (mCompleteIconFile != 0) {
        FreeBlock(mCompleteIconFile);
    }
    if (mPlayerMenuFile != 0) {
        FreeBlock(mPlayerMenuFile);
    }
    if (mBackFile != 0) {
        FreeBlock(mBackFile);
    }
}

void UpdatePlayerSub(MenuPlayerSub *menu) {
    if (menu->mLoaded != 0) {
        if (menu->mCompleteShown == 0) {
            if (IsZukanComplete(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0]) != 0) {
                SetObjParked(menu->mCompleteIconObj, 0);
                menu->mCompleteShown = 1;
            }
        }
        UpdateMenuTitleIcon(&menu->mTitleIcon);
    }
}

void LoadPlayerSub(MenuPlayerSub *menu) {
    menu->mLoaded = 1;
    LoadPlayerSubBgs(menu);
    CreatePlayerSubObjs(menu);
    SetSubVisiblePlanes(menu, 30);
}

void LoadPlayerSubBgs(MenuPlayerSub *menu) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;

    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/player_menu.dat");
    menu->mPlayerMenuFile = AllocBlock(GetPlayerSubBufferSize(&file, 1));
    ReadFileData(&file, menu->mPlayerMenuFile, 0);
    DC_FlushRange(menu->mPlayerMenuFile, GetFileDataSize(&file));
    LoadDataFileData(&data, menu->mPlayerMenuFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "player_menuDesc");
    SetBgScreenEntryCount(&menu->mPlayerMenuBg, 0x800);
    SetBgScreenMap(&menu->mPlayerMenuBg, &menu->mScreenMaps[0]);
    InitBg(&menu->mPlayerMenuBg, 5, 0x3800, 0x60, 0x800);
    bgDesc->mChars->mSize = 0x1600;
    SetupBg(&menu->mPlayerMenuBg, bgDesc, 5, 0, 0);
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 1) {
        QueueBgPaletteWrapper(&menu->mPlayerMenuBg, 5, bgDesc->mPalette->mData + 32, 32);
    }
    OpenCompressibleFile(&file, "menubg/menu_back.dat");
    menu->mBackFile = AllocBlock(GetPlayerSubBufferSize(&file, 1));
    ReadFileData(&file, menu->mBackFile, 0);
    DC_FlushRange(menu->mBackFile, GetFileDataSize(&file));
    LoadDataFileData(&data, menu->mBackFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_backDesc");
    SetBgScreenEntryCount(&menu->mBackBg, 0x400);
    SetBgScreenMap(&menu->mBackBg, &menu->mScreenMaps[0x1000]);
    InitBg(&menu->mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&menu->mBackBg, bgDesc, 6, 0, 0);
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    if (IsPlayerSubFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void CreatePlayerSubObjs(MenuPlayerSub *owner) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    s32 i;
    u16 rank;

    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menu/icon_rangerrank.dat");
    owner->mRankIconFile = AllocBlock(GetPlayerSubBufferSize(&file, 1));
    ReadFileData(&file, owner->mRankIconFile, 0);
    DC_FlushRange(owner->mRankIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, owner->mRankIconFile, GetFileDataSize(&file));
    desc = FindDataFileEntry(&data, "standObjDesc");
    owner->mRankIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
    SetObjDesc(owner->mRankIconObjs[0], desc, 1, 1);
    SetObjAnim(owner->mRankIconObjs[0], 0);
    SetObjPriority(owner->mRankIconObjs[0], 1);
    SetObjParked(owner->mRankIconObjs[0], 1);
    SetObjPosition(owner->mRankIconObjs[0], 15, 173);
    for (i = 1; i < 10; i++) {
        owner->mRankIconObjs[i] = new Obj(*owner->mRankIconObjs[0]);
        SetObjAnim(owner->mRankIconObjs[i], i);
        if ((i & 1) == 0) {
            SetObjPosition(owner->mRankIconObjs[i], i * 25 + 15, 173);
        } else {
            SetObjPosition(owner->mRankIconObjs[i], i * 25 + 15, 180);
        }
    }
    EnumInt storedRank = (EnumInt) gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mRank;
    rank = (u16) storedRank;
    for (i = 0; i < rank; i++) {
        SetObjParked(owner->mRankIconObjs[i], 0);
    }
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
        OpenCompressibleFile(&file, "menu/icon_hero.dat");
    } else {
        OpenCompressibleFile(&file, "menu/icon_heroine.dat");
    }
    owner->mPlayerIconFile = AllocBlock(GetPlayerSubBufferSize(&file, 1));
    ReadFileData(&file, owner->mPlayerIconFile, 0);
    DC_FlushRange(owner->mPlayerIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, owner->mPlayerIconFile, GetFileDataSize(&file));
    desc = FindDataFileEntry(&data, "standObjDesc");
    owner->mPlayerIconObj = new Obj(OBJ_FLAG_SUB_SCREEN);
    SetObjDesc(owner->mPlayerIconObj, desc, 1, 1);
    SetObjPriority(owner->mPlayerIconObj, 0);
    SetObjParked(owner->mPlayerIconObj, 0);
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
        SetObjPosition(owner->mPlayerIconObj, 188, 52);
    } else {
        SetObjPosition(owner->mPlayerIconObj, 185, 52);
    }
    SetObjReverseParts(owner->mPlayerIconObj, 1);
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
        OpenCompressibleFile(&file, "menu/icon_complete.dat");
    } else {
        OpenCompressibleFile(&file, "menu/icon_complete2.dat");
    }
    owner->mCompleteIconFile = AllocBlock(GetPlayerSubBufferSize(&file, 1));
    ReadFileData(&file, owner->mCompleteIconFile, 0);
    DC_FlushRange(owner->mCompleteIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, owner->mCompleteIconFile, GetFileDataSize(&file));
    desc = FindDataFileEntry(&data, "standObjDesc");
    owner->mCompleteIconObj = new Obj(OBJ_FLAG_SUB_SCREEN);
    SetObjDesc(owner->mCompleteIconObj, desc, 2, 1);
    SetObjPriority(owner->mCompleteIconObj, 1);
    SetObjPosition(owner->mCompleteIconObj, 234, 46);
    SetObjReverseParts(owner->mCompleteIconObj, 1);
    if (IsZukanComplete(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0]) != 0) {
        SetObjParked(owner->mCompleteIconObj, 0);
        owner->mCompleteShown = 1;
    } else {
        SetObjParked(owner->mCompleteIconObj, 1);
        owner->mCompleteShown = 0;
    }
    if (IsPlayerSubFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void OpenPlayerTitleIcon(MenuPlayerSub *menu, s32 x, s32 y, u16 frames) {
    if (menu->GetMenuId() == 3 || menu->GetMenuId() == 4) {
        LoadMenuTitleIcon(&menu->mTitleIcon, gMenuIconDataTable[25].mFileName);
    } else {
        LoadMenuTitleIcon(&menu->mTitleIcon, gMenuIconDataTable[4].mFileName);
    }
    SetObjPosition(&menu->mTitleIcon.mObj, x, y);
    SetMenuTitleIconTarget(&menu->mTitleIcon, 25, 19);
    SetObjParked(&menu->mTitleIcon.mObj, 0);
    menu->mTitleIcon.mState = 3;
    menu->mTitleIcon.mMoveTimer = frames;
    menu->mTitleIcon.mDelayTimer = 0;
}

void ClosePlayerTitleIcon(MenuPlayerSub *menu) {
    menu->mTitleIcon.mState = 4;
    menu->mTitleIcon.mMoveTimer = 8;
    menu->mTitleIcon.mDelayTimer = 0;
}

void PrintPlayerDataIfLoaded(MenuPlayerSub *menu) {
    if (menu->mLoaded != 0) {
        PrintPlayerData(menu);
    }
}

static inline BOOL IsPlayerDataFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void PrintPlayerData(MenuPlayerSub *menu) {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    u32 randomPlayerId = gGameData->mRandomPlayerId;
    u32 idHigh = randomPlayerId / 10000;
    u32 idLow = randomPlayerId % 10000;
    u32 experience;
    u32 dest;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    CompressibleFile file;
    u32 size;
    u32 nextExperience;
    const char *widthFileName;
    const char *glyphFileName;
    u16 *text;
    u32 levelStartExperience;
    u32 pixelsSize;
    u32 *pixels;
    SetTextBuffer(&menu->mTextPrinter, 24, 2, menu->mTextPixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsPlayerDataFontFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont(&menu->mTextPrinter, holder->mFont);
    SetTextColors(&menu->mTextPrinter, 1, 3, 2);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&menu->mTextPrinter, 30, 0);
    SetTextSpacing(&menu->mTextPrinter, 0, 3);
    ClearTextBuffer(&menu->mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd4001d);
    PrintText(&menu->mTextPrinter, text);
    AppendNumberAt(AppendMenuMessageAt(AppendNumberAt(0, textBuffer, idHigh, 4, 1, 0), textBuffer, 0xd4001e, 0),
                   textBuffer, idLow, 4, 1, 1);
    menu->mTextPrinter.mPenX = 100;
    PrintText(&menu->mTextPrinter, textBuffer);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixelsSize = menu->mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&menu->mPlayerMenuBg)) + 0x1600;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) menu->mTextPrinter.mPixels, dest, pixelsSize);
    u32 *namePixelsBase = menu->mTextPixels;
    SetTextBuffer(&menu->mTextPrinter, 19, 2, namePixelsBase + 0x180);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&menu->mTextPrinter, 8, 0);
    ClearTextBuffer(&menu->mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40023);
    PrintText(&menu->mTextPrinter, text);
    AppendTextAt(0, textBuffer, (u16 *) (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0]) + 1, 1);
    menu->mTextPrinter.mPenX = 100;
    PrintText(&menu->mTextPrinter, textBuffer);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixelsSize = menu->mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&menu->mPlayerMenuBg)) + 0x1c00;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) menu->mTextPrinter.mPixels, dest, pixelsSize);
    pixels = menu->mTextPixels;
    SetTextBuffer(&menu->mTextPrinter, 19, 2, pixels + 0x2b0);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&menu->mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd4001f);
    PrintText(&menu->mTextPrinter, text);
    menu->mTextPrinter.mPenX = 100;
    if (FindFlaggedMissionByStatus(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0]) == 0x1000) {
        text = GetKindText(gMessageTextMgr, 22, 0xd40020);
        PrintText(&menu->mTextPrinter, text);
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40021);
        PrintText(&menu->mTextPrinter, text);
    }
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixelsSize = menu->mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&menu->mPlayerMenuBg)) + 0x20c0;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) menu->mTextPrinter.mPixels, dest, pixelsSize);
    pixels = menu->mTextPixels;
    SetTextBuffer(&menu->mTextPrinter, 19, 2, pixels + 0x3e0);
    ClearTextBuffer(&menu->mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40024);
    PrintText(&menu->mTextPrinter, text);
    AppendUnpaddedNumberAt(0, textBuffer, gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mLevel, 1);
    menu->mTextPrinter.mPenX = 100;
    PrintText(&menu->mTextPrinter, textBuffer);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixelsSize = menu->mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&menu->mPlayerMenuBg)) + 0x2580;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) menu->mTextPrinter.mPixels, dest, pixelsSize);
    levelStartExperience = GetLevelExperience(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0]);
    experience =
        ((PlayerRecord *) ((u8 *) gGameData + 0x56ec + gGameData->mPlayerRecordIndices[0] * 0x9f0))->mExperience;
    nextExperience = GetNextLevelExperience(
        (PlayerRecord *) ((u8 *) gGameData + 0x56ec + gGameData->mPlayerRecordIndices[0] * 0x9f0));
    if (nextExperience != 0) {
        if (experience >= levelStartExperience) {
            experience -= levelStartExperience;
        } else {
            experience = 0;
        }
        if (nextExperience >= levelStartExperience) {
            nextExperience -= levelStartExperience;
        } else {
            nextExperience = 0;
        }
        if (experience > 99999999) {
            experience = 99999999;
        }
        if (nextExperience > 99999) {
            nextExperience = 99999;
        }
    } else {
        experience = 0;
    }
    pixels = menu->mTextPixels;
    SetTextBuffer(&menu->mTextPrinter, 19, 2, pixels + 0x510);
    if ((s32) gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mLevel < 20) {
        AppendNumberAt(AppendMenuMessageAt(AppendNumberAt(0, textBuffer, experience, 8, 0, 0), textBuffer, 0xd40025, 0),
                       textBuffer, nextExperience, 5, 0, 1);
        text = textBuffer;
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40001);
    }
    ClearTextBuffer(&menu->mTextPrinter);
    menu->mTextPrinter.mPenX = 60;
    PrintText(&menu->mTextPrinter, text);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixelsSize = menu->mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&menu->mPlayerMenuBg)) + 0x2a40;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) menu->mTextPrinter.mPixels, dest, pixelsSize);
    pixels = menu->mTextPixels;
    SetTextBuffer(&menu->mTextPrinter, 19, 2, pixels + 0x640);
    ClearTextBuffer(&menu->mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40026);
    PrintText(&menu->mTextPrinter, text);
    AppendNumberAt(0, textBuffer, gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mUnk_9e6, 3, 0, 1);
    menu->mTextPrinter.mPenX = 100;
    PrintText(&menu->mTextPrinter, textBuffer);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixelsSize = menu->mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&menu->mPlayerMenuBg)) + 0x2f00;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) menu->mTextPrinter.mPixels, dest, pixelsSize);
    FreeBlock(textBuffer);
}

static inline u32 GetPlayerBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsPlayerFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

MenuPlayer::MenuPlayer(const MenuParams &params)
    : MenuPlayerSub(params), mToumeiFile(0), mToumeiBg(0), mSaveTask(0), mMessageWindow(0), mMenuIcons(0, 9) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    mState = 0;
    mPickedIcon = 0;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_toumei.dat");
    mToumeiFile = AllocBlock(GetPlayerBufferSize(&file, 1));
    ReadFileData(&file, mToumeiFile, 0);
    DC_FlushRange(mToumeiFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mToumeiFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_toumeiDesc");
    SetBgScreenEntryCount(&mToumeiBg, 0x400);
    SetBgScreenMap(&mToumeiBg, mToumeiScreenMap);
    InitBg(&mToumeiBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mToumeiBg, bgDesc, 1, 0, 0);
    LoadPlayerSub(this);
    OpenPlayerTitleIcon(this, mParams.mTitleIconX, mParams.mTitleIconY, 8);
    OpenPlayerMenuIcons(this);
    if (IsPlayerFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

MenuPlayer::~MenuPlayer() {
    if (mToumeiFile != 0) {
        FreeBlock(mToumeiFile);
    }
    if (mSaveTask != 0) {
        delete mSaveTask;
    }
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
        MessageWindow *window = mMessageWindow;
        if (window != 0) {
            window->MessageWindow::~MessageWindow();
            ::operator delete(window);
        }
    }
}

s32 MenuPlayer::UpdateMenu() {
    if (mState == 0) {
        PrintPlayerDataIfLoaded(this);
        FadeInMenuScreens(this, 10);
        mState = 3;
    } else {
        UpdatePlayerSub(this);
        UpdateMenuIcons(&mMenuIcons);
        switch (mState) {
            case 3:
                if (IsMainScreenFadeDone(this) != 0) {
                    if (IsSubScreenFadeDone(this) != 0) {
                        if (IsAnyMenuIconOpen(&mMenuIcons) != 0) {
                            mState = 4;
                            mPickedIcon = 0;
                        }
                    }
                }
                break;
            case 4:
                if (mParams.mCloseRequested != 0) {
                    mPickedIcon = 6;
                    mParams.mCloseRequested = 0;
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                    mPickedIcon = GetTouchedMenuIcon(&mMenuIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0 ||
                           (GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                    mPickedIcon = 6;
                }
                if (mPickedIcon != 0) {
                    FindMenuIcon(&mMenuIcons, (signed char) mPickedIcon);
                    switch (mPickedIcon) {
                        case 5:
                            mMenuFgm.Play(31);
                            CloseMenuIcons(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                            mState = 6;
                            break;
                        case 2:
                        case 4:
                        case 8:
                        case 9:
                        case 20:
                            mMenuFgm.Play(31);
                            ClosePlayerTitleIcon(this);
                            mParams.mTitleIconX = 24;
                            mParams.mTitleIconY = -32;
                            CloseMenuIcons(&mMenuIcons, (signed char) mPickedIcon, 7, 6, 2, 10, 5);
                            mState = 5;
                            break;
                        case 1:
                        case 7:
                            mMenuFgm.Play(31);
                            ClosePlayerTitleIcon(this);
                            mParams.mTitleIconX = 24;
                            mParams.mTitleIconY = -32;
                            CloseMenuIcons(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                            mState = 5;
                            break;
                        case 6:
                            if (gModeMgr->StopMenuTint(0) != 0) {
                                mMenuFgm.Play(30);
                                FadeOutMenuScreens(this, 0, 1, 10, 0);
                                ClosePlayerTitleIcon(this);
                                CloseMenuIcons(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                            }
                            mState = 6;
                            break;
                    }
                }
                break;
            case 5:
                if (IsAnyMenuIconPressing(&mMenuIcons) == 0) {
                    switch (mPickedIcon) {
                        case 1:
                        case 7:
                            FadeOutMenuScreens(this, 0, 1, 10, 0);
                            break;
                        case 20:
                        case 2:
                        case 8:
                            FadeOutMenuScreens(this, 1, 1, 10, 0);
                            break;
                        case 4:
                        case 9:
                            FadeOutMenuScreens(this, 1, 0, 10, 0);
                            break;
                    }
                    mState = 6;
                }
                break;
            case 6:
                if (IsMenuCloseDone() != 0) {
                    switch (mPickedIcon) {
                        case 1:
                            return 5;
                        case 2:
                            return 10;
                        case 20:
                            return 13;
                        case 4:
                            return 21;
                        case 8:
                            return 29;
                        case 7:
                            return 7;
                        case 9:
                            return 27;
                        case 6:
                            return 2;
                        case 5:
                            mState = 7;
                            mMessageWindow = ShowMessageWithArgs(6, 0x12e002c, 0, 0, 0, 0);
                            break;
                    }
                }
                break;
            case 7:
                if (IsMessageWindowBusy(6) == 0) {
                    mState = 8;
                    OpenMenuIcons(&mMenuIcons, 15, mParams.mIconOriginX, mParams.mIconOriginY, 30, 0);
                }
                break;
            case 8: {
                s32 menuPick = GetPlayerIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                if (menuPick == 0) {
                    if (IsAnyMenuIconOpen(&mMenuIcons) != 0) {
                        if (mMenuIcons.mOpenTimer == 0) {
                            if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                                mParams.mCloseRequested = 1;
                                menuPick = 15;
                            }
                        }
                    }
                }
                switch (menuPick) {
                    case 14:
                        mMenuFgm.Play(36);
                        CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                        mState = 9;
                        CloseMessageWindow(6);
                        break;
                    case 15:
                        mMenuFgm.Play(37);
                        CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                        mState = 11;
                        CloseMessageWindow(6);
                        break;
                }
                break;
            }
            case 9:
                if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                    delete mMessageWindow;
                }
                if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                    mSaveTask = new SaveMessageTask(1);
                    mState = 10;
                }
                break;
            case 10:
                if (UpdateSaveMessageTask(mSaveTask) == 1) {
                    if (mSaveTask != 0) {
                        delete mSaveTask;
                        mSaveTask = 0;
                    }
                    mState = 12;
                }
                break;
            case 11:
                if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                        delete mMessageWindow;
                    }
                    OpenPlayerMenuIcons(this);
                    mState = 3;
                }
                break;
            case 12:
                break;
        }
    }
    return 3;
}

static inline u32 GetNoteBaseBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsNoteBaseFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void MenuPlayer::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
    ClosePlayerTitleIcon(this);
    CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
}

s32 MenuPlayer::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

void OpenPlayerMenuIcons(MenuPlayer *menu) {
    GameData *gameData;
    u8 enabledKind = 0;
    if (menu->mParams.mPokeIconOnly != 0) {
        enabledKind = 20;
    }
    if (GetVariable(gMissionState, 0x10006a) != 2) {
        if (gModeMgr->IsMenuSaveEnabled() == 0) {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                OpenMenuIcons(&menu->mMenuIcons, 1, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            } else {
                OpenMenuIcons(&menu->mMenuIcons, 2, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            }
        } else {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                OpenMenuIcons(&menu->mMenuIcons, 3, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            } else {
                OpenMenuIcons(&menu->mMenuIcons, 4, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            }
        }
    } else {
        if (gModeMgr->IsMenuSaveEnabled() == 0) {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                OpenMenuIcons(&menu->mMenuIcons, 5, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            } else {
                OpenMenuIcons(&menu->mMenuIcons, 6, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            }
        } else {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                OpenMenuIcons(&menu->mMenuIcons, 7, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            } else {
                OpenMenuIcons(&menu->mMenuIcons, 8, menu->mParams.mIconOriginX, menu->mParams.mIconOriginY, 0,
                              enabledKind);
            }
        }
    }
}

u8 GetPlayerIconInput(MenuPlayer *menu, s32 x, s32 y) {
    u8 icon;
    if (IsAnyMenuIconOpen(&menu->mMenuIcons) != 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = GetTouchedMenuIcon(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (menu->mMenuIcons.mOpenTimer == 0) {
                if ((GetPressedKeys(&gInputMgr->mInput) & 1) != 0) {
                    return 14;
                }
                if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

MenuPlayerNoMenu::MenuPlayerNoMenu(const MenuParams &params)
    : MenuPlayerSub(params), mToumeiFile(0), mToumeiBg(0), mStarted(0) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_toumei.dat");
    mToumeiFile = AllocBlock(GetNoteBaseBufferSize(&file, 1));
    ReadFileData(&file, mToumeiFile, 0);
    DC_FlushRange(mToumeiFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mToumeiFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_toumeiDesc");
    SetBgScreenEntryCount(&mToumeiBg, 0x400);
    SetBgScreenMap(&mToumeiBg, mToumeiScreenMap);
    InitBg(&mToumeiBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mToumeiBg, bgDesc, 1, 0, 0);
    LoadPlayerSub(this);
    OpenPlayerTitleIcon(this, mParams.mTitleIconX, mParams.mTitleIconY, 8);
    if (IsNoteBaseFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

MenuPlayerNoMenu::~MenuPlayerNoMenu() {
    if (mToumeiFile != 0) {
        FreeBlock(mToumeiFile);
    }
}

s32 MenuPlayerNoMenu::UpdateMenu() {
    if (mStarted == 0) {
        PrintPlayerDataIfLoaded(this);
        FadeInMenuScreens(this, 10);
        mStarted = 1;
    } else {
        UpdatePlayerSub(this);
    }
    return 4;
}

void MenuPlayerNoMenu::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
    ClosePlayerTitleIcon(this);
}

s32 MenuPlayerNoMenu::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            return 1;
        }
    }
    return 0;
}

MenuNoteBase::MenuNoteBase(const MenuParams &params)
    : MenuBase(params), mTextPrinter(), mWorldMapBg(0), mWorldMap2Bg(0) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    u8 *objDesc;
    s32 i;
    mToumeiScreenMap[0] = 0;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_worldmap2.dat");
    mWorldMap2File = AllocBlock(GetNoteBaseBufferSize(&file, 1));
    ReadFileData(&file, mWorldMap2File, 0);
    DC_FlushRange(mWorldMap2File, GetFileDataSize(&file));
    LoadDataFileData(&data, mWorldMap2File, GetFileDataSize(&file));
    mWorldMap2BgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_worldmap2Desc");
    SetBgScreenEntryCount(&mWorldMap2Bg, 0x400);
    SetBgScreenMap(&mWorldMap2Bg, &mScreenMaps[0x1000]);
    InitBg(&mWorldMap2Bg, 6, 0x4c00, 0x100, 0x400);
    SetupBg(&mWorldMap2Bg, mWorldMap2BgDesc, 6, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_worldmap.dat");
    mWorldMapFile = AllocBlock(GetNoteBaseBufferSize(&file, 1));
    ReadFileData(&file, mWorldMapFile, 0);
    DC_FlushRange(mWorldMapFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mWorldMapFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_worldmapDesc");
    bgDesc->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mWorldMapBg, 0x800);
    SetBgScreenMap(&mWorldMapBg, mScreenMaps);
    InitBg(&mWorldMapBg, 5, 0x1400, 0x40, 0x800);
    SetupBg(&mWorldMapBg, bgDesc, 5, 0, 0);
    PrintPlaceName();
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    OpenCompressibleFile(&file, "menu/icon_worldmap.dat");
    mMapIconFile = AllocBlock(GetNoteBaseBufferSize(&file, 1));
    ReadFileData(&file, mMapIconFile, 0);
    DC_FlushRange(mMapIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mMapIconFile, GetFileDataSize(&file));
    objDesc = GetDataFileEntry(&data, 0);
    mMapIconObjs[0] = new Obj(OBJ_FLAG_LINK_AT_TAIL | OBJ_FLAG_SUB_SCREEN);
    SetObjDesc(mMapIconObjs[0], objDesc, 5, 1);
    SetObjPosition(mMapIconObjs[0], gMapIconPositions[0].mX, gMapIconPositions[0].mY);
    SetObjAnim(mMapIconObjs[0], 0);
    SetObjPriority(mMapIconObjs[0], 1);
    SetObjParked(mMapIconObjs[0], 1);
    for (i = 1; i < 22; i++) {
        mMapIconObjs[i] = new Obj(*mMapIconObjs[0]);
        if (i == 21) {
            GameData *gameData = gGameData;
            if (gameData->mPlayerRecords[gameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
                SetObjAnim(mMapIconObjs[i], 21);
            } else {
                SetObjAnim(mMapIconObjs[i], 22);
            }
            s32 iconIndex = gMapStatIconIndices[gMapMgr->mMapParams[mParams.mMapId].mStatIndex];
            SetObjPosition(mMapIconObjs[i], gMapIconPositions[iconIndex].mX, gMapIconPositions[iconIndex].mY);
            SetObjParked(mMapIconObjs[i], 0);
        } else {
            SetObjAnim(mMapIconObjs[i], i);
            SetObjPosition(mMapIconObjs[i], gMapIconPositions[i].mX, gMapIconPositions[i].mY);
        }
    }
    for (i = 0; i < 29; i++) {
        s32 iconIndex = gMapStatIconIndices[i];
        if (IsObjParked(mMapIconObjs[iconIndex]) == 1) {
            if (GetStatEntry(gPlayStats, 0x41000000, i) != 0) {
                SetObjParked(mMapIconObjs[iconIndex], 0);
            }
        }
    }
    SetSubVisiblePlanes(this, 30);
    FadeInMenuScreens(this, 10);
    if (IsNoteBaseFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

MenuNoteBase::~MenuNoteBase() {
    for (s32 i = 0; i < 22; i++) {
        if (mMapIconObjs[i] != 0) {
            delete mMapIconObjs[i];
            mMapIconObjs[i] = 0;
        }
    }
    if (mMapIconFile != 0) {
        FreeBlock(mMapIconFile);
    }
    if (mWorldMapFile != 0) {
        FreeBlock(mWorldMapFile);
    }
    if (mWorldMap2File != 0) {
        FreeBlock(mWorldMap2File);
    }
}

static inline BOOL IsNoteFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void MenuNoteBase::PrintPlaceName() {
    const char *widthFileName;
    MapParams *mapParams = &gMapMgr->mMapParams[mParams.mMapId];
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    SetTextBuffer(&mTextPrinter, 14, 2, mTextPixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsNoteFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 3, 2, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    u16 *text = GetKindText(gMessageTextMgr, 5, mapParams->mNameTextIndex);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    void *pixels = mTextPrinter.mPixels;
    u16 pixelsSize = mTextPrinter.mPixelsSize;
    u32 dest = GetBlockOffset(GetBgCharsBlock(&mWorldMapBg)) + 0xfa0;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) pixels, dest, pixelsSize);
}

static inline u32 GetNoteBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

MenuNote::MenuNote(const MenuParams &params) : MenuNoteBase(params), mToumeiFile(0), mToumeiBg(0), mMenuIcons(0, 3) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    mPickedIcon = 0;
    mState = 0;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_toumei.dat");
    mToumeiFile = AllocBlock(GetNoteBufferSize(&file, 1));
    ReadFileData(&file, mToumeiFile, 0);
    DC_FlushRange(mToumeiFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mToumeiFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_toumeiDesc");
    SetBgScreenEntryCount(&mToumeiBg, 0x400);
    SetBgScreenMap(&mToumeiBg, &mToumeiScreenMap[2]);
    InitBg(&mToumeiBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mToumeiBg, bgDesc, 1, 0, 0);
    if (IsNoteFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[1].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 8;
    mTitleIcon.mDelayTimer = 0;
    SetMenuTitleIconTarget(&mTitleIcon, 22, 21);
    OpenMenuIcons(&mMenuIcons, 9, mParams.mIconOriginX, mParams.mIconOriginY, 0, 0);
}

MenuNote::~MenuNote() {
    if (mToumeiFile != 0) {
        FreeBlock(mToumeiFile);
    }
}

s32 MenuNote::UpdateMenu() {
    s32 indexOrY;
    MenuIcon **iconSlot;
    s16 iconX;
    UpdateMenuTitleIcon(&mTitleIcon);
    UpdateMenuIcons(&mMenuIcons);
    switch (mState) {
        case 0:
            if (IsSubScreenFadeDone(this) != 0) {
                if (IsAnyMenuIconOpen(&mMenuIcons) != 0) {
                    mState = 2;
                    mPickedIcon = 0;
                }
            }
            break;
        case 2:
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                mPickedIcon = GetTouchedMenuIcon(&mMenuIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                mParams.mCloseRequested = 1;
                mPickedIcon = 6;
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                mPickedIcon = 6;
            }
            if (mPickedIcon != 0) {
                indexOrY = FindMenuIcon(&mMenuIcons, (signed char) mPickedIcon);
                mState = 3;
                switch (mPickedIcon) {
                    case 8:
                        mMenuFgm.Play(31);
                        FadeOutMenuScreens(this, 1, 1, 10, 0);
                        iconSlot = &mMenuIcons.mIcons[indexOrY];
                        if (*iconSlot != 0) {
                            indexOrY = (s16) GetObjY(&(*iconSlot)->mObj);
                        } else {
                            indexOrY = 0;
                        }
                        if (*iconSlot != 0) {
                            iconX = (s16) GetObjX(&(*iconSlot)->mObj);
                        } else {
                            iconX = 0;
                        }
                        mParams.mTitleIconX = iconX;
                        mParams.mTitleIconY = indexOrY;
                        CloseMenuIcons(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                        break;
                    case 7:
                        FadeOutMenuScreens(this, 0, 1, 10, 0);
                    case 9:
                        mMenuFgm.Play(31);
                        iconSlot = &mMenuIcons.mIcons[indexOrY];
                        if (*iconSlot != 0) {
                            indexOrY = (s16) GetObjY(&(*iconSlot)->mObj);
                        } else {
                            indexOrY = 0;
                        }
                        if (*iconSlot != 0) {
                            iconX = (s16) GetObjX(&(*iconSlot)->mObj);
                        } else {
                            iconX = 0;
                        }
                        mParams.mTitleIconX = iconX;
                        mParams.mTitleIconY = indexOrY;
                        CloseMenuIcons(&mMenuIcons, (signed char) mPickedIcon, 7, 6, 2, 10, 5);
                        mTitleIcon.mState = 4;
                        mTitleIcon.mMoveTimer = 8;
                        mTitleIcon.mDelayTimer = 0;
                        break;
                    case 6:
                        mMenuFgm.Play(30);
                        FadeOutMenuScreens(this, 0, 1, 10, 0);
                        mParams.mTitleIconX = 24;
                        mParams.mTitleIconY = -32;
                        CloseMenuIcons(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 3:
            if (IsMenuCloseDone() != 0) {
                switch (mPickedIcon) {
                    case 7:
                    case 8:
                        return 7;
                    case 9:
                        return 27;
                    case 6:
                        return 3;
                }
            }
            break;
    }
    return 5;
}

void MenuNote::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
}

s32 MenuNote::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

MenuNoteTap::MenuNoteTap(const MenuParams &params) : MenuNoteBase(params), mUnk_24e4(0), mUnk_24e8(0) {
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[1].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 8;
    mTitleIcon.mDelayTimer = 0;
}

MenuNoteTap::~MenuNoteTap() {
    if (mUnk_24e4 != 0) {
        FreeBlock(mUnk_24e4);
    }
}

s32 MenuNoteTap::UpdateMenu() {
    UpdateMenuTitleIcon(&mTitleIcon);
    return 6;
}

void MenuNoteTap::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
}

s32 MenuNoteTap::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            return 1;
        }
    }
    return 0;
}

static inline BOOL IsMissionDetailFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

MenuMissionQuestBase::MenuMissionQuestBase(const MenuParams &params)
    : MenuBase(params), mTextPrinter(), mBgFile(0), mBackBgFile(0), mBg(0), mBackBg(0), mTitleIcon(), mMenuIcons(0, 4),
      mUnk_4808() {
    s32 i;
    mMissionId = 0x1000;
    mHasMission = 0;
    mChoice = -1;
    mInputDisabled = 0;
    mFirstDrawPending = 1;
    mUnk_54e0 = 0;
    mClientPicture = 0;
    mScrollX = 0;
    mScrollY = 0;
    mScrollState = 0;
    for (i = 0; i < 2; i++) {
        mUnk_54e4[i] = 0;
    }
}

MenuMissionQuestBase::~MenuMissionQuestBase() {
    s32 i;
    QueueCallTwoArgs(gCallQueue, 0x81, 0, 0);
    if (mClientPicture != 0) {
        delete mClientPicture;
    }
    for (i = 0; i < 2; i++) {
        if (mUnk_54e4[i] != 0) {
            delete mUnk_54e4[i];
            mUnk_54e4[i] = 0;
        }
    }
    if (mUnk_54e0 != 0) {
        FreeBlock(mUnk_54e0);
    }
    if (mBgFile != 0) {
        FreeBlock(mBgFile);
    }
    if (mBackBgFile != 0) {
        FreeBlock(mBackBgFile);
    }
}

s32 MenuMissionQuestBase::UpdateMenu() {
    if (mFirstDrawPending != 0) {
        PrintDetail();
        LoadClientPicture();
        mFirstDrawPending = 0;
        FadeInMenuScreens(this, 10);
    }
    UpdatePageScroll();
    UpdateClientPicturePosition();
    UpdateMenuTitleIcon(&mTitleIcon);
    UpdateMenuIcons(&mMenuIcons);
    return UpdateScreen();
}

void MenuMissionQuestBase::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
}

s32 MenuMissionQuestBase::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 MenuMissionQuestBase::GetMenuPick(s32 x, s32 y) {
    s32 iconKind = GetTouchedMenuIcon(&mMenuIcons, x, y);
    if (iconKind == 0) {
        iconKind = -1;
    }
    return iconKind;
}

void MenuMissionQuestBase::OpenMenuIconSet(s32 setIndex) {
    OpenMenuIcons(&mMenuIcons, 15, 128, 96, 30, 0);
    mChoice = -1;
}

void MenuMissionQuestBase::CopyDetailText(u16 *dest, const u16 *source) {
    s32 i;
    for (i = 0;; i++) {
        dest[i] = source[i];
        if (dest[i] == 0) {
            break;
        }
    }
}

void MenuMissionQuestBase::PrintDetail() {
    u16 *labelBuffer;
    u16 *clientLabel;
    u16 *titleText;
    u16 *placeText;
    u16 *clientText;
    u16 *missionText;
    MissionData *missionData;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    s32 missionIndex;
    s32 clampedIndex;
    u32 *pixels;
    FontData *font;
    CompressibleFile file;
    u32 size;
    s32 rawIndex;
    if (mMissionId == 0x1000) {
        return;
    }
    labelBuffer = (u16 *) AllocBlock(200);
    titleText = (u16 *) AllocBlock(0x40);
    placeText = (u16 *) AllocBlock(0x28);
    clientText = (u16 *) AllocBlock(0x28);
    missionText = (u16 *) AllocBlock(0x200);
    if (mMissionId >= DELIVERY_MISSION_FIRST_ID && mMissionId < 0x1040) {
        CopyDetailText(titleText, GetDeliveryMissionTitle(gGameData, mMissionId));
        CopyDetailText(placeText, GetKindText(gMessageTextMgr, 5, GetDeliveryMissionPlaceId(gGameData, mMissionId)));
        CopyDetailText(clientText, GetDeliveryMissionClient(gGameData, mMissionId));
        CopyDetailText(missionText, GetDeliveryMissionText(gGameData, mMissionId));
        AppendMenuMessageAt(0, labelBuffer, 0xd40003, 1);
        clientLabel = labelBuffer;
    } else {
        missionData = gMissionData;
        missionIndex = mMissionId - 0x1000;
        if (missionIndex < 0) {
            missionIndex = 0;
        }
        CopyDetailText(
            titleText,
            GetKindText(gMessageTextMgr, 7,
                        *OFFSET_PTR(u32, OFFSET_PTR(u8, missionData->mScenarioList, missionIndex * 100), 0x50)));
        missionData = gMissionData;
        missionIndex = mMissionId - 0x1000;
        if (missionIndex < 0) {
            missionIndex = 0;
        }
        CopyDetailText(
            placeText,
            GetKindText(gMessageTextMgr, 5,
                        *OFFSET_PTR(u32, OFFSET_PTR(u8, missionData->mScenarioList, missionIndex * 100), 0x58)));
        missionData = gMissionData;
        i = mMissionId;
        rawIndex = i - 0x1000;
        missionIndex = rawIndex;
        clampedIndex = missionIndex;
        if (missionIndex < 0) {
            clampedIndex = 0;
        }
        if (*OFFSET_PTR(u32, OFFSET_PTR(u8, missionData->mScenarioList, clampedIndex * 100), 0x60) != 0) {
            if (missionIndex < 0) {
                missionIndex = 0;
            }
            CopyDetailText(
                clientText,
                GetKindText(gMessageTextMgr, 9,
                            *OFFSET_PTR(u32, OFFSET_PTR(u8, missionData->mScenarioList, missionIndex * 100), 0x60)));
            AppendMenuMessageAt(0, labelBuffer, 0xd40003, 1);
            clientLabel = labelBuffer;
        } else {
            CopyDetailText(clientText, data_020e8548);
            clientLabel = clientText;
        }
        missionData = gMissionData;
        missionIndex = mMissionId - 0x1000;
        if (missionIndex < 0) {
            missionIndex = 0;
        }
        CopyDetailText(
            missionText,
            GetKindText(gMessageTextMgr, 8,
                        *OFFSET_PTR(u32, OFFSET_PTR(u8, missionData->mScenarioList, missionIndex * 100), 0x54)));
    }
    SetTextBuffer(&mTextPrinter, 23, 2, mTextPixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            const char *widthFileName = fontRow->mWidthFileName;
            const char *glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsMissionDetailFontFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, titleText);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0x20, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    SetTextColors(&mTextPrinter, 2, 4, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, placeText);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0x5e0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    SetTextColors(&mTextPrinter, 2, 4, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, clientLabel);
    mTextPrinter.mPenX = 40;
    PrintText(&mTextPrinter, clientText);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0x9a0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 26, 10, mTextPixels);
    SetTextColors(&mTextPrinter, 1, 5, 0);
    SetTextSpacing(&mTextPrinter, 0, 2);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, missionText);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0xd60, mTextPrinter.mPixelsSize);
    FreeBlock(titleText);
    FreeBlock(placeText);
    FreeBlock(clientText);
    FreeBlock(missionText);
    FreeBlock(labelBuffer);
}

static inline BOOL IsMissionBaseFileOpen(CompressibleFile *file, s32 closedResult) {
    return (file->mStat & 0x10) != 0 ? TRUE : closedResult;
}

static inline u32 GetMissionBaseBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsRangerTestFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void MenuMissionQuestBase::UpdatePageScroll() {
    switch (mScrollState) {
        case 1:
            mScrollX = (mScrollX - 32) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x80, mScrollX, mScrollY);
            if (mScrollX == 0x100) {
                mScrollState = 3;
                SetMissionId(1);
                PrintDetail();
                LoadClientPicture();
                mTitleIcon.mState = 3;
                mTitleIcon.mMoveTimer = 8;
                mTitleIcon.mDelayTimer = 0;
            }
            break;
        case 2:
            mScrollX = (mScrollX + 32) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x80, mScrollX, mScrollY);
            if (mScrollX == 0x100) {
                mScrollState = 4;
                SetMissionId(2);
                PrintDetail();
                LoadClientPicture();
                mTitleIcon.mState = 3;
                mTitleIcon.mMoveTimer = 8;
                mTitleIcon.mDelayTimer = 0;
            }
            break;
        case 3:
            mScrollX = (mScrollX - 32) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x80, mScrollX, mScrollY);
            if (mScrollX == 0) {
                mScrollState = 0;
                SetMissionBaseObjsParked(0);
            }
            break;
        case 4:
            mScrollX = (mScrollX + 32) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x80, mScrollX, mScrollY);
            if (mScrollX == 0) {
                mScrollState = 0;
                SetMissionBaseObjsParked(0);
            }
            break;
    }
}

void MenuMissionQuestBase::LoadClientPicture() {
    s32 missionId;
    u16 characterIndex;
    if (mClientPicture == 0) {
        mClientPicture = new SubTextureObj();
    }
    if (mClientPicture->mLoaded != 0) {
        ReleaseSubTextureObj(mClientPicture);
    }
    missionId = mMissionId;
    if (missionId != 0x1000) {
        if (missionId >= DELIVERY_MISSION_FIRST_ID && missionId < 0x1040) {
            characterIndex =
                *OFFSET_PTR(u16, OFFSET_PTR(u8, gGameData, (missionId - DELIVERY_MISSION_FIRST_ID) * 0x56c), 0x74);
        } else {
            MissionData *missionData = gMissionData;
            s32 missionIndex = missionId - 0x1000;
            if (missionIndex < 0) {
                missionIndex = 0;
            }
            characterIndex = *OFFSET_PTR(u16, OFFSET_PTR(u8, missionData->mScenarioList, missionIndex * 100), 0x5c);
        }
        if (characterIndex != 0) {
            LoadSubTextureObjEntry(mClientPicture,
                                   (const char *) *OFFSET_PTR(u32, gPlayerData->mCharacterTable, characterIndex * 20),
                                   "standObjDesc", 1);
            RewindObjAnim(mClientPicture);
            SetObjParked(mClientPicture, 0);
            SetObjPriority(mClientPicture, 1);
        } else {
            SetObjParked(mClientPicture, 1);
        }
    } else {
        SetObjParked(mClientPicture, 1);
    }
}

void MenuMissionQuestBase::UpdateClientPicturePosition() {
    if (mClientPicture != 0) {
        SetObjPosition(mClientPicture, (0xcb - mScrollX) & 0x1ff, 0x4f);
    }
}

void MenuMissionQuestBase::SetMissionBaseObjsParked(s32 parked) {
    for (s32 i = 0; i < 2; i++) {
        if (mUnk_54e4[i] != 0) {
            SetObjParked(mUnk_54e4[i], parked);
        }
    }
}

s32 MenuMissionQuestBase::GetMissionBaseIconInput(u16 x, u16 y) {
    if (IsAnyMenuIconOpen(&mMenuIcons) != 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            s32 icon = GetMenuPick(x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (mMenuIcons.mOpenTimer == 0) {
                if ((GetPressedKeys(&gInputMgr->mInput) & 1) != 0) {
                    return 14;
                }
                if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

MenuMission::MenuMission(const MenuParams &params) : MenuMissionQuestBase(params) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    s32 zero;
    mMessageWindow = 0;
    mState = 0;
    SetMissionId(0);
    mHasMission = HasMission();
    ClearDataFile(&data);
    InitFile(&file);
    if (mBgFile == 0) {
        OpenCompressibleFile(&file, "menubg/menu_mission.dat");
        mBgFile = AllocBlock(GetMissionBaseBufferSize(&file, 1));
        ReadFileData(&file, mBgFile, 0);
        DC_FlushRange(mBgFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mBgFile, GetFileDataSize(&file));
        bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_missionDesc");
        SetBgScreenEntryCount(&mBg, 0x800);
        SetBgScreenMap(&mBg, &mScreenMap);
        InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
        SetupBg(&mBg, bgDesc, 5, 0, 0);
    }
    if (mBackBgFile == 0) {
        OpenCompressibleFile(&file, "menubg/menu_mission_b.dat");
        mBackBgFile = AllocBlock(GetMissionBaseBufferSize(&file, 1));
        ReadFileData(&file, mBackBgFile, 0);
        DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
        bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_mission_bDesc");
        SetBgScreenEntryCount(&mBackBg, 0x400);
        SetBgScreenMap(&mBackBg, &mBackScreenMap);
        InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
        SetupBg(&mBackBg, bgDesc, 6, 0, 0);
    }
    SetSubVisiblePlanes(this, 22);
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[7].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    SetMenuTitleIconTarget(&mTitleIcon, 22, 21);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 8;
    zero = 0;
    mTitleIcon.mDelayTimer = zero;
    if (IsMissionBaseFileOpen(&file, zero)) {
        FS_CloseFile(&file);
    }
}

MenuMission::~MenuMission() {
    MessageWindow *window;
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
        window = mMessageWindow;
        if (window != 0) {
            window->MessageWindow::~MessageWindow();
            ::operator delete(window);
        }
    }
}

s32 MenuMission::UpdateScreen() {
    s32 menuPick;
    MenuIcon **iconSlot;
    MessageWindow *window;
    switch (mState) {
        case 0:
            if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                    window = mMessageWindow;
                    if (window != 0) {
                        window->MessageWindow::~MessageWindow();
                        ::operator delete(window);
                    }
                }
                OpenMenuIcons(&mMenuIcons, 10, mParams.mIconOriginX, mParams.mIconOriginY, 0, 0);
                if (mMissionId == 0x1000 || gMissionState->mRestartScriptId <= 0) {
                    iconSlot = &mMenuIcons.mIcons[FindMenuIcon(&mMenuIcons, 33)];
                    if (*iconSlot != 0) {
                        SetMenuIconEnabled(*iconSlot, 0);
                    }
                    if (*iconSlot != 0) {
                        SetMenuIconParked(*iconSlot, 1);
                    }
                }
            }
            if (IsSubScreenFadeDone(this) != 0) {
                if (IsAnyMenuIconOpen(&mMenuIcons) != 0) {
                    mState = 2;
                }
            }
            break;
        case 2:
            menuPick = -1;
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                menuPick = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                menuPick = 6;
                mParams.mCloseRequested = 1;
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                menuPick = 6;
            }
            switch (menuPick) {
                case 6:
                    mState = 7;
                    FadeOutMenuScreens(this, 0, 1, 10, 0);
                    mParams.mTitleIconX = 24;
                    mParams.mTitleIconY = -32;
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                    mMenuFgm.Play(32);
                    break;
                case 33:
                    mState = 3;
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                    mMenuFgm.Play(31);
                    break;
            }
            break;
        case 3:
            if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                mState = 4;
                mMessageWindow = ShowMessageWithArgs(6, 0x12e0008, 0, 0, 0, 0);
            }
            break;
        case 4:
            if (IsMessageWindowBusy(6) == 0) {
                OpenMenuIcons(&mMenuIcons, 15, 128, 96, 30, 0);
                mState = 5;
            }
            break;
        case 5:
            menuPick = GetMissionBaseIconInput(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            switch (menuPick) {
                case 14:
                    mState = 6;
                    mMenuFgm.Play(36);
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                    gModeMgr->SetRestartScript(0);
                    CloseMessageWindow(6);
                    break;
                case 15:
                    mState = 0;
                    mMenuFgm.Play(37);
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                    CloseMessageWindow(6);
                    break;
            }
            break;
        case 6:
            if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                window = mMessageWindow;
                if (window != 0) {
                    window->MessageWindow::~MessageWindow();
                    ::operator delete(window);
                }
            }
            break;
        case 7:
            if (IsMenuCloseDone() != 0) {
                return 3;
            }
            break;
    }
    return 7;
}

void MenuMission::SetMissionId(s32 scrollDirection) {
    mMissionId = GetVariable(gMissionState, 0x1000d1);
    if (mMissionId == 0) {
        mMissionId = 0x1000;
    }
}

s32 MenuMission::HasMission() {
    return FindFlaggedMissionByStatus(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0]) != 0x1000;
}

MenuRangerTest::MenuRangerTest(const MenuParams &params) : MenuMissionQuestBase(params) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    s32 zero;
    SetMissionId(0);
    mHasMission = HasMission();
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_rangertest.dat");
    mBgFile = AllocBlock(GetMissionBaseBufferSize(&file, 1));
    ReadFileData(&file, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_rangertestDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_rangertest_b.dat");
    mBackBgFile = AllocBlock(GetMissionBaseBufferSize(&file, 1));
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_rangertest_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, bgDesc, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[26].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 30;
    zero = 0;
    mTitleIcon.mDelayTimer = zero;
    if (IsMissionBaseFileOpen(&file, zero)) {
        FS_CloseFile(&file);
    }
}

s32 MenuRangerTest::UpdateScreen() {
    s32 menuPick;
    if (mInputDisabled == 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                menuPick = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (menuPick) {
                    case 14:
                        mChoice = 0;
                        mMenuFgm.Play(36);
                        CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mChoice = 1;
                        mMenuFgm.Play(37);
                        CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                        break;
                }
            }
        }
    }
    return 22;
}

void MenuRangerTest::SetMissionId(s32 scrollDirection) {
    mMissionId = 0x1000;
}

s32 MenuRangerTest::HasMission() {
    return 1;
}

void MenuRangerTest::PrintDetail() {
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    CompressibleFile file;
    u32 size;
    u16 *text;
    SetTextBuffer(&mTextPrinter, 23, 2, mTextPixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            const char *widthFileName = fontRow->mWidthFileName;
            const char *glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsRangerTestFontFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 1, 3, 2);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    EnumInt trialIndex1 = (EnumInt) *OFFSET_PTR(u8, this, 0x30);
    text = GetKindText(gMessageTextMgr, 12, gTrialData->mTable[trialIndex1].mUnk_18 != 0);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    EnumInt pixelsSize1 = (EnumInt) mTextPrinter.mPixelsSize;
    LoadBG1CharSub(mTextPrinter.mPixels, 0x20, pixelsSize1);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    EnumInt trialIndex2 = (EnumInt) *OFFSET_PTR(u8, this, 0x30);
    text = GetKindText(gMessageTextMgr, 13, gTrialData->mTable[trialIndex2].mUnk_1c != 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    EnumInt pixelsSize2 = (EnumInt) mTextPrinter.mPixelsSize;
    LoadBG1CharSub(mTextPrinter.mPixels, 0x5e0, pixelsSize2);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    EnumInt trialIndex3 = (EnumInt) *OFFSET_PTR(u8, this, 0x30);
    text = GetKindText(gMessageTextMgr, 14, gTrialData->mTable[trialIndex3].mUnk_20 != 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0x9a0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 26, 10, mTextPixels);
    EnumInt trialIndex4 = (EnumInt) *OFFSET_PTR(u8, this, 0x30);
    text = GetKindText(gMessageTextMgr, 15, gTrialData->mTable[trialIndex4].mUnk_24 != 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0xd60, mTextPrinter.mPixelsSize);
}

MenuCaptureCompe::MenuCaptureCompe(const MenuParams &params) : MenuMissionQuestBase(params) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    s32 zero;
    SetMissionId(0);
    mHasMission = HasMission();
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_capturecompe.dat");
    mBgFile = AllocBlock(GetMissionBaseBufferSize(&file, 1));
    ReadFileData(&file, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_capturecompeDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_capturecompe_b.dat");
    mBackBgFile = AllocBlock(GetMissionBaseBufferSize(&file, 1));
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_capturecompe_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, bgDesc, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[27].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 30;
    zero = 0;
    mTitleIcon.mDelayTimer = zero;
    if (IsMissionBaseFileOpen(&file, zero)) {
        FS_CloseFile(&file);
    }
}

static inline BOOL IsSetUpLabelFontFileOpen(CompressibleFile *file, s32 closedResult) {
    return (file->mStat & 0x10) != 0 ? TRUE : closedResult;
}

static inline u32 GetRankingBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsRankingFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline BOOL IsSetUpHeadingFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadSetUpLabelFont(s32 firstRow, s32 glyphMaxSize, s32 widthMaxSize, s32 closedResult) {
    CompressibleFile file;
    FontTableRow *fontRow;
    const char *widthFileName;
    const char *glyphFileName;
    u32 size;
    FontHolder *holder;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = firstRow; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, glyphMaxSize);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, widthMaxSize);
            DC_FlushRange(font->mWidths, size);
            if (IsSetUpLabelFontFileOpen(&file, closedResult) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

static inline FontHolder *LoadSetUpHeadingFont() {
    CompressibleFile file;
    const char *widthFileName;
    const char *glyphFileName;
    u32 size;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsSetUpHeadingFontFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

s32 MenuCaptureCompe::UpdateScreen() {
    s32 menuPick;
    if (mInputDisabled == 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            menuPick = GetMissionBaseIconInput(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            switch (menuPick) {
                case 14:
                    mChoice = 0;
                    mMenuFgm.Play(36);
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    mChoice = 1;
                    mMenuFgm.Play(37);
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) menuPick, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    return 23;
}

void MenuCaptureCompe::SetMissionId(s32 scrollDirection) {
    mMissionId = 0x1000;
}

s32 MenuCaptureCompe::HasMission() {
    return 1;
}

MenuRankingBase::~MenuRankingBase() {
    if (mBgFile != 0) {
        FreeBlock(mBgFile);
    }
    if (mBackBgFile != 0) {
        FreeBlock(mBackBgFile);
    }
}

s32 MenuRankingBase::UpdateMenu() {
    s32 r;
    if (mFirstDrawPending != 0) {
        NopRankingFirstUpdate();
        mFirstDrawPending = 0;
    }
    UpdateMenuTitleIcon(&mTitleIcon);
    UpdateMenuIcons(&mMenuIcons);
    if (mTouchDisabled == 0) {
        if (::IsSubScreenFadeDone(this) != 0) {
            r = GetRankingIconInput(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            switch (r) {
                case 14:
                    mChoice = 0;
                    mMenuFgm.Play(36);
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    mChoice = 1;
                    mMenuFgm.Play(37);
                    CloseMenuIcons(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    return GetMenuId();
}

void MenuRankingBase::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
    if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
        CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuRankingBase::IsMenuCloseDone() {
    if (::IsMainScreenFadeDone(this) != 0 && ::IsSubScreenFadeDone(this) != 0 && IsAnyMenuIconUsed(&mMenuIcons) == 0) {
        return 1;
    }
    return 0;
}

s32 MenuRankingBase::GetMenuPick(s32 x, s32 y) {
    if (GetTouchedMenuIcon(&mMenuIcons, x, y) == 0) {
        return -1;
    }
}

void MenuRankingBase::OpenMenuIconSet(s32 setIndex) {
    OpenMenuIcons(&mMenuIcons, 15, 128, 96, 30, 0);
    mChoice = -1;
}

s32 MenuRankingBase::GetRankingIconInput(u16 x, u16 y) {
    if (IsAnyMenuIconOpen(&mMenuIcons) != 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            s32 icon = GetMenuPick(x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (mMenuIcons.mOpenTimer == 0) {
                if ((GetPressedKeys(&gInputMgr->mInput) & 1) != 0) {
                    return 14;
                }
                if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return 0;
}

MenuRangerTestRanking::MenuRangerTestRanking(const MenuParams &params) : MenuRankingBase(params) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_rangertest.dat");
    mBgFile = AllocBlock(GetRankingBufferSize(&file, 1));
    ReadFileData(&file, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_rangertestDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_rangertest_b.dat");
    mBackBgFile = AllocBlock(GetRankingBufferSize(&file, 1));
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_rangertest_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, bgDesc, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[7].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 30;
    mTitleIcon.mDelayTimer = 0;
    FadeInMenuScreens(this, 10);
    if (IsRankingFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void MenuRangerTestRanking::NopRankingFirstUpdate() {}

MenuCaptureCompeRanking::MenuCaptureCompeRanking(const MenuParams &params) : MenuRankingBase(params) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_capturecompe.dat");
    mBgFile = AllocBlock(GetRankingBufferSize(&file, 1));
    ReadFileData(&file, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_capturecompeDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_capturecompe_b.dat");
    mBackBgFile = AllocBlock(GetRankingBufferSize(&file, 1));
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_captureCompe_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, bgDesc, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[7].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 30;
    mTitleIcon.mDelayTimer = 0;
    FadeInMenuScreens(this, 10);
    if (IsRankingFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void MenuCaptureCompeRanking::NopRankingFirstUpdate() {}

MenuSetUpBase::MenuSetUpBase(const MenuParams &params)
    : MenuPlayerSub(params), mSampleBgFile(0), mBgFile(0), mSampleBg(0), mCreateBg(0), mBgDesc(0), mButtonFile(0),
      mSampleBgIndex(1), mBgIndex(2), mObjFlags(0), mState(0), mInputStep(0), mReturnMenuId(3) {}

MenuSetUpBase::~MenuSetUpBase() {
    s32 i;
    WhitePaletteCursorObj *buttonObj;
    Obj *markObj;
    for (i = 0; i < 5; i++) {
        buttonObj = mButtonObjs[i];
        if (buttonObj != 0) {
            delete buttonObj;
            mButtonObjs[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        markObj = mMarkObjs[i];
        if (markObj != 0) {
            delete markObj;
            mMarkObjs[i] = 0;
        }
    }
    if (mButtonFile != 0) {
        FreeBlock(mButtonFile);
    }
    if (mSampleBgFile != 0) {
        FreeBlock(mSampleBgFile);
    }
    if (mBgFile != 0) {
        FreeBlock(mBgFile);
    }
}

s32 MenuSetUpBase::UpdateMenu() {
    return UpdateScreen();
}

s32 MenuSetUpBase::UpdateSetUpButtons() {
    u8 windowStyle;
    u8 textSpeed;
    s32 button;
    switch (mInputStep) {
        case 0:
            if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadeDone(this) != 0) {
                textSpeed = gGameData->mTextSpeed;
                windowStyle = gGameData->mMessageWindowStyle;
                button = 5;
                if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                    button = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                    button = 4;
                    mParams.mCloseRequested = 1;
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                    button = 4;
                }
                switch (button) {
                    case 0:
                    case 1:
                    case 2:
                        if (textSpeed != button) {
                            gGameData->mTextSpeed = button;
                            mMenuFgm.Play(33);
                            SetSetUpButtonPressed(this, textSpeed, 0);
                            SetSetUpButtonPressed(this, button, 1);
                        }
                        break;
                    case 3:
                        mMenuFgm.Play(33);
                        windowStyle++;
                        if (windowStyle == 11) {
                            windowStyle = 1;
                        }
                        SetMessageWindowStyleSetting(windowStyle);
                        PrintButtonLabels();
                        PressCursorObj(&mButtonObjs[3]->mCursorObj, 2, 2, 3, 0, 0);
                        break;
                    case 4:
                        mMenuFgm.Play(30);
                        mInputStep = 1;
                        mParams.mTitleIconX = 24;
                        mParams.mTitleIconY = -32;
                        PressCursorObj(&mButtonObjs[4]->mCursorObj, 2, 2, 1, 0, 0);
                        break;
                }
            }
            break;
        case 1:
            if (mButtonObjs[4]->mCursorObj.mPressTimer == 0) {
                StartMenuClose();
                mInputStep = 2;
            }
            break;
        case 2:
            if (IsMenuCloseDone() != 0) {
                return mReturnMenuId;
            }
            break;
    }
    return 21;
}

void MenuSetUpBase::StartMenuClose() {
    if (mReturnMenuId == 3) {
        FadeOutMenuScreens(this, 1, 0, 10, 0);
        ClosePlayerTitleIcon(this);
    } else {
        FadeOutMenuScreens(this, 0, 1, 10, 0);
    }
}

s32 MenuSetUpBase::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadeDone(this) != 0) {
        return 1;
    }
    return 0;
}

void MenuSetUpBase::QueueMessageWindowStyleSample() {
    s32 styleIndex = *OFFSET_PTR(u8, gGameData, 2) - 1;
    QueueBgCharsWrapper(&mSampleBg, mSampleBgIndex, mSampleBgDesc->mChars->mData + (styleIndex << 8), 0x100, 0);
    QueueBgPaletteWrapper(&mSampleBg, mSampleBgIndex, mSampleBgDesc->mPalette->mData + (styleIndex << 5), 0x20);
}

void MenuSetUpBase::SetMessageWindowStyleSetting(u8 style) {
    gGameData->mMessageWindowStyle = style;
    QueueMessageWindowStyleSample();
}

void MenuSetUpBase::PrintBgLabels() {
    FontHolder *holder;
    u32 pixelsSize;
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 14, 2, mTextPixels);
    holder = LoadSetUpHeadingFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 5, 4);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40006));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    pixelsSize = mTextPrinter.mPixelsSize;
    if (mBgIndex == 2) {
        LoadBG2Char(pixels, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0x7e0, pixelsSize);
    } else if (mBgIndex == 7) {
        LoadBG3CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0x7e0, pixelsSize);
    }
    SetTextBuffer(&mTextPrinter, 28, 2, mTextPixels);
    holder = LoadSetUpHeadingFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 5, 4);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40011));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    pixelsSize = mTextPrinter.mPixelsSize;
    if (mBgIndex == 2) {
        LoadBG2Char(pixels, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0xb60, pixelsSize);
    } else if (mBgIndex == 7) {
        LoadBG3CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0xb60, pixelsSize);
    }
}

void MenuSetUpBase::PrintButtonLabels() {
    u16 vramTile = 0;
    u16 bufferTile = 0;
    u16 *text = (u16 *) AllocBlock(200);
    s8 windowStyle = gGameData->mMessageWindowStyle;
    s32 i = 0;
    s32 firstRow = 0;
    s32 glyphMaxSize = 0;
    s32 widthMaxSize = 0;
    s32 closedResult = 0;
    s32 appendPos = 0;
    s32 zero = 0;
    s32 textStart = 0;
    s32 charSpacing = 0;
    for (i = 0; i < 10; i++) {
        SetUpLabel *label = &gSetUpLabels[i];
        u32 pixelOffset = bufferTile << 5;
        pixelOffset &= ~3;
        FontHolder *holder;
        s32 dest;
        s32 tileCount;
        SetTextBuffer(&mTextPrinter, label->mWidth, label->mHeight, (u32 *) (mLabelPixels + pixelOffset));
        holder = LoadSetUpLabelFont(firstRow, glyphMaxSize, widthMaxSize, closedResult);
        SetTextFont(&mTextPrinter, holder->mFont);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextColors(&mTextPrinter, label->mTextColor, label->mSecondColor, label->mBackColor);
        if (i == 8) {
            AppendNumberAt(AppendMenuMessageAt(zero, text, label->mTextId, zero), text, windowStyle, 2, 1, 1);
        } else {
            AppendMenuMessageAt(appendPos, text, label->mTextId, 1);
        }
        SetTextStart(&mTextPrinter, textStart, textStart);
        SetTextSpacing(&mTextPrinter, charSpacing, 3);
        ClearTextBuffer(&mTextPrinter);
        PrintTextCentered(&mTextPrinter, text);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        dest = ((vramTile + 20) << 5) + mButtonObjs[0]->mCursorObj.mCharsVram->mBlock->mStart;
        if (mBgIndex == 2) {
            QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mTextPrinter.mPixels, dest,
                              mTextPrinter.mPixelsSize);
        } else if (mBgIndex == 7) {
            QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) mTextPrinter.mPixels, dest,
                              mTextPrinter.mPixelsSize);
        }
        tileCount = label->mWidth * label->mHeight;
        vramTile = vramTile + tileCount;
        bufferTile = bufferTile + tileCount;
        if (i == 2) {
            vramTile += 18;
        }
        if (i == 5 || i == 8) {
            vramTile += 24;
        }
    }
    FreeBlock(text);
}

static inline BOOL IsSetUpFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetSetUpBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void MenuSetUpBase::CreateButtons() {
    DataFile data;
    CompressibleFile file;
    s32 i;
    u8 touchEnabled = 1;
    s32 speedAreaKind = TOUCH_AREA_AT_OBJ;
    s32 areaOffset = -2;
    s32 styleAreaKind = TOUCH_AREA_AT_OBJ;
    s32 closeAreaKind = TOUCH_AREA_AT_OBJ;
    s32 parked = 0;
    WhitePaletteCursorObj **buttonSlot;
    WhitePaletteCursorObj *button;
    u8 *desc;
    u8 textSpeed;
    if (mButtonFile == 0) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "menu/icon_create.dat");
        mButtonFile = AllocBlock(GetSetUpBufferSize(&file, 1));
        ReadFileData(&file, mButtonFile, 0);
        DC_FlushRange(mButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mButtonFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        button = new WhitePaletteCursorObj(mObjFlags | 0x800);
        buttonSlot = &mButtonObjs[0];
        *buttonSlot = button;
        InitCursorObjWithWhitePalette(&(*buttonSlot)->mCursorObj, desc, 2, 2, 4, 1, 0);
        SetCursorObjParked(&(*buttonSlot)->mCursorObj, 0);
        SetCursorObjAnim(&(*buttonSlot)->mCursorObj, 3);
        SetCursorObjPosition(&(*buttonSlot)->mCursorObj, 102, 56);
        CreateCursorObjShadow(&(*buttonSlot)->mCursorObj, 2, 2, 10);
        SetTouchObjArea(&(*buttonSlot)->mCursorObj, 1, -2, -2, 34, 18);
        i = 1;
        (*buttonSlot)->mCursorObj.mTouchEnabled = i;
        for (; i < 5; i++) {
            button = new WhitePaletteCursorObj(mButtonObjs[0]->mCursorObj);
            mButtonObjs[i] = button;
            buttonSlot = &mButtonObjs[i];
            SetCursorObjParked(&(*buttonSlot)->mCursorObj, 0);
            if (i < 3) {
                SetCursorObjAnim(&(*buttonSlot)->mCursorObj, i + 3);
            } else {
                SetCursorObjAnim(&(*buttonSlot)->mCursorObj, i + 5);
            }
            (*buttonSlot)->mCursorObj.mTouchEnabled = touchEnabled;
            if (i < 3) {
                CreateCursorObjShadow(&(*buttonSlot)->mCursorObj, 2, 2, 10);
                SetCursorObjPosition(&(*buttonSlot)->mCursorObj, i * 45 + 102, 56);
                SetTouchObjArea(&(*buttonSlot)->mCursorObj, speedAreaKind, areaOffset, areaOffset, 34, 18);
            } else {
                CreateCursorObjShadow(&(*buttonSlot)->mCursorObj, 2, 2, 11);
                if (i == 3) {
                    SetCursorObjPosition(&(*buttonSlot)->mCursorObj, 102, 90);
                    SetTouchObjArea(&(*buttonSlot)->mCursorObj, styleAreaKind, areaOffset, areaOffset, 66, 18);
                } else if (i == 4) {
                    SetCursorObjPosition(&(*buttonSlot)->mCursorObj, 170, 120);
                    SetTouchObjArea(&(*buttonSlot)->mCursorObj, closeAreaKind, areaOffset, areaOffset, 66, 18);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            mMarkObjs[i] = new (::operator new(0x4c)) Obj(mButtonObjs[0]->mCursorObj);
            SetObjParked(mMarkObjs[i], parked);
            SetObjAnim(mMarkObjs[i], i * 2);
            SetObjPosition(mMarkObjs[i], 21, i * 34 + 59);
        }
        PrintButtonLabels();
        if (IsSetUpFileOpen(&file) != 0) {
            FS_CloseFile(&file);
        }
    }
    textSpeed = gGameData->mTextSpeed;
    for (i = 0; i < 5; i++) {
        if (i == textSpeed) {
            SetSetUpButtonPressed(this, i, 1);
        } else {
            SetSetUpButtonPressed(this, i, 0);
        }
    }
}

void SetSetUpButtonPressed(MenuSetUpBase *menu, s32 button, s32 pressed) {
    if (pressed != 0) {
        PressCursorObj(&menu->mButtonObjs[button]->mCursorObj, 2, 2, 3, 1, 1);
    } else {
        SetCursorObjPressHold(&menu->mButtonObjs[button]->mCursorObj, 0);
        ClearCursorObjRestorePaletteOffset(&menu->mButtonObjs[button]->mCursorObj);
        SetCursorObjPaletteOffset(&menu->mButtonObjs[button]->mCursorObj, 0);
    }
}

s32 MenuSetUpBase::GetMenuPick(s32 x, s32 y) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        for (i = 0; i < 5; i++) {
            if (IsPointInTouchArea(&mButtonObjs[i]->mCursorObj, x, y) != 0) {
                return i;
            }
        }
    }
    return -1;
}

MenuSetUp::MenuSetUp(const MenuParams &params) : MenuSetUpBase(params) {
    SetBgHandleBg(*this, 2);
    mReturnMenuId = 3;
    mSampleBgIndex = 1;
    mBgIndex = 2;
    mObjFlags = 0;
    gModeMgr->SetMenuPriorityLimitRaised(0, 0);
    LoadPlayerSub(this);
    PrintPlayerDataIfLoaded(this);
    OpenPlayerTitleIcon(this, 24, -32, 8);
}

MenuSetUp::~MenuSetUp() {
    QueueCallTwoArgs(gCallQueue, 96, 0, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    gModeMgr->SetMenuPriorityLimitRaised(0, 1);
    DeactivateBgHandle(*this);
}

void MenuSetUp::vfunc_2() {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    QueueCallThreeArgs(gCallQueue, 39, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 74, 1, 0, 1, 4);
    OpenCompressibleFile(&file, "menubg/menu_create.dat");
    mBgFile = AllocBlock(GetSetUpBufferSize(&file, 1));
    ReadFileData(&file, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBgFile, GetFileDataSize(&file));
    mBgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_createDesc");
    SetBgScreenEntryCount(&mCreateBg, 0x800);
    SetBgScreenMap(&mCreateBg, mScreenMap);
    InitBg(&mCreateBg, mBgIndex, 0x2200, 64, 0x800);
    SetupBg(&mCreateBg, mBgDesc, mBgIndex, 0, 0);
    if (IsSetUpFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuSetUp::ReleaseBg() {
    QueueCallThreeArgs(gCallQueue, 39, 1, 5, 1);
    QueueCallFourArgs(gCallQueue, 76, 2, 0, 1, 4);
}

s32 MenuSetUp::UpdateScreen() {
    UpdatePlayerSub(this);
    switch (mState) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            GX_SetGraphicsMode(1, 3, 1);
            LoadSetUpBgs();
            mState = 3;
            break;
        case 3:
            PrintBgLabels();
            FadeInMenuScreens(this, 10);
            mState = 4;
            break;
        case 4:
            return UpdateSetUpButtons();
    }
    return 21;
}

void MenuSetUp::LoadSetUpBgs() {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_create2.dat");
    mSampleBgFile = AllocBlock(GetSetUpBufferSize(&file, 1));
    ReadFileData(&file, mSampleBgFile, 0);
    DC_FlushRange(mSampleBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mSampleBgFile, GetFileDataSize(&file));
    mSampleBgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_create2Desc");
    mSampleBgDesc->mPalette->mSize = 32;
    SetBgScreenEntryCount(&mSampleBg, 0x400);
    SetBgScreenMap(&mSampleBg, mSampleScreenMap);
    InitBg(&mSampleBg, mSampleBgIndex, 0x1000, 32, 0x400);
    SetupBg(&mSampleBg, mSampleBgDesc, mSampleBgIndex, 0, 0);
    ActivateBgHandle(*this);
    QueueMessageWindowStyleSample();
    CreateButtons();
    if (IsSetUpFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

MenuSetUpSub::MenuSetUpSub(const MenuParams &params) : MenuSetUpBase(params) {
    SetSubVisiblePlanes(this, 26);
    mSampleBgIndex = 5;
    mBgIndex = 7;
    mObjFlags = 32;
    mReturnMenuId = 30;
    LoadSetUpSubBgs();
}

s32 MenuSetUpSub::UpdateScreen() {
    switch (mState) {
        case 0:
            PrintBgLabels();
            FadeInMenuScreens(this, 10);
            mState = 4;
            break;
        case 4:
            return UpdateSetUpButtons();
    }
    return 21;
}

void MenuSetUpSub::LoadSetUpSubBgs() {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_create2.dat");
    mSampleBgFile = AllocBlock(GetSetUpBufferSize(&file, 1));
    ReadFileData(&file, mSampleBgFile, 0);
    DC_FlushRange(mSampleBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mSampleBgFile, GetFileDataSize(&file));
    mSampleBgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_create2Desc");
    mSampleBgDesc->mPalette->mSize = 32;
    SetBgScreenEntryCount(&mSampleBg, 0x400);
    SetBgScreenMap(&mSampleBg, mSampleScreenMap);
    InitBg(&mSampleBg, mSampleBgIndex, 0x1000, 32, 0x400);
    SetupBg(&mSampleBg, mSampleBgDesc, mSampleBgIndex, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_create.dat");
    mBgFile = AllocBlock(GetSetUpBufferSize(&file, 1));
    ReadFileData(&file, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBgFile, GetFileDataSize(&file));
    mBgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_createDesc");
    SetBgScreenEntryCount(&mCreateBg, 0x800);
    SetBgScreenMap(&mCreateBg, mScreenMap);
    InitBg(&mCreateBg, mBgIndex, 0x2200, 64, 0x800);
    SetupBg(&mCreateBg, mBgDesc, mBgIndex, 0, 0);
    QueueMessageWindowStyleSample();
    CreateButtons();
    if (IsSetUpFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

ZukanList::~ZukanList() {
    if (mFile != 0) {
        FreeBlock(mFile);
    }
}

BOOL LoadZukanList(ZukanList *list, s32 menuId) {
    DataFile data;
    CompressibleFile file;
    s32 i;
    ClearDataFile(&data);
    InitFile(&file);
    if (list->mFile == 0) {
        list->mFile = AllocBlock(0x1880);
    }
    if (menuId == 10 || menuId == 11) {
        if (list->mPokemonEntries == 0 || list->mHoldsPokemonList == 0) {
            list->mHoldsPokemonList = 1;
            OpenCompressibleFile(&file, "menu/pokemon_zukan_csv.dat");
            ReadFileData(&file, list->mFile, 0);
            DC_FlushRange(list->mFile, GetFileDataSize(&file));
            LoadDataFileData(&data, list->mFile, GetFileDataSize(&file));
            list->mPokemonEntries = (PokemonZukanEntry *) FindDataFileEntry(&data, "pokemon_zukan");
            list->mSeenCount = 0;
            list->mCapturedCount = 0;
            for (i = 1; i < 214; i++) {
                if (IsZukanEntrySeenOnly(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                         list->mPokemonEntries[i].mSpeciesNo) == 1) {
                    list->mSeenCount++;
                }
                if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                         list->mPokemonEntries[i].mSpeciesNo) == 1) {
                    list->mCapturedCount++;
                    list->mSeenCount++;
                }
            }
            if (IsSetUpFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
            return TRUE;
        }
    }
    if (menuId == 12) {
        if (list->mYakumonoEntries == 0 || list->mHoldsPokemonList == 1) {
            list->mHoldsPokemonList = 0;
            OpenCompressibleFile(&file, "menu/yakumono_zukan_csv.dat");
            ReadFileData(&file, list->mFile, 0);
            DC_FlushRange(list->mFile, GetFileDataSize(&file));
            LoadDataFileData(&data, list->mFile, GetFileDataSize(&file));
            list->mYakumonoEntries = (YakumonoZukanEntry *) FindDataFileEntry(&data, "yakumono_zukan");
            list->mSeenCount = 0;
            list->mCapturedCount = 0;
            for (i = 1; i < 47; i++) {
                if (IsYakumonoEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                        list->mYakumonoEntries[i].mYakumonoId) == 1) {
                    list->mSeenCount++;
                }
                if (IsYakumonoReactionSeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                           list->mYakumonoEntries[i].mYakumonoId) == 1) {
                    list->mCapturedCount++;
                }
            }
            if (IsSetUpFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
            return TRUE;
        }
    }
    if (IsSetUpFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
    return FALSE;
}

s32 FindZukanPokemonEntry(ZukanList *list, s32 speciesNo) {
    s32 i;
    for (i = 0; i < 214; i++) {
        if (speciesNo == list->mPokemonEntries[i].mSpeciesNo) {
            return i;
        }
    }
    return -1;
}

s32 FindZukanYakumonoEntry(ZukanList *list, s32 yakumonoId) {
    s32 i;
    for (i = 0; i < 47; i++) {
        YakumonoZukanEntry *entry = &list->mYakumonoEntries[i];
        if (yakumonoId == entry->mYakumonoId) {
            return i;
        }
        if (yakumonoId == entry->mSecondYakumonoId && entry->mSecondYakumonoId != 0) {
            return i;
        }
    }
    return -1;
}

MenuPokemonBase::MenuPokemonBase(const MenuParams &params)
    : MenuBase(params), mUnk_5028(0), mMesBgFile(0), mListBgFile(0), mBackBgFile(0), mUnk_5038(0), mMesBg(0),
      mListBg(0), mBackBg(0), mMenuIcons(0, 6), mChoice(-1), mFirstDrawPending(1), mChoiceOpen(0) {
    SetSubVisiblePlanes(this, 23);
    FadeInMenuScreens(this, 10);
}

MenuPokemonBase::~MenuPokemonBase() {
    SetMenuPictureParked(gMenuMgr, 1);
    ReleaseMenuPicture(gMenuMgr);
    if (mUnk_5028 != 0) {
        FreeBlock(mUnk_5028);
    }
    if (mMesBgFile != 0) {
        FreeBlock(mMesBgFile);
    }
    if (mListBgFile != 0) {
        FreeBlock(mListBgFile);
    }
    if (mBackBgFile != 0) {
        FreeBlock(mBackBgFile);
    }
}

s32 MenuPokemonBase::UpdateMenu() {
    if (mFirstDrawPending == 1) {
        PrintProfile();
        PrintDescription();
        CloseLineScrollSplit(gLineScrollMgr, 16);
        mFirstDrawPending = 0;
    }
    UpdateMenuIcons(&mMenuIcons);
    UpdateMenuTitleIcon(&mTitleIcon);
    UpdateObjPositions();
    return UpdateScreen();
}

void MenuPokemonBase::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
    OpenLineScrollSplit(gLineScrollMgr, 16);
}

s32 MenuPokemonBase::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadedOut(this) != 0) {
        return 1;
    }
    return 0;
}

s32 MenuPokemonBase::GetMenuPick(s32 x, s32 y) {
    s32 iconKind = GetTouchedMenuIcon(&mMenuIcons, x, y);
    if (iconKind == 0) {
        iconKind = -1;
    }
    return iconKind;
}

void MenuPokemonBase::OpenMenuIconSet(s32 setIndex) {
    if (setIndex == 15) {
        OpenMenuIcons(&mMenuIcons, setIndex, 128, 96, 30, 0);
    } else {
        OpenMenuIcons(&mMenuIcons, setIndex, 128, 96, 0, 0);
    }
    mChoice = -1;
    mChoiceOpen = 1;
}

void MenuPokemonBase::CloseMenuIconSet(s32 setIndex) {
    CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
}

MenuPokemon::MenuPokemon(const MenuParams &params, s32 menuId, s32 returnMenuId)
    : MenuPokemonBase(params), mReleaseIconFile(0), mWazaIconFile(0), mMenuId(menuId), mReturnMenuId(returnMenuId),
      mYesNoIcons(0, 2), mActionIcons(0, 1), mShownCount(-1), mShownLimit(-1), mSpeciesNo(0), mSpecies(0),
      mNextSpeciesNo(214), mNextSpecies(236), mScrollX(0x100), mScrollState(1), mState(0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mWazaIconObjs[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mCountObjs[i] = 0;
    }
    LoadZukanList(&mZukanList, 10);
    LoadBgs();
    if (mMenuId != 16) {
        LoadPartyCountObjs(this);
    }
    SetupWazaIcons();
    ShowPicture();
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[3].mFileName);
    SetObjPosition(&mTitleIcon.mObj, mParams.mTitleIconX, mParams.mTitleIconY);
    SetObjParked(&mTitleIcon.mObj, 0);
    if (mMenuId == 13) {
        gModeMgr->RequestRemoveMember(0, 0);
    }
    if (mMenuId == 16) {
        OpenMenuIconSet(12);
    }
    OpenLineScrollSplit(gLineScrollMgr, 16);
    FadeInMenuScreens(this, 10);
    mFirstDrawPending = 0;
}

static inline BOOL IsPokemonMenuFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetPokemonMenuBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline void LoadPokemonMenuFontHolder(FontHolder *holder) {
    FontTableRow *fontRow;
    FontTableRow *candidate;
    FontData *font;
    CompressibleFile file;
    s32 i;
    s32 size;
    const char *widthFileName;
    const char *glyphFileName;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsPokemonMenuFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
}

MenuPokemon::~MenuPokemon() {
    s32 i;
    QueueCallTwoArgs(gCallQueue, 128, 0, 0);
    for (i = 0; i < 5; i++) {
        if (mCountObjs[i] != 0) {
            delete mCountObjs[i];
        }
    }
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            delete mWazaIconObjs[i];
        }
    }
    if (mReleaseIconFile != 0) {
        FreeBlock(mReleaseIconFile);
    }
    if (mWazaIconFile != 0) {
        FreeBlock(mWazaIconFile);
    }
}

void MenuPokemon::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 20, 0);
    OpenLineScrollSplit(gLineScrollMgr, 16);
    if (IsAnyMenuIconUsed(&mMenuIcons)) {
        CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuPokemon::IsMenuCloseDone() {
    return IsSubScreenFadedOut(this);
}

void MenuPokemon::OpenMenuIconSet(s32 setIndex) {
    s32 iconIndex;
    switch (setIndex) {
        case 12:
            iconIndex = FindMenuIcon(&mMenuIcons, 24);
            if (iconIndex == -1) {
                OpenMenuIcons(&mMenuIcons, 12, 0x116, -24, 0, 0);
            } else {
                ReopenPokemonMenuIcon(&mMenuIcons, iconIndex, 0x2000);
            }
            mChoice = -1;
            break;
        case 15:
            OpenMenuIcons(&mYesNoIcons, 15, 128, 96, 30, 0);
            mChoice = -1;
            break;
        case 13:
            iconIndex = FindMenuIcon(&mActionIcons, 13);
            if (iconIndex == -1) {
                OpenMenuIcons(&mActionIcons, 13, 128, 96, 0, 0);
            } else {
                ReopenPokemonMenuIcon(&mActionIcons, iconIndex, 0x5000);
            }
            mChoice = -1;
            break;
        case 18:
            iconIndex = FindMenuIcon(&mActionIcons, 34);
            if (iconIndex == -1) {
                OpenMenuIcons(&mActionIcons, 18, 128, 96, 0, 0);
            } else {
                ReopenPokemonMenuIcon(&mActionIcons, iconIndex, 0x5000);
            }
            mChoice = -1;
            break;
    }
}

void MenuPokemon::CloseMenuIconSet(s32 setIndex) {
    switch (setIndex) {
        case 12:
            CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            CloseMenuIcons(&mYesNoIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 13:
        case 18:
            CloseMenuIcons(&mActionIcons, 0, 6, 6, 2, 10, 5);
            break;
    }
}

s32 MenuPokemon::GetMenuPick(s32 x, s32 y) {
    if (IsAnyMenuIconUsed(&mMenuIcons)) {
        s32 iconKind = GetTouchedMenuIcon(&mMenuIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    if (IsAnyMenuIconUsed(&mYesNoIcons)) {
        s32 iconKind = GetTouchedMenuIcon(&mYesNoIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    if (IsAnyMenuIconUsed(&mActionIcons)) {
        s32 iconKind = GetTouchedMenuIcon(&mActionIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    return -1;
}

s32 MenuPokemon::UpdateScreen() {
    s32 iconKind;
    UpdateMenuIcons(&mYesNoIcons);
    UpdateMenuIcons(&mActionIcons);
    UpdatePokemonScroll(this);
    UpdatePartyCountObjs(this);
    if (mNextSpeciesNo != 214) {
        switch (mScrollState) {
            case 0:
                if (mNextSpeciesNo != 0) {
                    StartPokemonScroll(this, 3);
                } else {
                    StartPokemonScroll(this, 2);
                }
                break;
            case 1:
                if (mNextSpeciesNo != 0) {
                    mSpeciesNo = mNextSpeciesNo;
                    mSpecies = mNextSpecies;
                    PrintProfile();
                    PrintDescription();
                    SetupWazaIcons();
                    ShowPicture();
                    mScrollState = 4;
                    mTitleIcon.mState = 3;
                    mTitleIcon.mMoveTimer = 8;
                    mTitleIcon.mDelayTimer = 0;
                    CloseLineScrollSplit(gLineScrollMgr, 16);
                }
                mNextSpeciesNo = 214;
                mNextSpecies = 236;
                break;
        }
    }
    switch (mState) {
        case 0:
            if (IsSubScreenFadeDone(this) != 0) {
                mState = 1;
            }
            break;
        case 1:
            iconKind = -1;
            if (IsAnyMenuIconUsed(&mYesNoIcons)) {
                iconKind = GetPokemonIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (iconKind) {
                    case 14:
                        mChoice = 0;
                        mMenuFgm.Play(36);
                        CloseMenuIcons(&mYesNoIcons, (signed char) (u8) iconKind, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mChoice = 1;
                        mMenuFgm.Play(37);
                        CloseMenuIcons(&mYesNoIcons, (signed char) (u8) iconKind, 6, 6, 2, 10, 5);
                        break;
                }
            } else {
                if (IsAnyMenuIconOpen(&mMenuIcons)) {
                    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                        iconKind =
                            GetTouchedMenuIcon(&mMenuIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    } else if (GetPressedKeys(&gInputMgr->mInput) & 8) {
                        iconKind = 24;
                        mParams.mCloseRequested = 1;
                    } else if (GetPressedKeys(&gInputMgr->mInput) & 2) {
                        iconKind = 24;
                    }
                    if (iconKind != -1 && iconKind == 24) {
                        mChoice = 8;
                        mMenuFgm.Play(32);
                        CloseMenuIcons(&mMenuIcons, (signed char) (u8) iconKind, 6, 6, 2, 10, 5);
                        if (mMenuId == 16) {
                            mState = 4;
                            StartMenuClose();
                        }
                    }
                }
                if (IsAnyMenuIconOpen(&mActionIcons)) {
                    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                        iconKind =
                            GetTouchedMenuIcon(&mActionIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                        switch (iconKind) {
                            case 13:
                                mChoice = 6;
                                mMenuFgm.Play(35);
                                CloseMenuIcons(&mActionIcons, (signed char) (u8) iconKind, 6, 6, 2, 10, 5);
                                break;
                            case 34:
                                mChoice = 0;
                                mMenuFgm.Play(35);
                                CloseMenuIcons(&mActionIcons, (signed char) (u8) iconKind, 6, 6, 2, 10, 5);
                                StartMenuClose();
                                mState = 4;
                                break;
                        }
                    }
                }
            }
            break;
        case 4:
            if (IsMenuCloseDone() != 0) {
                if (mMenuId == 16) {
                    gModeMgr->func_v80(0);
                }
                mParams.mTitleIconX = 24;
                mParams.mTitleIconY = -32;
                return mReturnMenuId;
            }
            break;
    }
    return mMenuId;
}

void MenuPokemon::LoadBgs() {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock(GetPokemonMenuBufferSize(&file, 1));
    ReadFileData(&file, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mMesBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 32, 0x400);
    SetupBg(&mMesBg, bgDesc, 4, 0, 0);
    OpenCompressibleFile(&file, "menubg/poke_menu.dat");
    mListBgFile = AllocBlock(GetPokemonMenuBufferSize(&file, 1));
    ReadFileData(&file, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mListBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "poke_menuDesc");
    bgDesc->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 64, 0x800);
    SetupBg(&mListBg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock(GetPokemonMenuBufferSize(&file, 1));
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 128, 0x400);
    SetupBg(&mBackBg, bgDesc, 6, 0, 0);
    if (IsPokemonMenuFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuPokemon::PrintProfile() {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    s32 entryIndex = FindZukanPokemonEntry(&mZukanList, mSpeciesNo);
    u32 *pixels;
    u16 *text;
    s32 unused;
    FontHolder *holder;
    SetTextBuffer(&mTextPrinter, 16, 2, &mTextPixels);
    holder = gFontHolder;
    LoadPokemonMenuFontHolder(holder);
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    AppendNumberAt(AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40073, 0), textBuffer, 0xd4007e, 0),
                   textBuffer, entryIndex, 3, 1, 1);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
    pixels = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, pixels + 0x100);
    ClearTextBuffer(&mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40079);
    PrintText(&mTextPrinter, text);
    mTextPrinter.mPenX = 75;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mParams.mDetailsHidden == 0) {
        EnumInt typeSpecies = (EnumInt) mSpecies;
        text = GetKindText(gMessageTextMgr, 22,
                           gTypeNameTextIds[gPokemonDataTable->mEntries[(s32) typeSpecies].mRecord->mTypeIndex]);
        PrintText(&mTextPrinter, text);
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
        PrintText(&mTextPrinter, text);
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
    pixels = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, pixels + 0x200);
    ClearTextBuffer(&mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40075);
    PrintText(&mTextPrinter, text);
    if (IsZukanEntrySeenOnly(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 ||
        mParams.mDetailsHidden == 1) {
        mTextPrinter.mPenX = 75;
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
        PrintText(&mTextPrinter, text);
    } else if (mSpecies != 0 && gPokemonDataTable->mEntries[mSpecies].mRecord->mFieldParams->mWazaKind == 0) {
        mTextPrinter.mPenX = 75;
        text = GetKindText(gMessageTextMgr, 22, 0xd40056);
        PrintText(&mTextPrinter, text);
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
    pixels = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, pixels + 0x300);
    ClearTextBuffer(&mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40076);
    PrintText(&mTextPrinter, text);
    mTextPrinter.mPenX = 75;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mParams.mDetailsHidden == 0) {
        EnumInt lineTypeSpecies = (EnumInt) mSpecies;
        AppendMenuMessageAt(
            0, textBuffer,
            gLineTypeTextIds[gPokemonDataTable->mEntries[(s32) lineTypeSpecies].mRecord->mCaptureParams->mLineType], 1);
        PrintText(&mTextPrinter, textBuffer);
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
        PrintText(&mTextPrinter, text);
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
    pixels = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 10, 2, pixels + 0x400);
    if (mParams.mDetailsHidden == 0) {
        text = GetPokemonName(gMessageTextMgr, (u16) mSpeciesNo, 0);
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1fa0, mTextPrinter.mPixelsSize);
    FreeBlock(textBuffer);
}

static inline void ReopenPokemonMenuIcon(MenuIconGroup *group, s32 index, s32 startScale) {
    MenuIcon **slot = &group->mIcons[index];
    MenuIcon *icon = group->mIcons[index];
    if (icon != 0 && icon->mLoaded == 1) {
        icon->mState = 1;
    }
    if (*slot != 0) {
        SetMenuIconTimers(*slot, 8, 0);
    }
    if (*slot != 0) {
        SetMenuIconParked(*slot, 0);
    }
    if (*slot != 0) {
        SetMenuIconCopyParked(*slot, 1);
    }
    if (*slot != 0) {
        SetMenuIconAttrBits(*slot, 0x100);
    }
    if (*slot != 0) {
        StartMenuIconScale(*slot, startScale, 0x1000, -0x800);
    }
}

void MenuPokemon::PrintDescription() {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    u32 *pixels;
    u16 *text;
    s32 length;
    s32 dest;
    FontHolder *holder;
    SetTextBuffer(&mTextPrinter, 15, 2, mDescriptionTextPixels);
    holder = gFontHolder;
    LoadPokemonMenuFontHolder(holder);
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40014);
    PrintText(&mTextPrinter, text);
    length = AppendPokemonLimitCount(this, 0, textBuffer);
    length = AppendMenuMessageAt(length, textBuffer, 0xd40015, 0);
    AppendMenuMessageAt(AppendNumberAt(length, textBuffer, GetMenuLimitExceptPartner(this), 1, 0, 0), textBuffer,
                        0xd40016, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    length = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 32;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, length);
    pixels = mDescriptionTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 5, pixels + 0xf0);
    holder = gFontHolder;
    LoadPokemonMenuFontHolder(holder);
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mParams.mDetailsHidden == 0) {
        text = GetKindText(gMessageTextMgr, 20, mSpeciesNo);
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    length = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, length);
    FreeBlock(textBuffer);
}

void MenuPokemon::UpdateObjPositions() {
    Unk02082178A entry;
    s32 entryIndex;
    u8 j;
    for (j = 0; j < 3; j++) {
        if (mWazaIconObjs[j] != 0) {
            SetObjPosition(mWazaIconObjs[j], (j * 16 + 194) - mScrollX, 88);
        }
    }
    if (mSpeciesNo != 0) {
        entryIndex = FindZukanPokemonEntry(&mZukanList, mSpeciesNo);
        if (entryIndex != -1) {
            entry = ((Unk02082178A *) mZukanList.mPokemonEntries)[entryIndex];
            SetMenuPicturePosition(gMenuMgr, (entry.mUnk_00[5] + 67 - mScrollX) & 0x1ff, entry.mUnk_00[6] + 114);
        } else {
            SetMenuPicturePosition(gMenuMgr, (67 - mScrollX) & 0x1ff, 114);
        }
    }
}

void MenuPokemon::ShowPicture() {
    if (mState != 4) {
        ShowMenuPokemonPicture(gMenuMgr, mSpeciesNo, 0);
    }
}

void MenuPokemon::SetupWazaIcons() {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    u8 i;
    s32 j;
    s32 animId;
    s32 iconCount;
    s32 parked;
    ClearDataFile(&data);
    InitFile(&file);
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock(GetPokemonMenuBufferSize(&file, 1));
        ReadFileData(&file, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mWazaIconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        mWazaIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], desc, 4, 1);
        for (i = 1; i < 3; i++) {
            mWazaIconObjs[i] = new Obj(*mWazaIconObjs[0]);
        }
    }
    animId = -1;
    if (mSpecies != 0) {
        animId = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[mSpecies].mRecord->mFieldParams->mWazaKind);
    }
    if (animId != -1 && mParams.mDetailsHidden == 0 &&
        IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1) {
        iconCount = GetWazaIconCount(gPokemonDataTable, mSpecies);
        parked = 0;
        for (j = 0; j < 3; j++) {
            if (j < iconCount) {
                SetObjPosition(mWazaIconObjs[j], (j * 16 + 194) - mScrollX, 88);
                SetObjAnim(mWazaIconObjs[j], animId);
                RewindObjAnim(mWazaIconObjs[j]);
                SetObjParked(mWazaIconObjs[j], parked);
            } else {
                SetObjParked(mWazaIconObjs[j], 1);
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            SetObjParked(mWazaIconObjs[j], 1);
        }
    }
    if (IsPokemonMenuFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

static inline BOOL IsPokemonTapFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadPokemonTapFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsPokemonTapFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

static inline void LoadPokemonTapFontHolder(FontHolder *holder) {
    FontTableRow *fontRow;
    FontTableRow *candidate;
    FontData *font;
    CompressibleFile file;
    s32 i;
    s32 size;
    const char *widthFileName;
    const char *glyphFileName;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsPokemonTapFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
}

void LoadPartyCountObjs(MenuPokemon *owner) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    s32 count = 1;
    u8 i;
    ClearDataFile(&data);
    InitFile(&file);
    if (owner->mReleaseIconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_release.dat");
        owner->mReleaseIconFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
        ReadFileData(&file, owner->mReleaseIconFile, 0);
        DC_FlushRange(owner->mReleaseIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, owner->mReleaseIconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        owner->mCountObjs[0] = new Obj(0);
        SetObjDesc(owner->mCountObjs[0], desc, 2, 1);
        SetObjParked(owner->mCountObjs[0], 0);
        for (i = 1; i < 5; i++) {
            owner->mCountObjs[i] = new Obj(*owner->mCountObjs[0]);
        }
    }
    UpdatePartyCountObjs(owner);
    SetObjPosition(owner->mCountObjs[3], 29, 23);
    SetObjAnim(owner->mCountObjs[3], 10);
    SetObjPosition(owner->mCountObjs[4], 59, 37);
    SetObjAnim(owner->mCountObjs[4], 11);
    if (IsPokemonTapFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void UpdatePartyCountObjs(MenuPokemon *menu) {
    ModeMgr *modeMgr;
    s32 total;
    s32 count;
    s32 limit;
    s32 tens;
    s32 ones;
    if (menu->mCountObjs[0] != 0) {
        modeMgr = gModeMgr;
        total = CountMenuPartyExceptPartner(menu);
        count = total - modeMgr->GetReleaseCount(0);
        limit = GetMenuLimitExceptPartner(menu);
        if (menu->mShownCount != count) {
            menu->mShownCount = count;
            tens = count / 10;
            ones = count % 10;
            if (tens != 0) {
                SetObjPosition(menu->mCountObjs[0], 7, 12);
                SetObjAnim(menu->mCountObjs[0], tens);
                SetObjParked(menu->mCountObjs[0], 0);
            } else {
                SetObjParked(menu->mCountObjs[0], 1);
            }
            SetObjPosition(menu->mCountObjs[1], 19, 12);
            SetObjAnim(menu->mCountObjs[1], ones);
            if (count > limit) {
                menu->mCountObjs[0]->mPaletteOffset = 1;
                menu->mCountObjs[1]->mPaletteOffset = 1;
            } else {
                menu->mCountObjs[0]->mPaletteOffset = 0;
                menu->mCountObjs[1]->mPaletteOffset = 0;
            }
        }
        if (menu->mShownLimit != limit) {
            menu->mShownLimit = limit;
            SetObjPosition(menu->mCountObjs[2], 39, 32);
            SetObjAnim(menu->mCountObjs[2], limit);
        }
    }
}

void MenuPokemon::RequestMenuPokemonChange(s32 species, s32 speciesNo) {
    mNextSpecies = species;
    mNextSpeciesNo = speciesNo;
}

void UpdatePokemonScroll(MenuPokemon *menu) {
    switch (menu->mScrollState) {
        case 3:
            menu->mScrollX -= 32;
            if (menu->mScrollX <= 0) {
                menu->mScrollX += 0x200;
            }
            if (menu->mScrollX < 0x100) {
                menu->mScrollX = 0x100;
                menu->mSpeciesNo = menu->mNextSpeciesNo;
                menu->mSpecies = menu->mNextSpecies;
                menu->mNextSpeciesNo = 214;
                menu->mNextSpecies = 236;
                menu->PrintProfile();
                menu->PrintDescription();
                menu->SetupWazaIcons();
                menu->ShowPicture();
                menu->mScrollState = 4;
                menu->mTitleIcon.mState = 3;
                menu->mTitleIcon.mMoveTimer = 8;
                menu->mTitleIcon.mDelayTimer = 0;
                CloseLineScrollSplit(gLineScrollMgr, 16);
            }
            break;
        case 4:
            menu->mScrollX -= 32;
            if (menu->mScrollX < 0) {
                menu->mScrollX = 0;
                menu->mScrollState = 0;
            }
            break;
        case 2:
            menu->mScrollX -= 32;
            if (menu->mScrollX <= 0) {
                menu->mScrollX += 0x200;
            }
            if (menu->mScrollX < 0x100) {
                menu->mScrollX = 0x100;
                menu->mNextSpeciesNo = 214;
                menu->mNextSpecies = 236;
                menu->mScrollState = 1;
            }
            break;
    }
    QueueCallTwoArgs(gCallQueue, 128, menu->mScrollX & 0x1ff, 0);
}

void StartPokemonScroll(MenuPokemon *menu, s32 scrollState) {
    menu->mScrollState = scrollState;
    menu->mTitleIcon.mState = 4;
    menu->mTitleIcon.mMoveTimer = 8;
    menu->mTitleIcon.mDelayTimer = 0;
    OpenLineScrollSplit(gLineScrollMgr, 16);
}

s32 GetPokemonIconInput(MenuPokemon *menu, s32 x, s32 y) {
    s32 icon;
    if (IsAnyMenuIconOpen(&menu->mYesNoIcons)) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            icon = GetTouchedMenuIcon(&menu->mYesNoIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mYesNoIcons.mOpenTimer == 0) {
            if (GetPressedKeys(&gInputMgr->mInput) & 1) {
                return 14;
            }
            if (GetPressedKeys(&gInputMgr->mInput) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

MenuPokemonTap::MenuPokemonTap(const MenuParams &params, s32 menuId) : MenuPokemonBase(params) {
    s32 i;
    mNoPictureIconFile = 0;
    mWazaIconFile = 0;
    mNoPictureIconObj = 0;
    mMenuId = menuId;
    mSpeciesNo = 0;
    mSpecies = 0;
    mState = 0;
    for (i = 0; i < 3; i++) {
        mWazaIconObjs[i] = 0;
    }
    LoadZukanList(&mZukanList, 10);
    SetupSpeciesNo();
    SetupSpecies();
    LoadBgs();
    SetupWazaIcons();
    ShowPicture();
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[3].mFileName);
    SetObjPosition(&mTitleIcon.mObj, mParams.mTitleIconX, mParams.mTitleIconY);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 8;
    mTitleIcon.mDelayTimer = 0;
}

MenuPokemonTap::~MenuPokemonTap() {
    s32 i;
    if (mNoPictureIconObj != 0) {
        delete mNoPictureIconObj;
    }
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            delete mWazaIconObjs[i];
        }
    }
    if (mNoPictureIconFile != 0) {
        FreeBlock(mNoPictureIconFile);
    }
    if (mWazaIconFile != 0) {
        FreeBlock(mWazaIconFile);
    }
}

void MenuPokemonTap::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
    OpenLineScrollSplit(gLineScrollMgr, 16);
    if (IsAnyMenuIconUsed(&mMenuIcons)) {
        CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuPokemonTap::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadedOut(this) != 0 && IsAnyMenuIconUsed(&mMenuIcons) == 0) {
        return 1;
    }
    return 0;
}

void MenuPokemonTap::OpenMenuIconSet(s32 setIndex) {
    if (IsAnyMenuIconUsed(&mMenuIcons)) {
        CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
    mChoice = -1;
    mChoiceOpen = 1;
    mState = 1;
}

void MenuPokemonTap::CloseMenuIconSet(s32 setIndex) {
    CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    mState = 0;
}

s32 MenuPokemonTap::UpdateScreen() {
    s32 iconKind;
    switch (mState) {
        case 0:
            if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                mChoiceOpen = 0;
            }
            break;
        case 1:
            if (IsSubScreenFadeDone(this) != 0) {
                if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                    OpenMenuIcons(&mMenuIcons, 15, mParams.mIconOriginX, mParams.mIconOriginY, 30, 0);
                } else {
                    iconKind = GetPokemonTapIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    switch (iconKind) {
                        case 14:
                            mChoice = 0;
                            mMenuFgm.Play(36);
                            CloseMenuIcons(&mMenuIcons, (s8) (u8) iconKind, 6, 6, 2, 10, 5);
                            FadeOutMenuScreens(this, 0, 1, 10, 0);
                            gModeMgr->StopMenuTint(0);
                            gMenuMgr->mYesChosen = 1;
                            mState = 2;
                            break;
                        case 15:
                            mChoice = 1;
                            mMenuFgm.Play(37);
                            CloseMenuIcons(&mMenuIcons, (s8) (u8) iconKind, 6, 6, 2, 10, 5);
                            FadeOutMenuScreens(this, 0, 1, 10, 0);
                            mState = 2;
                            break;
                    }
                }
            }
            break;
        case 2:
            if (IsAnyMenuIconUsed(&mMenuIcons) == 0) {
                mChoiceOpen = 0;
                mState = 3;
            }
            break;
        case 3:
            if (IsMenuCloseDone() != 0) {
                mParams.mTitleIconX = 24;
                mParams.mTitleIconY = -32;
                return 2;
            }
            break;
    }
    return mMenuId;
}

void MenuPokemonTap::LoadBgs() {
    DataFile data;
    CompressibleFile file;
    u8 *bgDesc;
    s32 count = 1;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mMesBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 0x20, 0x400);
    SetupBg(&mMesBg, (BgDesc *) bgDesc, 4, 0, 0);
    OpenCompressibleFile(&file, "menubg/poke_menu.dat");
    mListBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mListBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "poke_menuDesc");
    ((BgDesc *) bgDesc)->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 0x40, 0x800);
    SetupBg(&mListBg, (BgDesc *) bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 0x80, 0x400);
    SetupBg(&mBackBg, (BgDesc *) bgDesc, 6, 0, 0);
    if (IsPokemonTapFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuPokemonTap::PrintProfile() {
    u32 *buf;
    u16 *textBuffer = (u16 *) AllocBlock(200);
    s32 entryIndex = FindZukanPokemonEntry(&mZukanList, mSpeciesNo);
    FontHolder *holder;
    EnumInt species;
    u16 *text;
    s32 length;
    SetTextBuffer(&mTextPrinter, 16, 2, &mTextPixels);
    holder = gFontHolder;
    LoadPokemonTapFontHolder(holder);
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    length = AppendMenuMessageAt(0, textBuffer, 0xd40073, 0);
    if (mParams.mDetailsHidden == 0) {
        AppendNumberAt(AppendMenuMessageAt(length, textBuffer, 0xd4007e, 0), textBuffer, entryIndex, 3, 1, 1);
    } else {
        AppendMenuMessageAt(length, textBuffer, 0xd40070, 1);
    }
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, buf + 0x100);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40079));
    mTextPrinter.mPenX = 75;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mParams.mDetailsHidden == 0) {
        species = (EnumInt) mSpecies;
        PrintText(&mTextPrinter,
                  GetKindText(gMessageTextMgr, 22,
                              gTypeNameTextIds[gPokemonDataTable->mEntries[species].mRecord->mTypeIndex]));
    } else {
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40070));
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, buf + 0x200);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40075));
    if (IsZukanEntrySeenOnly(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 ||
        mParams.mDetailsHidden == 1) {
        mTextPrinter.mPenX = 75;
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40070));
    } else {
        species = (EnumInt) mSpecies;
        if (gPokemonDataTable->mEntries[species].mRecord->mFieldParams->mWazaKind == 0) {
            mTextPrinter.mPenX = 75;
            PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40056));
        }
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, buf + 0x300);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40076));
    mTextPrinter.mPenX = 75;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mParams.mDetailsHidden == 0) {
        species = (EnumInt) mSpecies;
        AppendMenuMessageAt(0, textBuffer,
                            gLineTypeTextIds[gPokemonDataTable->mEntries[species].mRecord->mCaptureParams->mLineType],
                            1);
        PrintText(&mTextPrinter, textBuffer);
    } else {
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40070));
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 10, 2, buf + 0x400);
    if (mParams.mDetailsHidden == 0) {
        text = GetPokemonName(gMessageTextMgr, (u16) mSpeciesNo, 0);
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1fa0, mTextPrinter.mPixelsSize);
    FreeBlock(textBuffer);
}

void MenuPokemonTap::PrintDescription() {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    u32 *pixels;
    u16 *text;
    s32 length;
    s32 dest;
    FontHolder *holder;
    SetTextBuffer(&mTextPrinter, 15, 2, mDescriptionTextPixels);
    ClearTextBuffer(&mTextPrinter);
    text = GetKindText(gMessageTextMgr, 22, 0xd40014);
    PrintText(&mTextPrinter, text);
    length = AppendPokemonLimitCount(this, 0, textBuffer);
    length = AppendMenuMessageAt(length, textBuffer, 0xd40015, 0);
    AppendMenuMessageAt(AppendNumberAt(length, textBuffer, GetMenuLimitExceptPartner(this), 1, 0, 0), textBuffer,
                        0xd40016, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    length = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 32;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, length);
    pixels = mDescriptionTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 5, pixels + 0xf0);
    holder = gFontHolder;
    LoadPokemonTapFontHolder(holder);
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mParams.mDetailsHidden == 0) {
        text = GetKindText(gMessageTextMgr, 20, mSpeciesNo);
    } else {
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    length = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, dest, length);
    FreeBlock(textBuffer);
}

void MenuPokemonTap::ShowPicture() {
    if (mParams.mDetailsHidden != 0) {
        SetMenuPictureParked(gMenuMgr, 1);
        SetObjParked(mNoPictureIconObj, 0);
    } else {
        ShowMenuPokemonPicture(gMenuMgr, mSpeciesNo, 0);
        SetObjParked(mNoPictureIconObj, 1);
    }
}

void MenuPokemonTap::SetupWazaIcons() {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    s32 bufferCount = 1;
    s32 parked = 0;
    s32 iconCount;
    s32 animId;
    s32 i;
    u8 j;
    ClearDataFile(&data);
    InitFile(&file);
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * bufferCount);
        ReadFileData(&file, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mWazaIconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        mWazaIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], desc, 4, 1);
        for (j = 1; j < 3; j++) {
            mWazaIconObjs[j] = new Obj(*mWazaIconObjs[0]);
        }
    }
    EnumInt species = (EnumInt) mSpecies;
    animId = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[species].mRecord->mFieldParams->mWazaKind);
    if (animId != -1 && mParams.mDetailsHidden == 0 &&
        IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1) {
        iconCount = GetWazaIconCount(gPokemonDataTable, mSpecies);
        for (i = 0; i < 3; i++) {
            if (i < iconCount) {
                SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
                SetObjAnim(mWazaIconObjs[i], animId);
                RewindObjAnim(mWazaIconObjs[i]);
                SetObjParked(mWazaIconObjs[i], parked);
            } else {
                SetObjParked(mWazaIconObjs[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            SetObjParked(mWazaIconObjs[i], 1);
        }
    }
    if (mNoPictureIconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_unknown.dat");
        mNoPictureIconFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * bufferCount);
        ReadFileData(&file, mNoPictureIconFile, 0);
        DC_FlushRange(mNoPictureIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mNoPictureIconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        mNoPictureIconObj = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mNoPictureIconObj, desc, 1, 1);
        RewindObjAnim(mNoPictureIconObj);
        SetObjPriority(mNoPictureIconObj, 1);
        SetObjPosition(mNoPictureIconObj, 0, 210);
        SetObjParked(mNoPictureIconObj, 1);
    }
    if (IsPokemonTapFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

inline void *operator new(unsigned long size, FontData *place) {
    return place;
}

static inline BOOL IsNewEntryFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadNewEntryFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsNewEntryFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

void MenuPokemonTap::UpdateObjPositions() {
    u8 i;
    s32 entryIndex;
    Unk0207fe9cA entry;
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
        }
    }
    entryIndex = FindZukanPokemonEntry(&mZukanList, mParams.mNoInKind);
    if (entryIndex != -1) {
        entry = ((Unk0207fe9cA *) mZukanList.mPokemonEntries)[entryIndex];
        SetMenuPicturePosition(gMenuMgr, (entry.mUnk_00[5] + 67) & 0x1ff, entry.mUnk_00[6] + 114);
    } else {
        SetMenuPicturePosition(gMenuMgr, 67, 114);
    }
    if (mNoPictureIconObj != 0) {
        SetObjPosition(mNoPictureIconObj, 65, 80);
    }
}

void MenuPokemonTap::SetupSpeciesNo() {
    s32 memberCount;
    s32 i;
    s32 species;
    ChangeSelectedMember(this, 0);
    if (mMenuId == 14) {
        memberCount = CountPokemonMembers(gGameData->mParties);
        for (i = 0; i < memberCount; i++) {
            if (CountPokemonMembers(gGameData->mParties) != 0) {
                species = gGameData->mParties[0].mMembers[mMemberIndex].mData.mRecord.mPokemon.mSpecies;
            } else {
                species = 0;
            }
            if (mParams.mNoInKind == gPokemonDataTable->mEntries[species].mRecord->mSpeciesNo) {
                break;
            }
            ChangeSelectedMember(this, 1);
        }
        if (CountPokemonMembers(gGameData->mParties) != 0) {
            species = gGameData->mParties[0].mMembers[mMemberIndex].mData.mRecord.mPokemon.mSpecies;
        } else {
            species = 0;
        }
        mSpeciesNo = gPokemonDataTable->mEntries[species].mRecord->mSpeciesNo;
    } else {
        mSpeciesNo = mParams.mNoInKind;
    }
}

void MenuPokemonTap::SetupSpecies() {
    s32 species;
    if (mMenuId == 14) {
        if (CountPokemonMembers(gGameData->mParties) != 0) {
            species = gGameData->mParties[0].mMembers[mMemberIndex].mData.mRecord.mPokemon.mSpecies;
        } else {
            species = 0;
        }
        mSpecies = species;
    } else {
        mSpecies = mParams.mSpecies;
    }
}

s32 GetPokemonTapIconInput(MenuPokemonTap *menu, s32 x, s32 y) {
    s32 icon;
    if (IsAnyMenuIconOpen(&menu->mMenuIcons)) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            icon = GetTouchedMenuIcon(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mMenuIcons.mOpenTimer == 0) {
            if (GetPressedKeys(&gInputMgr->mInput) & 1) {
                return 14;
            }
            if (GetPressedKeys(&gInputMgr->mInput) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

MenuPokemonNewEntry::MenuPokemonNewEntry(const MenuParams &params) : MenuPokemonBase(params) {
    s32 i;
    mWazaIconFile = 0;
    for (i = 0; i < 3; i++) {
        mWazaIconObjs[i] = 0;
    }
    LoadZukanList(&mZukanList, 10);
    LoadBgs();
    SetupWazaIcons();
    ShowPicture();
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[3].mFileName);
    SetObjPosition(&mTitleIcon.mObj, mParams.mTitleIconX, mParams.mTitleIconY);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 8;
    mTitleIcon.mDelayTimer = 0;
}

MenuPokemonNewEntry::~MenuPokemonNewEntry() {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            delete mWazaIconObjs[i];
        }
    }
    if (mWazaIconFile != 0) {
        FreeBlock(mWazaIconFile);
    }
}

void MenuPokemonNewEntry::LoadBgs() {
    DataFile data;
    CompressibleFile file;
    u8 *bgDesc;
    s32 count = 1;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mMesBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 0x20, 0x400);
    SetupBg(&mMesBg, (BgDesc *) bgDesc, 4, 0, 0);
    OpenCompressibleFile(&file, "menubg/poke_menu.dat");
    mListBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mListBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "poke_menuDesc");
    ((BgDesc *) bgDesc)->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 0x40, 0x800);
    SetupBg(&mListBg, (BgDesc *) bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 0x80, 0x400);
    SetupBg(&mBackBg, (BgDesc *) bgDesc, 6, 0, 0);
    if (IsNewEntryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuPokemonNewEntry::PrintProfile() {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    s32 entryIndex = FindZukanPokemonEntry(&mZukanList, mParams.mNoInKind);
    FontHolder *holder;
    SetTextBuffer(&mTextPrinter, 16, 2, &mTextPixels);
    holder = LoadNewEntryFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    AppendNumberAt(AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40073, 0), textBuffer, 0xd4007e, 0),
                   textBuffer, entryIndex, 3, 1, 1);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 16, 2, (u32 *) &mTextPixels + 0x100);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40079));
    mTextPrinter.mPenX = 75;
    EnumInt typeSpecies = (EnumInt) mParams.mSpecies;
    PrintText(&mTextPrinter,
              GetKindText(gMessageTextMgr, 22,
                          gTypeNameTextIds[gPokemonDataTable->mEntries[typeSpecies].mRecord->mTypeIndex]));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 3, 1);
    SetTextBuffer(&mTextPrinter, 16, 2, (u32 *) &mTextPixels + 0x200);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40075));
    EnumInt wazaSpecies = (EnumInt) mParams.mSpecies;
    if (gPokemonDataTable->mEntries[wazaSpecies].mRecord->mFieldParams->mWazaKind == 0) {
        mTextPrinter.mPenX = 75;
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40056));
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 16, 2, (u32 *) &mTextPixels + 0x300);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40076));
    EnumInt lineTypeSpecies = (EnumInt) mParams.mSpecies;
    AppendMenuMessageAt(
        0, textBuffer,
        gLineTypeTextIds[gPokemonDataTable->mEntries[lineTypeSpecies].mRecord->mCaptureParams->mLineType], 1);
    mTextPrinter.mPenX = 75;
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 10, 2, (u32 *) &mTextPixels + 0x400);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetPokemonName(gMessageTextMgr, mParams.mNoInKind, 0));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1fa0, mTextPrinter.mPixelsSize);
    FreeBlock(textBuffer);
}

void MenuPokemonNewEntry::PrintDescription() {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    u32 *printedPixels;
    u16 pixelsSize;
    s32 dest;
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 15, 2, mDescriptionTextPixels);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd4007f));
    AppendNumberAt(0, textBuffer, mZukanList.mCapturedCount, 3, 0, 1);
    mTextPrinter.mPenX = 95;
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    printedPixels = mTextPrinter.mPixels;
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20;
    QueueCallThreeArgs(gCallQueue, 111, (s32) printedPixels, dest, pixelsSize);
    pixels = mDescriptionTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 5, pixels + 0xf0);
    u16 *text = GetKindText(gMessageTextMgr, 20, mParams.mNoInKind);
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    printedPixels = mTextPrinter.mPixels;
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0;
    QueueCallThreeArgs(gCallQueue, 111, (s32) printedPixels, dest, pixelsSize);
    FreeBlock(textBuffer);
}

void MenuPokemonNewEntry::UpdateObjPositions() {
    u8 i;
    s32 entryIndex;
    Unk0207fe9cA entry;
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
        }
    }
    entryIndex = FindZukanPokemonEntry(&mZukanList, mParams.mNoInKind);
    if (entryIndex != -1) {
        entry = ((Unk0207fe9cA *) mZukanList.mPokemonEntries)[entryIndex];
        SetMenuPicturePosition(gMenuMgr, (entry.mUnk_00[5] + 67) & 0x1ff, entry.mUnk_00[6] + 114);
    } else {
        SetMenuPicturePosition(gMenuMgr, 67, 114);
    }
}

void MenuPokemonNewEntry::ShowPicture() {
    ShowMenuPokemonPicture(gMenuMgr, mParams.mNoInKind, 0);
}

void MenuPokemonNewEntry::SetupWazaIcons() {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    s32 bufferCount = 1;
    s32 iconCount;
    s32 animId;
    s32 i;
    u8 j;
    ClearDataFile(&data);
    InitFile(&file);
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * bufferCount);
        ReadFileData(&file, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mWazaIconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        mWazaIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], desc, 4, 1);
        for (j = 1; j < 3; j++) {
            mWazaIconObjs[j] = new Obj(*mWazaIconObjs[0]);
        }
    }
    EnumInt species = (EnumInt) mParams.mSpecies;
    animId = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[(s32) species].mRecord->mFieldParams->mWazaKind);
    i = 0;
    if (animId != -1) {
        iconCount = GetWazaIconCount(gPokemonDataTable, mParams.mSpecies);
        for (i = 0; i < 3; i++) {
            if (i < iconCount) {
                SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
                SetObjAnim(mWazaIconObjs[i], animId);
                RewindObjAnim(mWazaIconObjs[i]);
                SetObjParked(mWazaIconObjs[i], 0);
            } else {
                SetObjParked(mWazaIconObjs[i], 1);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            SetObjParked(mWazaIconObjs[i], 1);
        }
    }
    if (IsNewEntryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

MenuYakumono::MenuYakumono(const MenuParams &params) : MenuPokemonBase(params) {
    s32 i;
    mWazaIconFile = 0;
    for (i = 0; i < 12; i++) {
        mWazaIconObjs[i] = 0;
    }
    LoadZukanList(&mZukanList, 12);
    LoadBgs();
    SetupWazaIcons();
    ShowPicture();
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[3].mFileName);
    SetObjPosition(&mTitleIcon.mObj, mParams.mTitleIconX, mParams.mTitleIconY);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 8;
    mTitleIcon.mDelayTimer = 0;
}

MenuYakumono::~MenuYakumono() {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (mWazaIconObjs[i] != 0) {
            delete mWazaIconObjs[i];
        }
    }
    if (mWazaIconFile != 0) {
        FreeBlock(mWazaIconFile);
    }
}

s32 MenuYakumono::UpdateScreen() {
    s32 iconKind;
    if (IsAnyMenuIconUsed(&mMenuIcons)) {
        iconKind = GetPokemonBaseIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        switch (iconKind) {
            case 14:
                mChoice = 0;
                mMenuFgm.Play(36);
                CloseMenuIcons(&mMenuIcons, (s8) (u8) iconKind, 6, 6, 2, 10, 5);
                break;
            case 15:
                mChoice = 1;
                mMenuFgm.Play(37);
                CloseMenuIcons(&mMenuIcons, (s8) (u8) iconKind, 6, 6, 2, 10, 5);
                break;
        }
    } else {
        mChoiceOpen = 0;
    }
    return 19;
}

void MenuYakumono::LoadBgs() {
    DataFile data;
    CompressibleFile file;
    u8 *bgDesc;
    s32 count = 1;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mMesBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 0x20, 0x400);
    SetupBg(&mMesBg, (BgDesc *) bgDesc, 4, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_yaku.dat");
    mListBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mListBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_yakuDesc");
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 0x40, 0x800);
    SetupBg(&mListBg, (BgDesc *) bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock((((GetFileDataSize(&file) >> 2) + 1) << 2) * count);
    ReadFileData(&file, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mBackBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 0x80, 0x400);
    SetupBg(&mBackBg, (BgDesc *) bgDesc, 6, 0, 0);
    if (IsNewEntryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuYakumono::PrintProfile() {
    u32 *buf;
    FontHolder *holder;
    SetTextBuffer(&mTextPrinter, 14, 4, &mTextPixels);
    holder = LoadNewEntryFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 1, 14, 15);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40004));
    PrintTextNewline(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40005));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    EnumInt labelSize = (EnumInt) mTextPrinter.mPixelsSize;
    u32 labelDest = GetBlockOffset(GetBgCharsBlock(&mListBg)) + 0x1560;
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, labelDest, (u16) labelSize);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 13, 2, buf + 0x1c0);
    holder = LoadNewEntryFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    EnumInt yakumonoIndex = (EnumInt) mParams.mNoInKind;
    PrintTextCentered(&mTextPrinter,
                      GetKindText(gMessageTextMgr, 1, gYakumonoCsv->mYakumono[(s32) yakumonoIndex].mNameTextId));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    EnumInt nameSize = (EnumInt) mTextPrinter.mPixelsSize;
    u32 nameDest = GetBlockOffset(GetBgCharsBlock(&mListBg)) + 0x1c60;
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, nameDest, (u16) nameSize);
}

static inline u32 GetYakumonoMenuBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsYakumonoMenuFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadYakumonoMenuFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsYakumonoMenuFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

void MenuYakumono::PrintDescription() {
    FontHolder *holder;
    u32 *printedPixels;
    u16 pixelsSize;
    u16 *text;
    u32 *pixels;
    MapParams *mapParams = GetYakumonoMapMgrRecord(mParams.mMapId);
    SetTextBuffer(&mTextPrinter, 15, 2, mDescriptionTextPixels);
    holder = LoadYakumonoMenuFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    text = GetKindText(gMessageTextMgr, 5, mapParams->mNameTextIndex);
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    printedPixels = mTextPrinter.mPixels;
    pixelsSize = mTextPrinter.mPixelsSize;
    QueueYakumonoTextChars((s32) printedPixels, pixelsSize, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20);
    pixels = mDescriptionTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 5, pixels + 0xf0);
    holder = LoadYakumonoMenuFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    EnumInt yakumonoIndex = (EnumInt) mParams.mNoInKind;
    text = GetKindText(gMessageTextMgr, 2, gYakumonoCsv->mYakumono[yakumonoIndex].mDescriptionTextId);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    printedPixels = mTextPrinter.mPixels;
    pixelsSize = mTextPrinter.mPixelsSize;
    QueueYakumonoTextChars((s32) printedPixels, pixelsSize, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0);
}

void MenuYakumono::UpdateObjPositions() {
    s32 i;
    s32 entryIndex;
    Unk0207e270A entry;
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            SetObjPosition(mWazaIconObjs[i], i * 30 + 154, 95);
        }
    }
    entryIndex = FindZukanYakumonoEntry(&mZukanList, mParams.mNoInKind);
    if (entryIndex != -1) {
        entry = ((Unk0207e270A *) mZukanList.mYakumonoEntries)[entryIndex];
        SetMenuPicturePosition(gMenuMgr, (entry.mUnk_00[2] + 63) & 0x1ff, entry.mUnk_00[3] + 106);
    } else {
        SetMenuPicturePosition(gMenuMgr, 63, 106);
    }
}

void MenuYakumono::ShowPicture() {
    ShowMenuYakumonoPicture(gMenuMgr, mParams.mNoInKind, 0);
}

void MenuYakumono::SetupWazaIcons() {
    DataFile data;
    CompressibleFile file;
    MenuYakumonoWazaKinds wazaKinds;
    u8 amounts[4];
    u8 *desc;
    s32 count = 1;
    s32 i;
    s32 j;
    s32 animId;
    u8 wazaKind;
    u8 amount;
    ClearDataFile(&data);
    InitFile(&file);
    wazaKinds = gEmptyWazaKinds;
    __clear(amounts, 4);
    i = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            wazaKind = GetMenuYakumonoRow((EnumInt) mParams.mNoInKind)->mRequirements[i].mRequiredAmounts[j].mId;
            amount = GetMenuYakumonoRow((EnumInt) mParams.mNoInKind)->mRequirements[i].mRequiredAmounts[j].mAmount;
            if (wazaKind != 0) {
                for (s32 k = 0; k < 4; k++) {
                    if (wazaKinds.mWazaKinds[k] == 50) {
                        wazaKinds.mWazaKinds[k] = wazaKind;
                        amounts[k] = amount;
                        break;
                    } else if (wazaKinds.mWazaKinds[k] == wazaKind) {
                        if (amounts[k] > amount) {
                            amounts[k] = amount;
                        }
                        break;
                    }
                }
            }
        }
    }
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock(GetYakumonoMenuBufferSize(&file, count));
        ReadFileData(&file, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mWazaIconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        mWazaIconObjs[0] = new (::operator new(0x4c)) Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], desc, 4, 1);
        RewindObjAnim(mWazaIconObjs[0]);
        for (i = 1; i < 12; i++) {
            mWazaIconObjs[i] = new (::operator new(0x4c)) Obj(*mWazaIconObjs[0]);
        }
    }
    for (i = 0; i < 4; i++) {
        animId = LookupWazaKindAnim(this, wazaKinds.mWazaKinds[i]);
        for (j = 0; j < 3; j++) {
            if (animId != -1 && wazaKinds.mWazaKinds[i] != 50 && j < amounts[i]) {
                SetObjPosition(mWazaIconObjs[j + i * 3], j * 30 + 154, 95);
                SetObjAnim(mWazaIconObjs[j + i * 3], animId);
                SetObjParked(mWazaIconObjs[j + i * 3], 0);
            } else {
                SetObjParked(mWazaIconObjs[j + i * 3], 1);
            }
        }
    }
    if (IsYakumonoMenuFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

s32 GetPokemonBaseIconInput(MenuPokemonBase *menu, u16 x, u16 y) {
    if (IsAnyMenuIconOpen(&menu->mMenuIcons) != 0) {
        u8 icon;
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = GetTouchedMenuIcon(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (menu->mMenuIcons.mOpenTimer == 0) {
                if ((GetPressedKeys(&gInputMgr->mInput) & 1) != 0) {
                    return 14;
                }
                if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return -1;
}

MenuFile::MenuFile(const MenuParams &params)
    : MenuBase(params), mPageBgFile(0), mListBgFile(0), mDetailBgFile(0), mMesBgFile(0), mPageBg(0), mListBg(0),
      mDetailBg(0), mMesBg(0) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    s32 count = 1;
    s32 i;
    mUnk_7fc0 = 0;
    mRepeatKeys = 0;
    mRepeatedKeys = 0;
    mRepeatTimer = 60;
    mListKind = 1;
    mListFilter = 46;
    mPageState = 1;
    mNextPageState = 1;
    mPage = 0;
    mNextPage = 1;
    mListScrollX = 0;
    mDetailScrollX = 0;
    mPickedButton = -1;
    mLastListAction = -1;
    mScroll = 0;
    mListCount = 0;
    mRow = 0;
    mDetailPage = 0;
    mDetailSlideState = 0;
    mListSlideState = 0;
    mDetailMovesRemaining = 2;
    mState = 0;
    mUnk_81aa = 0;
    mUnk_81ab = 0;
    mDeoxysForm = 0;
    mClosePending = 0;
    mUnk_81ae = 0;
    mShowsPokemon = 1;
    mArrowHeld = 0;
    ClearDataFile(&data);
    InitFile(&file);
    mListKind = gMenuMgr->mListKind;
    mListFilter = gMenuMgr->mListFilter;
    LoadZukanList(&mListData, 10);
    BuildFileList();
    SetSubVisiblePlanes(this, 31);
    OpenCompressibleFile(&file, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock(GetYakumonoMenuBufferSize(&file, count));
    ReadFileData(&file, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mMesBgFile, GetFileDataSize(&file));
    desc = FindDataFileEntry(&data, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 32, 0x400);
    SetupBg(&mMesBg, (BgDesc *) desc, 4, 0, 0);
    mDetailBgFile = 0;
    LoadFileDetailBg();
    OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
    mWazaIconFile = AllocBlock(GetYakumonoMenuBufferSize(&file, count));
    ReadFileData(&file, mWazaIconFile, 0);
    DC_FlushRange(mWazaIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mWazaIconFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    mWazaIconObjs[0] = new (::operator new(0x4c)) Obj(32);
    SetObjDesc(mWazaIconObjs[0], desc, 4, 1);
    SetObjParked(mWazaIconObjs[0], 1);
    for (i = 1; i < 3; i++) {
        mWazaIconObjs[i] = new (::operator new(0x4c)) Obj(*mWazaIconObjs[0]);
        SetObjParked(mWazaIconObjs[i], 1);
    }
    ShowSelectedPicture();
    ShowSelectedWazaIcons();
    PlaceDetailObjs();
    SetBgHandleBg(*this, 2);
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[10].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    mTitleIcon.mMoveTimer = 4;
    mTitleIcon.mDelayTimer = 0;
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    LoadFileScreen();
    gModeMgr->SetMenuPriorityLimitRaised(0, 0);
    AddStat(gPlayStats, 0x1100000f, 1);
    StopLineScrollsOfKind(gLineScrollMgr, 16, LINE_SCROLL_TYPE_SPLIT);
    SetupLineScrollSplit(gLineScrollMgr, 16, 18, 3, 127);
    if (IsYakumonoMenuFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

MenuFile::~MenuFile() {
    s32 i;
    SetMenuPictureParked(gMenuMgr, 1);
    ReleaseMenuPicture(gMenuMgr);
    for (i = 0; i < 3; i++) {
        WhitePaletteCursorObj *cursor = mCursors[i];
        if (cursor != 0) {
            delete cursor;
            mCursors[i] = 0;
        }
    }
    for (i = 0; i < 7; i++) {
        if (mCheckObjs[i] != 0) {
            delete mCheckObjs[i];
            mCheckObjs[i] = 0;
        }
    }
    for (i = 15; i >= 0; i--) {
        if (mPageButtons[i] != 0) {
            delete mPageButtons[i];
            mPageButtons[i] = 0;
        }
    }
    for (i = 13; i >= 0; i--) {
        if (mLabelObjs[i] != 0) {
            delete mLabelObjs[i];
            mLabelObjs[i] = 0;
        }
    }
    for (i = 9; i >= 0; i--) {
        if (mPageIconObjs[i] != 0) {
            delete mPageIconObjs[i];
            mPageIconObjs[i] = 0;
        }
    }
    MenuIcon *icon = mUnk_7fc0;
    if (icon != 0) {
        if (icon != 0) {
            icon->~MenuIcon();
            ::operator delete(icon);
        }
        mUnk_7fc0 = 0;
    }
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            delete mWazaIconObjs[i];
            mWazaIconObjs[i] = 0;
        }
    }
    if (mArrowFile != 0) {
        FreeBlock(mArrowFile);
    }
    if (mCheckFile != 0) {
        FreeBlock(mCheckFile);
    }
    if (mButtonFile != 0) {
        FreeBlock(mButtonFile);
    }
    if (mLabelFile != 0) {
        FreeBlock(mLabelFile);
    }
    if (mPageIconFile != 0) {
        FreeBlock(mPageIconFile);
    }
    if (mWazaIconFile != 0) {
        FreeBlock(mWazaIconFile);
    }
    if (mPageBgFile != 0) {
        FreeBlock(mPageBgFile);
    }
    if (mListBgFile != 0) {
        FreeBlock(mListBgFile);
    }
    if (mDetailBgFile != 0) {
        FreeBlock(mDetailBgFile);
    }
    if (mMesBgFile != 0) {
        FreeBlock(mMesBgFile);
    }
    DeactivateBgHandle(*this);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    QueueCallOneArg(gCallQueue, 86, 1);
    QueueCallTwoArgs(gCallQueue, 97, 0, 0);
    QueueCallTwoArgs(gCallQueue, 128, 0, 0);
    QueueCallTwoArgs(gCallQueue, 129, 0, 0);
    gModeMgr->SetMenuPriorityLimitRaised(0, 1);
    StopLineScrollsOfKind(gLineScrollMgr, 16, LINE_SCROLL_TYPE_SPLIT);
    SetupLineScrollSplit(gLineScrollMgr, 16, 8, 7, 127);
}

s32 MenuFile::UpdateMenu() {
    UpdateMenuTitleIcon(&mTitleIcon);
    UpdateFileKeyRepeat();
    switch (mState) {
        case 0:
            CloseLineScrollSplit(gLineScrollMgr, 16);
            PrintSelectedDetail();
            PrintFileTitle();
            PrintFileRows();
            FadeInMenuScreens(this, 10);
            mState = 4;
            break;
        case 4:
            UpdateListSlide();
            UpdateDetailSlide();
            RefreshFileListMarks();
            PlaceDetailObjs();
            UpdatePageState();
            if (mClosePending == 1) {
                if (IsMenuCloseDone() != 0) {
                    mParams.mTitleIconX = 24;
                    mParams.mTitleIconY = -32;
                    return 3;
                }
            }
            break;
    }
    return 10;
}

void MenuFile::StartMenuClose() {
    FadeOutMenuScreens(this, 1, 1, 10, 0);
    OpenLineScrollSplit(gLineScrollMgr, 16);
}

static inline YakumonoRow *GetMenuYakumonoRow(EnumInt yakumonoIndex) {
    return &gYakumonoCsv->mYakumono[yakumonoIndex];
}

s32 MenuFile::IsMenuCloseDone() {
    return IsSubScreenFadeDone(this);
}

s32 MenuFile::GetMenuPick(s32 x, s32 y) {
    MenuFilePageLayout *layout = &gFilePageLayouts[mPage];
    s32 i;
    if (layout != 0) {
        for (i = 0; i < layout->mButtonCount; i++) {
            if (mPageButtons[i]->mObj.mTouchEnabled != 0) {
                if (mParams.mCloseRequested != 0) {
                    return 0;
                }
                if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                    if (IsPointInTouchArea(&mPageButtons[i]->mObj, x, y) != 0) {
                        return i;
                    }
                } else if (GetPressedKeys(&gInputMgr->mInput) & 8) {
                    mParams.mCloseRequested = 1;
                    return 0;
                } else if (GetPressedKeys(&gInputMgr->mInput) & 2) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

void MenuFile::vfunc_2() {
    DataFile data;
    CompressibleFile file;
    u8 *bgDesc;
    s32 count = 1;
    ClearDataFile(&data);
    InitFile(&file);
    QueueCallThreeArgs(gCallQueue, 39, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 74, 1, 0, 1, 4);
    OpenCompressibleFile(&file, "menubg/menu_zukan3.dat");
    if (mListBgFile == 0) {
        mListBgFile = AllocBlock(GetYakumonoMenuBufferSize(&file, count));
    }
    ReadFileData(&file, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mListBgFile, GetFileDataSize(&file));
    bgDesc = FindDataFileEntry(&data, "menu_zukan3Desc");
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 2, 0x2c00, 32, 0x800);
    SetupBg(&mListBg, (BgDesc *) bgDesc, 2, 0, 0);
    QueueCallOneArg(gCallQueue, 87, 3);
    if (IsYakumonoMenuFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

static inline void QueueYakumonoTextChars(s32 pixels, u16 size, s32 dest) {
    QueueCallThreeArgs(gCallQueue, 111, pixels, dest, size);
}

static inline MapParams *GetYakumonoMapMgrRecord(s32 mapIndex) {
    return &gMapMgr->mMapParams[mapIndex];
}

void MenuFile::ReleaseBg() {
    QueueCallThreeArgs(gCallQueue, 39, 1, 5, 1);
    QueueCallFourArgs(gCallQueue, 76, 2, 0, 1, 4);
    reg_G2_BG1OFS = 0;
    QueueCallOneArg(gCallQueue, 87, 1);
}

void MenuFile::UpdateFileKeyRepeat() {
    u16 heldKeys = GetHeldKeys(&gInputMgr->mInput) & 0x40f0;
    if (mRepeatKeys != heldKeys) {
        mRepeatedKeys = heldKeys;
        mRepeatTimer = 60;
    } else {
        mRepeatTimer--;
        if (mRepeatTimer == 0) {
            mRepeatedKeys = heldKeys;
            mRepeatTimer = 3;
        } else {
            mRepeatedKeys = 0;
        }
    }
    mRepeatKeys = heldKeys;
}

s32 MenuFile::GetTouchedFileCursor() {
    u16 touchX = gInputMgr->mInput.mTouchX;
    u16 touchY = gInputMgr->mInput.mTouchY;
    s32 i;
    if ((mArrowHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000)) ||
        (mArrowHeld != 0 && (GetHeldKeys(&gInputMgr->mInput) & 0x4000))) {
        for (i = 0; i < 2; i++) {
            if (IsPointInTouchArea(&mCursors[i]->mCursorObj, touchX, touchY)) {
                mArrowHeld = 1;
                return i;
            }
        }
        mArrowHeld = 0;
    }
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) && IsPointInTouchArea(&mCursors[2]->mCursorObj, touchX, touchY)) {
        return 2;
    }
    return -1;
}

s32 MenuFile::GetFileKeyInput() {
    if (GetHeldKeys(&gInputMgr->mInput) & 0x40) {
        if (mRow != 0) {
            return 5;
        }
        if (mScroll != 0) {
            return 3;
        }
    } else if (GetHeldKeys(&gInputMgr->mInput) & 0x80) {
        if (mRow < 6) {
            return 5;
        }
        if (mScroll + 7 < mListCount) {
            return 4;
        }
    } else if (GetHeldKeys(&gInputMgr->mInput) & 0x20) {
        if (mScroll != 0) {
            return 7;
        }
    } else if (GetHeldKeys(&gInputMgr->mInput) & 0x10) {
        if (mScroll + 7 < mListCount) {
            return 6;
        }
    }
    return -1;
}

static inline BOOL IsFileScreenFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetFileScreenBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void MenuFile::LoadFileScreen() {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    u8 *desc;
    s32 i;
    ZukanIcon *icon;
    WhitePaletteCursorObj *cursor;
    ClearDataFile(&data);
    InitFile(&file);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    QueueCallTwoArgs(gCallQueue, 96, 0, 4);
    OpenCompressibleFile(&file, "menubg/menu_zukan2.dat");
    mPageBgFile = AllocBlock(GetFileScreenBufferSize(&file, 1));
    ReadFileData(&file, mPageBgFile, 0);
    DC_FlushRange(mPageBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mPageBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_zukan2Desc");
    SetBgScreenEntryCount(&mPageBg, 0x400);
    SetBgScreenMap(&mPageBg, &mPageScreenMap);
    InitBg(&mPageBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mPageBg, bgDesc, 1, 0, 0);
    QueueCallOneArg(gCallQueue, 86, 1);
    ActivateBgHandle(*this);
    OpenCompressibleFile(&file, "menu/icon_zukanmoji.dat");
    mLabelFile = AllocBlock(GetFileScreenBufferSize(&file, 1));
    ReadFileData(&file, mLabelFile, 0);
    DC_FlushRange(mLabelFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mLabelFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    mLabelObjs[0] = new Obj(0x2800);
    SetObjDesc(mLabelObjs[0], desc, 1, 1);
    SetObjPosition(mLabelObjs[0], 0, 200);
    SetObjPriority(mLabelObjs[0], 1);
    OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
    mPageIconFile = AllocBlock(GetFileScreenBufferSize(&file, 1));
    ReadFileData(&file, mPageIconFile, 0);
    DC_FlushRange(mPageIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mPageIconFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    mPageIconObjs[0] = new Obj(0x2800);
    SetObjDesc(mPageIconObjs[0], desc, 4, 1);
    SetObjPosition(mPageIconObjs[0], 0, 200);
    SetObjPriority(mPageIconObjs[0], 1);
    SetObjParked(mPageIconObjs[0], 0);
    OpenCompressibleFile(&file, "menu/icon_zukanbase.dat");
    mButtonFile = AllocBlock(GetFileScreenBufferSize(&file, 1));
    ReadFileData(&file, mButtonFile, 0);
    DC_FlushRange(mButtonFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mButtonFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    icon = new ZukanIcon();
    mPageButtons[0] = icon;
    InitZukanIcon(mPageButtons[0], desc, 7);
    SetZukanIconPosition(mPageButtons[0], 0, 200);
    i = 1;
    mPageButtons[0]->mObj.mTouchEnabled = 1;
    for (; i < 16; i++) {
        if (i < 14) {
            mLabelObjs[i] = new Obj(*mLabelObjs[0]);
            SetObjPosition(mLabelObjs[i], 0, 200);
            SetObjAnim(mLabelObjs[i], i);
        }
        if (i < 11 && i > 1) {
            mPageIconObjs[i - 1] = new Obj(*mPageIconObjs[0]);
            SetObjPosition(mPageIconObjs[i - 1], 0, 200);
            SetObjAnim(mPageIconObjs[i - 1], i - 1);
        }
        icon = new ZukanIcon(*mPageButtons[0]);
        mPageButtons[i] = icon;
        SetZukanIconPosition(mPageButtons[i], 0, 200);
    }
    OpenCompressibleFile(&file, "menu/icon_check.dat");
    mCheckFile = AllocBlock(GetFileScreenBufferSize(&file, 1));
    ReadFileData(&file, mCheckFile, 0);
    DC_FlushRange(mCheckFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mCheckFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    mCheckObjs[0] = new Obj(0);
    SetObjDesc(mCheckObjs[0], desc, 1, 1);
    SetObjParked(mCheckObjs[0], 1);
    for (i = 1; i < 7; i++) {
        mCheckObjs[i] = new Obj(*mCheckObjs[0]);
    }
    OpenCompressibleFile(&file, "menu/icon_zukanarrow.dat");
    mArrowFile = AllocBlock(GetFileScreenBufferSize(&file, 1));
    ReadFileData(&file, mArrowFile, 0);
    DC_FlushRange(mArrowFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mArrowFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    cursor = new WhitePaletteCursorObj(0x800);
    mCursors[0] = cursor;
    InitCursorObj(&mCursors[0]->mCursorObj, desc, 0, -2, 2, 1, 1);
    SetCursorObjAnim(&mCursors[0]->mCursorObj, 0);
    SetTouchObjArea(&mCursors[0]->mCursorObj, TOUCH_AREA_AT_OBJ, 0, 0, 0x26, 0x14);
    for (i = 1; i < 3; i++) {
        cursor = new WhitePaletteCursorObj(mCursors[0]->mCursorObj);
        mCursors[i] = cursor;
        SetCursorObjAnim(&mCursors[i]->mCursorObj, i * 2);
        if (i == 2) {
            SetTouchObjArea(&mCursors[i]->mCursorObj, TOUCH_AREA_ON_SCREEN, 8, 32, 0xa0, 0x8e);
        } else if (i == 1) {
            SetTouchObjArea(&mCursors[i]->mCursorObj, TOUCH_AREA_AT_OBJ, 0, 0, 0x26, 0x14);
            CreateCursorObjShadow(&mCursors[i]->mCursorObj, 0, 2, -1);
        }
    }
    RefreshFileListMarks();
    if (IsFileScreenFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuFile::UpdatePageState() {
    switch (mPageState) {
        case 0:
            break;
        case 1:
            StartPageSlideIn();
            break;
        case 2:
            break;
        case 3:
            WaitPageSlideIn();
            break;
        case 4:
            UpdatePageInput();
            break;
        case 5:
            WaitPagePress();
            break;
        case 6:
            GatherPageButtons();
            break;
        case 7:
            SetupNextPage();
            break;
        case 8:
            WaitNextPageSlide();
            break;
        case 9:
            StartFourthButtonSlide();
            break;
        case 10:
            WaitFourthButtonSlide();
            break;
        case 11:
            StartPageButtonsReturn();
            break;
        case 12:
            WaitPageButtonsReturn();
            break;
        case 13:
            SlidePageButtonsSideways();
            break;
        case 14:
            StartPageSlideOut();
            break;
        case 15:
            WaitPageSlideOut();
            break;
    }
}

void MenuFile::StartPageSlideIn() {
    MenuFilePageLayout *layout;
    s32 i;
    s32 fourthAnim;
    s32 wideAreaOffset;
    s32 areaOffset;
    s32 parked;
    s32 hiddenX;
    if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadeDone(this) != 0) {
        layout = &gFilePageLayouts[mNextPage];
        if (layout != 0) {
            areaOffset = 0;
            wideAreaOffset = 0;
            fourthAnim = 0;
            hiddenX = 0;
            parked = 0;
            for (i = 0; i < 16; i++) {
                if (i < layout->mButtonCount) {
                    if (i == 0) {
                        SetZukanIconAnim(mPageButtons[i], 1);
                        SetZukanIconPosition(mPageButtons[i], 0x102, layout->mButtonPositions[i].mY);
                        StartCursorObjMove(&mPageButtons[i]->mObj, layout->mButtonPositions[i].mX,
                                           layout->mButtonPositions[i].mY, (u8) (layout->mButtonCount << 2), 18);
                    } else if (i == 4) {
                        SetZukanIconAnim(mPageButtons[i], fourthAnim);
                        SetZukanIconPosition(mPageButtons[i], 0x102, layout->mButtonPositions[i].mY);
                        StartCursorObjMove(&mPageButtons[i]->mObj, layout->mButtonPositions[i].mX,
                                           layout->mButtonPositions[i].mY, (u8) ((i - 1) << 2), 18);
                    } else {
                        if (mNextPage == 2) {
                            SetZukanIconAnim(mPageButtons[i], 7);
                            SetTouchObjArea(&mPageButtons[i]->mObj, TOUCH_AREA_AT_OBJ, wideAreaOffset, wideAreaOffset,
                                            74, 28);
                        } else {
                            SetZukanIconAnim(mPageButtons[i], 4);
                            SetTouchObjArea(&mPageButtons[i]->mObj, TOUCH_AREA_AT_OBJ, areaOffset, areaOffset, 64, 28);
                        }
                        SetZukanIconPosition(mPageButtons[i], 0x102, layout->mButtonPositions[i].mY);
                        StartCursorObjMove(&mPageButtons[i]->mObj, layout->mButtonPositions[i].mX,
                                           layout->mButtonPositions[i].mY, (u8) ((i - 1) << 2), 18);
                    }
                    SetZukanIconParked(mPageButtons[i], parked);
                } else {
                    StopCursorObjMove(&mPageButtons[i]->mObj);
                    SetZukanIconPosition(mPageButtons[i], hiddenX, 200);
                    SetZukanIconParked(mPageButtons[i], 1);
                }
            }
        }
        PrintPageLabels(mNextPage);
        AttachPageIcons(mNextPage);
        mPageState = 3;
    }
}

void MenuFile::WaitPageSlideIn() {
    MenuFilePageLayout *layout;
    s32 i;
    layout = &gFilePageLayouts[mNextPage];
    if (layout != 0) {
        for (i = 0; i < layout->mButtonCount; i++) {
            if (mPageButtons[i]->mObj.mDelayed == 0 && mPageButtons[i]->mObj.mMoving == 0 &&
                i == layout->mButtonCount - 1) {
                if (mPageButtons[0]->mObj.mDelayed == 0 && mPageButtons[0]->mObj.mMoving == 0) {
                    mPageState = 4;
                    mPage = mNextPage;
                }
            }
        }
    }
}

void MenuFile::UpdatePageInput() {
    s32 action;
    if (mDetailSlideState == 0) {
        mPickedButton = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
    }
    if (mPickedButton == -1) {
        if (mDetailMovesRemaining != 2) {
            action = GetFileKeyInput();
            if (action != -1) {
                if (mLastListAction == 5 && (u32) (action - 3) <= 1) {
                    mLastListAction = action;
                }
            } else {
                action = GetTouchedFileCursor();
            }
            if (mLastListAction != action || action == 2) {
                if (mDetailSlideState == 5) {
                    mDetailMovesRemaining = 2;
                    mDetailSlideState = 3;
                    LoadFileDetailBg();
                }
            }
        }
        if (mDetailMovesRemaining == 0 || mDetailSlideState == 0) {
            UpdateFileListInput();
        }
        return;
    }
    switch (mPage) {
        case 1:
            UpdateFilePage1();
            break;
        case 2:
            UpdateFilePage2();
            break;
        case 3:
            UpdateFilePage3();
            break;
        case 4:
            UpdateFilePage4();
            break;
        case 5:
            UpdateFilePage5();
            break;
        case 6:
            UpdateFilePage6();
            break;
        case 7:
            UpdateFilePage7();
            break;
        case 8:
            UpdateFilePage8();
            break;
        case 9:
            UpdateFilePage9();
            break;
        case 10:
            UpdateFilePage10();
            break;
        case 11:
            UpdateFilePage11();
            break;
        case 12:
            UpdateFilePage12();
            break;
        case 13:
            UpdateFilePage13();
            break;
        case 14:
            UpdateFilePage14();
            break;
        case 15:
            UpdateFilePage15();
            break;
        case 16:
            UpdateFilePage16();
            break;
    }
    if (mPickedButton > -1) {
        SwapPickedPageButton();
    }
}

void MenuFile::UpdateFileListInput() {
    s32 action;
    s32 row;
    if ((mPage == 1 || mPage == 11) && (mNextPage == 1 || mNextPage == 11)) {
        action = -1;
        if (GetHeldKeys(&gInputMgr->mInput) & 0x4000) {
            if (mRepeatedKeys & 0x4000) {
                action = GetTouchedFileCursor();
            }
        } else {
            mArrowHeld = 0;
            if (mRepeatedKeys & 0xf0) {
                action = GetFileKeyInput();
            }
        }
        if (action != -1) {
            if (mLastListAction >= 3 && action < 3) {
                if (mDetailSlideState == 4) {
                    mDetailMovesRemaining = 2;
                    mDetailSlideState = 1;
                } else if (mDetailSlideState == 5) {
                    mDetailMovesRemaining = 2;
                    mDetailSlideState = 3;
                    LoadFileDetailBg();
                }
            }
            mLastListAction = action;
        } else if (mRepeatKeys == 0) {
            if (mDetailMovesRemaining != 0 && mDetailMovesRemaining != 2) {
                mDetailMovesRemaining = 2;
            }
        }
        switch (action) {
            case 0:
            case 3:
                PressCursorObj(&mCursors[0]->mCursorObj, 0, -2, 1, 0, 0);
                ScrollFileList(-1);
                PrintFileRows();
                mMenuFgm.Play(34);
                if (mDetailMovesRemaining != 0) {
                    mDetailMovesRemaining--;
                }
                if (mDetailMovesRemaining != 0) {
                    StartDetailSlide(1);
                } else {
                    StartDetailSlide(4);
                }
                break;
            case 1:
            case 4:
                PressCursorObj(&mCursors[1]->mCursorObj, 0, 2, 1, 0, 0);
                ScrollFileList(1);
                PrintFileRows();
                mMenuFgm.Play(33);
                if (mDetailMovesRemaining != 0) {
                    mDetailMovesRemaining--;
                }
                if (mDetailMovesRemaining != 0) {
                    StartDetailSlide(1);
                } else {
                    StartDetailSlide(4);
                }
                break;
            case 2:
                row = (gInputMgr->mInput.mTouchY - 32) / 16;
                mDetailMovesRemaining = 2;
                if (mRow != row && mListEntries[mScroll + row] != 0) {
                    mRow = row;
                    PressCursorObj(&mCursors[2]->mCursorObj, 0, 0, 1, 0, 0);
                    SetCursorObjPosition(&mCursors[2]->mCursorObj, 32, mRow * 16 + 32);
                    if (mDetailMovesRemaining != 0) {
                        StartDetailSlide(1);
                    } else {
                        StartDetailSlide(4);
                    }
                    mMenuFgm.Play(31);
                }
                break;
            case 5:
                if (mRepeatedKeys & 0x40) {
                    row = mRow - 1;
                    if (mDetailMovesRemaining != 0) {
                        mDetailMovesRemaining--;
                    }
                    PressCursorObj(&mCursors[0]->mCursorObj, 0, -2, 1, 0, 0);
                } else if (mRepeatedKeys & 0x80) {
                    row = mRow + 1;
                    if (mDetailMovesRemaining != 0) {
                        mDetailMovesRemaining--;
                    }
                    PressCursorObj(&mCursors[1]->mCursorObj, 0, 2, 1, 0, 0);
                }
                if (mRow != row && mListEntries[mScroll + row] != 0) {
                    mRow = row;
                    PressCursorObj(&mCursors[2]->mCursorObj, 0, 0, 1, 0, 0);
                    SetCursorObjPosition(&mCursors[2]->mCursorObj, 32, mRow * 16 + 32);
                    if (mDetailMovesRemaining != 0) {
                        StartDetailSlide(1);
                    } else {
                        StartDetailSlide(4);
                    }
                    mMenuFgm.Play(31);
                }
                break;
            case 7:
                PressCursorObj(&mCursors[0]->mCursorObj, 0, -2, 1, 0, 0);
                ScrollFileList(-7);
                mRow = 0;
                PrintFileRows();
                mMenuFgm.Play(34);
                if (mDetailMovesRemaining != 0) {
                    mDetailMovesRemaining--;
                }
                if (mDetailMovesRemaining != 0) {
                    StartDetailSlide(1);
                } else {
                    StartDetailSlide(4);
                }
                break;
            case 6:
                PressCursorObj(&mCursors[1]->mCursorObj, 0, 2, 1, 0, 0);
                ScrollFileList(7);
                for (mRow = 6; mRow != 0; mRow--) {
                    if (mListEntries[mScroll + mRow] != 0) {
                        break;
                    }
                }
                PrintFileRows();
                mMenuFgm.Play(33);
                if (mDetailMovesRemaining != 0) {
                    mDetailMovesRemaining--;
                }
                if (mDetailMovesRemaining != 0) {
                    StartDetailSlide(1);
                } else {
                    StartDetailSlide(4);
                }
                break;
        }
    }
}

void MenuFile::UpdateFilePage1() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(14, 0, 1, 0, 0);
            break;
        case 1:
            RequestPageChange(11, 2, 2, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 8, 2, 0, 0);
            break;
        case 3:
            RequestPageChange(4, mPage, 0, 1, 46);
            mDetailPage = 0;
            OpenFileList(10);
            PrintFileTitle();
            break;
        case 4:
            if (mDetailSlideState == 0) {
                RequestPageChange(4, mPage, 0, 0, 0);
                if (mDetailPage == 0) {
                    mDetailPage = 1;
                } else {
                    mDetailPage = 0;
                }
                PrintSelectedDetail();
                ShowSelectedWazaIcons();
                mMenuFgm.Play(31);
            }
            break;
    }
}

void MenuFile::UpdateFilePage2() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 1, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 3, 2, 0, 0);
            break;
        case 3:
            RequestPageChange(11, 4, 2, 0, 0);
            break;
        case 4:
            RequestPageChange(11, 7, 2, 0, 0);
            break;
    }
}

void MenuFile::UpdateFilePage3() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 2, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 1, 4, 2, 1);
            OpenFileList(10);
            break;
        case 3:
            RequestPageChange(11, 1, 4, 2, 2);
            OpenFileList(10);
            break;
        case 4:
            RequestPageChange(11, 1, 4, 2, 3);
            OpenFileList(10);
            break;
        case 5:
            RequestPageChange(11, 1, 4, 2, 4);
            OpenFileList(10);
            break;
        case 6:
            RequestPageChange(11, 1, 4, 2, 5);
            OpenFileList(10);
            break;
        case 7:
            RequestPageChange(11, 1, 4, 2, 6);
            OpenFileList(10);
            break;
        case 8:
            RequestPageChange(11, 1, 4, 2, 7);
            OpenFileList(10);
            break;
        case 9:
            RequestPageChange(11, 1, 4, 2, 8);
            OpenFileList(10);
            break;
        case 10:
            RequestPageChange(11, 1, 4, 2, 9);
            OpenFileList(10);
            break;
    }
}

void MenuFile::UpdateFilePage4() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 2, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            RequestPageChange(11, 5, 2, 0, 0);
            break;
        case 3:
            RequestPageChange(11, 6, 2, 0, 0);
            break;
    }
}

void MenuFile::UpdateFilePage5() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 4, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 1, 4, 6, 19);
            OpenFileList(10);
            break;
        case 3:
            RequestPageChange(11, 1, 4, 6, 21);
            OpenFileList(10);
            break;
        case 4:
            RequestPageChange(11, 1, 4, 6, 20);
            OpenFileList(10);
            break;
        case 5:
            RequestPageChange(11, 1, 4, 6, 22);
            OpenFileList(10);
            break;
        case 6:
            RequestPageChange(11, 1, 4, 6, 11);
            OpenFileList(10);
            break;
        case 7:
            RequestPageChange(11, 1, 4, 6, 12);
            OpenFileList(10);
            break;
        case 8:
            RequestPageChange(11, 1, 4, 6, 24);
            OpenFileList(10);
            break;
        case 9:
            RequestPageChange(11, 1, 4, 6, 27);
            OpenFileList(10);
            break;
    }
}

void MenuFile::UpdateFilePage6() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 4, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 1, 4, 6, 15);
            OpenFileList(10);
            break;
        case 3:
            RequestPageChange(11, 1, 4, 6, 13);
            OpenFileList(10);
            break;
        case 4:
            RequestPageChange(11, 1, 4, 6, 16);
            OpenFileList(10);
            break;
        case 5:
            RequestPageChange(11, 1, 4, 6, 14);
            OpenFileList(10);
            break;
        case 6:
            RequestPageChange(11, 1, 4, 6, 26);
            OpenFileList(10);
            break;
        case 7:
            RequestPageChange(11, 1, 4, 6, 17);
            OpenFileList(10);
            break;
        case 8:
            RequestPageChange(11, 1, 4, 6, 23);
            OpenFileList(10);
            break;
    }
}

void MenuFile::UpdateFilePage7() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 2, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 1, 4, 7, 28);
            OpenFileList(10);
            break;
        case 3:
            RequestPageChange(11, 1, 4, 7, 29);
            OpenFileList(10);
            break;
        case 4:
            RequestPageChange(11, 1, 4, 7, 30);
            OpenFileList(10);
            break;
        case 5:
            RequestPageChange(11, 1, 4, 7, 31);
            OpenFileList(10);
            break;
        case 6:
            RequestPageChange(11, 1, 4, 7, 32);
            OpenFileList(10);
            break;
        case 7:
            RequestPageChange(11, 1, 4, 7, 33);
            OpenFileList(10);
            break;
        case 8:
            RequestPageChange(11, 1, 4, 7, 34);
            OpenFileList(10);
            break;
        case 9:
            RequestPageChange(11, 1, 4, 7, 37);
            OpenFileList(10);
            break;
        case 10:
            RequestPageChange(11, 1, 4, 7, 44);
            OpenFileList(10);
            break;
    }
}

void MenuFile::UpdateFilePage8() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 1, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 1, 4, 1, 46);
            OpenFileList(10);
            break;
        case 3:
            RequestPageChange(11, 1, 4, 10, 48);
            OpenFileList(10);
            break;
        case 4:
            RequestPageChange(11, 9, 2, 0, 0);
            break;
        case 5:
            RequestPageChange(11, 10, 2, 0, 0);
            break;
    }
}

void MenuFile::UpdateFilePage9() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 8, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            RequestPageChange(11, 1, 4, 8, 49);
            OpenFileList(10);
            break;
        case 3:
            RequestPageChange(11, 1, 4, 8, 50);
            OpenFileList(10);
            break;
    }
}

void MenuFile::UpdateFilePage10() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 8, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            RequestPageChange(11, 1, 4, 9, 51);
            OpenFileList(10);
            break;
        case 3:
            RequestPageChange(11, 1, 4, 9, 52);
            OpenFileList(10);
            break;
    }
}

void MenuFile::UpdateFilePage11() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(14, 0, 1, 0, 0);
            break;
        case 1:
            RequestPageChange(11, 12, 2, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 15, 2, 0, 0);
            break;
    }
}

void MenuFile::UpdateFilePage12() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 11, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            RequestPageChange(11, 13, 2, 0, 0);
            break;
        case 3:
            RequestPageChange(11, 14, 2, 0, 0);
            break;
    }
}

void MenuFile::UpdateFilePage13() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 12, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 11, 4, 13, 1);
            OpenFileList(12);
            break;
        case 3:
            RequestPageChange(11, 11, 4, 13, 2);
            OpenFileList(12);
            break;
        case 4:
            RequestPageChange(11, 11, 4, 13, 3);
            OpenFileList(12);
            break;
        case 5:
            RequestPageChange(11, 11, 4, 13, 4);
            OpenFileList(12);
            break;
        case 6:
            RequestPageChange(11, 11, 4, 13, 5);
            OpenFileList(12);
            break;
        case 7:
            RequestPageChange(11, 11, 4, 13, 6);
            OpenFileList(12);
            break;
        case 8:
            RequestPageChange(11, 11, 4, 13, 7);
            OpenFileList(12);
            break;
        case 9:
            RequestPageChange(11, 11, 4, 13, 8);
            OpenFileList(12);
            break;
        case 10:
            RequestPageChange(11, 11, 4, 13, 9);
            OpenFileList(12);
            break;
    }
}

void MenuFile::UpdateFilePage14() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 12, 3, 0, 0);
            break;
        case 2:
            RequestPageChange(11, 11, 4, 15, 28);
            OpenFileList(12);
            break;
        case 3:
            RequestPageChange(11, 11, 4, 15, 29);
            OpenFileList(12);
            break;
        case 4:
            RequestPageChange(11, 11, 4, 15, 30);
            OpenFileList(12);
            break;
        case 5:
            RequestPageChange(11, 11, 4, 15, 31);
            OpenFileList(12);
            break;
        case 6:
            RequestPageChange(11, 11, 4, 15, 32);
            OpenFileList(12);
            break;
        case 7:
            RequestPageChange(11, 11, 4, 15, 33);
            OpenFileList(12);
            break;
        case 8:
            RequestPageChange(11, 11, 4, 15, 34);
            OpenFileList(12);
            break;
        case 9:
            RequestPageChange(11, 11, 4, 15, 37);
            OpenFileList(12);
            break;
    }
}

void MenuFile::UpdateFilePage15() {
    switch (mPickedButton) {
        case 0:
            RequestPageChange(11, 11, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            RequestPageChange(11, 16, 2, 0, 0);
            break;
    }
}

void MenuFile::UpdateFilePage16() {
    if (mPickedButton == 0) {
        RequestPageChange(11, 15, 3, 0, 0);
    }
}

void MenuFile::SwapPickedPageButton() {
    s32 button;
    s32 x;
    s32 y;
    s32 targetX;
    s32 targetY;
    s32 pickedAnim;
    s32 targetAnim;
    button = mPickedButton;
    if (button != 0) {
        if (mPage == 1 || mPage == 11) {
            if ((u32) (button - 3) <= 1) {
                mPickedButton = ~0;
            } else if (button == 1) {
                SetZukanIconAnim(mPageButtons[button], 3);
                SetTouchObjArea(&mPageButtons[mPickedButton]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
            } else {
                x = GetObjX(&mPageButtons[button]->mObj);
                y = GetObjY(&mPageButtons[mPickedButton]->mObj);
                targetX = GetObjX(&mPageButtons[1]->mObj);
                targetY = GetObjY(&mPageButtons[1]->mObj);
                pickedAnim = GetObjAnim(mPageButtons[mPickedButton]->mObj.mFollowObj);
                targetAnim = GetObjAnim(mPageButtons[1]->mObj.mFollowObj);
                SetZukanIconPosition(mPageButtons[mPickedButton], (s16) targetX, (s16) targetY);
                SetObjAnim(mPageButtons[mPickedButton]->mObj.mFollowObj, targetAnim);
                SetZukanIconPosition(mPageButtons[1], (s16) x, (s16) y);
                SetZukanIconAnim(mPageButtons[1], 3);
                SetTouchObjArea(&mPageButtons[1]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                SetObjAnim(mPageButtons[1]->mObj.mFollowObj, pickedAnim);
                button = 1;
            }
        } else if (button == 1) {
            return;
        } else if (button == 2) {
            if (mPage == 2) {
                SetZukanIconAnim(mPageButtons[button], 6);
                SetTouchObjArea(&mPageButtons[mPickedButton]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
            } else {
                SetZukanIconAnim(mPageButtons[button], 3);
                SetTouchObjArea(&mPageButtons[mPickedButton]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
            }
        } else {
            x = GetObjX(&mPageButtons[button]->mObj);
            y = GetObjY(&mPageButtons[mPickedButton]->mObj);
            targetX = GetObjX(&mPageButtons[2]->mObj);
            targetY = GetObjY(&mPageButtons[2]->mObj);
            pickedAnim = GetObjAnim(mPageButtons[mPickedButton]->mObj.mFollowObj);
            targetAnim = GetObjAnim(mPageButtons[2]->mObj.mFollowObj);
            SetZukanIconPosition(mPageButtons[mPickedButton], (s16) targetX, (s16) targetY);
            SetObjAnim(mPageButtons[mPickedButton]->mObj.mFollowObj, targetAnim);
            SetZukanIconPosition(mPageButtons[2], (s16) x, (s16) y);
            if (mPage == 2) {
                SetZukanIconAnim(mPageButtons[2], 6);
                SetTouchObjArea(&mPageButtons[2]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
            } else {
                SetZukanIconAnim(mPageButtons[2], 3);
                SetTouchObjArea(&mPageButtons[2]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
            }
            SetObjAnim(mPageButtons[2]->mObj.mFollowObj, pickedAnim);
            button = 2;
        }
    }
    PressZukanIcon(mPageButtons[button], 2, 2, 10, 5);
    SetZukanIconPriority(mPageButtons[button], 0);
}

static inline FontHolder *LoadFilePageLabelFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if ((file.mStat & 0x10) != 0 ? 1 : 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

void MenuFile::WaitPagePress() {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (mPageButtons[i]->mObj.mPressTimer != 0) {
            break;
        }
    }
    if (i == 16) {
        mPageState = mNextPageState;
    }
}

void MenuFile::GatherPageButtons() {
    MenuFilePageLayout *layout;
    s32 i;
    s16 targetX;
    s16 targetY;
    s16 x;
    s16 y;
    layout = &gFilePageLayouts[mPage];
    if (layout != 0) {
        targetX = GetObjX(&mPageButtons[1]->mObj);
        targetY = GetObjY(&mPageButtons[1]->mObj);
        for (i = 2; i < layout->mButtonCount; i++) {
            x = GetObjX(&mPageButtons[i]->mObj);
            y = GetObjY(&mPageButtons[i]->mObj);
            if (targetY < y) {
                y -= 18;
                if (targetY > y) {
                    y = targetY;
                }
            } else if (targetX < x) {
                x -= 18;
                if (targetX > x) {
                    x = targetX;
                }
            } else if (mNextPage == 1 || mNextPage == 11) {
                mPageState = 13;
                mListSlideState = 2;
            } else {
                mPageState = 7;
            }
            SetZukanIconPosition(mPageButtons[i], x, y);
        }
    }
}

void MenuFile::SetupNextPage() {
    MenuFilePageLayout *layout;
    s32 i;
    layout = &gFilePageLayouts[mNextPage];
    if (layout != 0) {
        for (i = 0; i < 16; i++) {
            SetZukanIconPriority(mPageButtons[i], 1);
            if (i < layout->mButtonCount) {
                if (i == 0) {
                    SetZukanIconAnim(mPageButtons[i], 1);
                    SetZukanIconPosition(mPageButtons[i], layout->mButtonPositions[i].mX,
                                         layout->mButtonPositions[i].mY);
                } else {
                    if (i == 1 && mNextPage != 1 && mNextPage != 11) {
                        if (mPage == 2 || mNextPage == 4) {
                            SetZukanIconAnim(mPageButtons[i], 6);
                            SetTouchObjArea(&mPageButtons[i]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
                        } else {
                            SetZukanIconAnim(mPageButtons[i], 3);
                            SetTouchObjArea(&mPageButtons[i]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                        }
                        SetFileShadowOffset(mPageButtons[i]->mObj.mShadowObj, 0);
                    } else if (i == 4 && (mNextPage == 1 || mNextPage == 11)) {
                        SetZukanIconAnim(mPageButtons[i], 0);
                        SetTouchObjArea(&mPageButtons[i]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                        SetFileShadowOffset(mPageButtons[i]->mObj.mShadowObj, 2);
                    } else {
                        if (mNextPage == 2) {
                            SetZukanIconAnim(mPageButtons[i], 7);
                            SetTouchObjArea(&mPageButtons[i]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
                        } else {
                            SetZukanIconAnim(mPageButtons[i], 4);
                            SetTouchObjArea(&mPageButtons[i]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                        }
                        SetFileShadowOffset(mPageButtons[i]->mObj.mShadowObj, 2);
                    }
                    SetZukanIconPosition(mPageButtons[i], layout->mButtonPositions[1].mX,
                                         layout->mButtonPositions[1].mY);
                    StartCursorObjMove(&mPageButtons[i]->mObj, layout->mButtonPositions[i].mX,
                                       layout->mButtonPositions[i].mY, 0, 18);
                    SetZukanIconParked(mPageButtons[i], 0);
                }
            } else {
                StopCursorObjMove(&mPageButtons[i]->mObj);
                SetZukanIconPosition(mPageButtons[i], 0, 200);
                SetZukanIconParked(mPageButtons[i], 1);
            }
            if (i < 14) {
                SetObjAnim(mLabelObjs[i], i);
            }
        }
    }
    PrintPageLabels(mNextPage);
    AttachPageIcons(mNextPage);
    mPageState = 8;
}

void MenuFile::WaitNextPageSlide() {
    MenuFilePageLayout *layout;
    s32 i;
    layout = &gFilePageLayouts[mNextPage];
    if (layout != 0) {
        for (i = 0; i < layout->mButtonCount; i++) {
            if (mPageButtons[i]->mObj.mDelayed == 0 && mPageButtons[i]->mObj.mMoving == 0 &&
                i == layout->mButtonCount - 1 && mPageButtons[0]->mObj.mDelayed == 0 &&
                mPageButtons[0]->mObj.mMoving == 0) {
                mPageState = 4;
                mPage = mNextPage;
                PrintFileTitle();
            }
        }
    }
}

void MenuFile::StartFourthButtonSlide() {
    if (mNextPage == 1) {
        SetZukanIconPosition(mPageButtons[4], 0x102, 106);
        SetZukanIconAnim(mPageButtons[4], 4);
        SetTouchObjArea(&mPageButtons[4]->mObj, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
        StartCursorObjMove(&mPageButtons[4]->mObj, 176, 106, 0, 18);
        SetZukanIconParked(mPageButtons[4], 0);
        PrintPageLabels(mNextPage);
        AttachPageIcons(mNextPage);
    } else {
        StartCursorObjMove(&mPageButtons[4]->mObj, 0x102, 106, 0, 18);
    }
    mPageState = 10;
}

void MenuFile::WaitFourthButtonSlide() {
    if (mPageButtons[4]->mObj.mDelayed == 0 && mPageButtons[4]->mObj.mMoving == 0) {
        mPage = mNextPage;
        mPageState = 4;
        PrintPageLabels(mPage);
        PrintFileTitle();
        AttachPageIcons(mPage);
    }
}

void MenuFile::StartPageButtonsReturn() {
    MenuFilePageLayout *layout;
    s32 i;
    u8 delayTimer;
    s32 y;
    layout = &gFilePageLayouts[mPage];
    if (layout != 0) {
        for (i = 0; i < layout->mButtonCount; i++) {
            if (i < 1) {
                y = GetObjY(&mPageButtons[i]->mObj);
                StartCursorObjMove(&mPageButtons[i]->mObj, (u16) GetObjX(&mPageButtons[i]->mObj), (u16) y, 0, 18);
            } else {
                delayTimer = 0;
                if (mPickedButton > 0 && i == 2 && mPage != 1 && mPage != 11) {
                    delayTimer = 20;
                }
                if (mPickedButton == 0) {
                    StartCursorObjMove(&mPageButtons[i]->mObj, layout->mButtonPositions[1].mX,
                                       layout->mButtonPositions[1].mY, delayTimer, 18);
                } else if (mPickedButton == 1 && (mPage == 1 || mPage == 11)) {
                    StartCursorObjMove(&mPageButtons[i]->mObj, layout->mButtonPositions[1].mX,
                                       layout->mButtonPositions[1].mY, delayTimer, 18);
                } else if (i == 1) {
                    StartCursorObjMove(&mPageButtons[i]->mObj, layout->mButtonPositions[1].mX,
                                       layout->mButtonPositions[1].mY, delayTimer, 18);
                } else {
                    s32 targetY = GetObjY(&mPageButtons[2]->mObj);
                    s32 targetX = GetObjX(&mPageButtons[2]->mObj);
                    StartCursorObjMove(&mPageButtons[i]->mObj, targetX, targetY, delayTimer, 18);
                }
            }
        }
    }
    mPageState = 12;
}

void MenuFile::WaitPageButtonsReturn() {
    MenuFilePageLayout *layout;
    s32 i;
    layout = &gFilePageLayouts[mPage];
    if (layout != 0) {
        for (i = 0; i < layout->mButtonCount; i++) {
            if (mPageButtons[i]->mObj.mDelayed == 0 && mPageButtons[i]->mObj.mMoving == 0 &&
                i == layout->mButtonCount - 1 && mPageButtons[1]->mObj.mDelayed == 0 &&
                mPageButtons[1]->mObj.mMoving == 0 && mPageButtons[2]->mObj.mDelayed == 0 &&
                mPageButtons[2]->mObj.mMoving == 0) {
                if (mPage == 1 || mPage == 11) {
                    if (mNextPage == 1 || mNextPage == 11) {
                        mPageState = 7;
                    } else {
                        mPageState = 13;
                        mListSlideState = 1;
                    }
                } else if (mNextPage == 1 || mNextPage == 11) {
                    if (mPickedButton == 1) {
                        mPageState = 13;
                    } else {
                        mPageState = 6;
                    }
                } else if (mPickedButton == 1) {
                    mPageState = 7;
                } else {
                    mPageState = 6;
                }
            }
        }
    }
}

void MenuFile::SlidePageButtonsSideways() {
    s32 buttonCount;
    s16 targetX;
    s32 i;
    s32 objX;
    s16 x;
    s16 y;
    buttonCount = gFilePageLayouts[mPage].mButtonCount;
    if (mPage == 1 || mPage == 11) {
        targetX = gFilePageLayouts[mNextPage].mButtonPositions[1].mX;
        for (i = 0; i < buttonCount; i++) {
            if (mPageButtons[i]->mObj.mDelayed == 0 && mPageButtons[i]->mObj.mMoving == 0) {
                objX = GetObjX(&mPageButtons[i]->mObj);
                x = objX;
                y = GetObjY(&mPageButtons[i]->mObj);
                if ((s16) objX > targetX) {
                    x -= 18;
                    if (x < targetX) {
                        x = targetX;
                    }
                    SetZukanIconPosition(mPageButtons[i], x, y);
                } else if (targetX == GetObjX(&mPageButtons[0]->mObj)) {
                    mPageState = 7;
                }
            }
        }
    } else {
        for (i = 0; i < buttonCount; i++) {
            if (mPageButtons[i]->mObj.mDelayed == 0 && mPageButtons[i]->mObj.mMoving == 0) {
                objX = GetObjX(&mPageButtons[i]->mObj);
                x = objX;
                y = GetObjY(&mPageButtons[i]->mObj);
                if ((s16) objX < 176) {
                    x += 18;
                    if (x > 176) {
                        x = 176;
                    }
                    SetZukanIconPosition(mPageButtons[i], x, y);
                } else if (GetObjX(&mPageButtons[0]->mObj) == 176) {
                    mPageState = 7;
                }
            }
        }
    }
}

void MenuFile::StartPageSlideOut() {
    MenuFilePageLayout *layout;
    s32 i;
    layout = &gFilePageLayouts[mPage];
    if (layout != 0) {
        for (i = 0; i < layout->mButtonCount; i++) {
            if (i < 0) {
                StartCursorObjMove(&mPageButtons[i]->mObj, -82, GetObjY(&mPageButtons[i]->mObj), (u8) (i << 2), 18);
            } else if (i == 0) {
                StartCursorObjMove(&mPageButtons[i]->mObj, 0x102, GetObjY(&mPageButtons[i]->mObj), 0, 18);
            } else {
                StartCursorObjMove(&mPageButtons[i]->mObj, 0x102, GetObjY(&mPageButtons[i]->mObj), (u8) ((5 - i) << 2),
                                   18);
            }
        }
    }
    mPageState = 15;
}

static inline void SetFileShadowOffset(TouchShadowObj *shadow, s16 offset) {
    shadow->mOffsetX = offset;
    shadow->mOffsetY = offset;
}

void MenuFile::WaitPageSlideOut() {
    MenuFilePageLayout *layout;
    layout = &gFilePageLayouts[mPage];
    if (layout != 0) {
        if (mPageButtons[1]->mObj.mDelayed == 0 && mPageButtons[1]->mObj.mMoving == 0 &&
            mPageButtons[0]->mObj.mDelayed == 0 && mPageButtons[0]->mObj.mMoving == 0) {
            mPageState = 0;
            mPage = mNextPage;
            mClosePending = 1;
            FadeOutMenuScreens(this, 1, 1, 10, 0);
            OpenLineScrollSplit(gLineScrollMgr, 16);
        }
    }
}

void MenuFile::PrintPageLabels(s32 page) {
    MenuFilePageLayout *layout;
    s32 i;
    layout = &gFilePageLayouts[page];
    if (layout != 0) {
        for (i = 0; i < layout->mButtonCount; i++) {
            PrintPageLabel(page, i);
        }
        for (; i < 14; i++) {
            SetObjPosition(mLabelObjs[i], 0, 200);
            SetObjParked(mLabelObjs[i], 1);
        }
    }
}

void MenuFile::PrintPageLabel(s32 page, s32 button) {
    s32 labelAnim;
    MenuFilePageLayout *layout;
    FontHolder *holder;
    u16 *text;
    u32 *pixels;
    u32 charsStart;
    u16 pixelsSize;
    if (button < 14) {
        labelAnim = button;
        if (GetObjAnim(&mPageButtons[button]->mObj) == 6 || GetObjAnim(&mPageButtons[button]->mObj) == 7) {
            if (button == 1) {
                labelAnim = button + 10;
            } else {
                labelAnim = button + 9;
            }
        }
        layout = &gFilePageLayouts[page];
        if (labelAnim < 11) {
            SetTextBuffer(&mTextPrinter, 8, 2, mLabelTextPixels);
        } else {
            SetTextBuffer(&mTextPrinter, 10, 2, mLabelTextPixels);
        }
        holder = LoadFilePageLabelFont();
        SetTextFont(&mTextPrinter, holder->mFont);
        switch (GetObjAnim(&mPageButtons[button]->mObj)) {
            case 0:
                SetTextColors(&mTextPrinter, 1, 9, 0);
                break;
            case 1:
                SetTextColors(&mTextPrinter, 3, 5, 0);
                break;
            case 2:
                SetTextColors(&mTextPrinter, 2, 6, 0);
                break;
            case 3:
            case 6:
                SetTextColors(&mTextPrinter, 1, 7, 0);
                break;
            case 4:
            case 7:
                SetTextColors(&mTextPrinter, 1, 8, 0);
                break;
        }
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 0, 0);
        SetTextSpacing(&mTextPrinter, 0, 0);
        ClearTextBuffer(&mTextPrinter);
        text = GetKindText(gMessageTextMgr, 22, layout->mButtonTextIds[button]);
        PrintTextCentered(&mTextPrinter, text);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        pixels = mTextPrinter.mPixels;
        charsStart = mLabelObjs[0]->mCharsVram->mBlock->mStart;
        pixelsSize = mTextPrinter.mPixelsSize;
        if (labelAnim < 11) {
            GX_LoadOBJ(pixels, charsStart + (button << 9), pixelsSize);
        } else {
            GX_LoadOBJ(pixels, charsStart + (((labelAnim - 11) * 20 + 176) << 5), pixelsSize);
        }
        SetObjPosition(mLabelObjs[button], 0, 200);
        SetObjAnim(mLabelObjs[button], labelAnim);
        SetCursorObjFollowObj(&mPageButtons[button]->mObj, mLabelObjs[button], 0, 4);
        if (layout->mButtonTextIds[button] != 0xd40001) {
            SetObjParked(mLabelObjs[button], 0);
        } else {
            SetObjParked(mLabelObjs[button], 1);
        }
    }
}

void MenuFile::AttachPageIcons(s32 page) {
    s32 i;
    s32 hiddenX;
    switch (page) {
        case 7:
            for (i = 1; i < 10; i++) {
                SetObjAnim(mPageIconObjs[i], gFilePageIconAnims[i]);
                SetCursorObjFollowObj(&mPageButtons[i + 1]->mObj, mPageIconObjs[i], 24, 8);
            }
            break;
        case 14:
            for (i = 1; i < 10; i++) {
                SetObjAnim(mPageIconObjs[i], gFilePageIconAnims[i]);
                SetCursorObjFollowObj(&mPageButtons[i + 1]->mObj, mPageIconObjs[i], 24, 8);
            }
            break;
        default:
            for (i = 1, hiddenX = 0; i < 10; i++) {
                SetObjPosition(mPageIconObjs[i], hiddenX, 200);
            }
            break;
    }
}

void MenuFile::RefreshFileListMarks() {
    s32 i;
    s32 parked;
    s32 touchEnabled;
    s32 row;
    u16 entryNo;
    if ((mPage == 1 || mPage == 11) && (mNextPage == 1 || mNextPage == 11)) {
        if (mScroll != 0) {
            SetCursorObjPosition(&mCursors[0]->mCursorObj, 64, 9);
            SetCursorObjParked(&mCursors[0]->mCursorObj, 0);
            mCursors[0]->mCursorObj.mTouchEnabled = 1;
        } else {
            SetCursorObjParked(&mCursors[0]->mCursorObj, 1);
            mCursors[0]->mCursorObj.mTouchEnabled = 0;
        }
        if (mListCount > mScroll + 7) {
            SetCursorObjPosition(&mCursors[1]->mCursorObj, 64, 143);
            SetCursorObjParked(&mCursors[1]->mCursorObj, 0);
            mCursors[1]->mCursorObj.mTouchEnabled = 1;
        } else {
            SetCursorObjParked(&mCursors[1]->mCursorObj, 1);
            mCursors[1]->mCursorObj.mTouchEnabled = 0;
        }
        row = mRow;
        if (mListEntries[mScroll + row] != 0) {
            SetCursorObjPosition(&mCursors[2]->mCursorObj, 32, row * 16 + 32);
            SetCursorObjParked(&mCursors[2]->mCursorObj, 0);
            mCursors[2]->mCursorObj.mTouchEnabled = 1;
        } else {
            SetCursorObjParked(&mCursors[2]->mCursorObj, 1);
        }
    } else {
        for (i = 0, touchEnabled = 0; i < 3; i++) {
            SetCursorObjParked(&mCursors[i]->mCursorObj, 1);
            mCursors[i]->mCursorObj.mTouchEnabled = touchEnabled;
        }
    }
    for (i = 0, parked = 0; i < 7; i++) {
        SetObjPosition(mCheckObjs[i], 16 - mListScrollX, i * 16 + 32);
        if (16 - mListScrollX >= 0) {
            entryNo = mListEntries[mScroll + i];
            if (mListKind < 11) {
                if (entryNo != 0 && IsFilePokemonCaptured(entryNo) != 0) {
                    SetObjParked(mCheckObjs[i], parked);
                } else {
                    SetObjParked(mCheckObjs[i], 1);
                }
            } else {
                if (entryNo != 0 && IsFileYakumonoReactionSeen(entryNo) != 0) {
                    SetObjParked(mCheckObjs[i], parked);
                } else {
                    SetObjParked(mCheckObjs[i], 1);
                }
            }
        } else {
            SetObjParked(mCheckObjs[i], 1);
        }
    }
}

static inline BOOL IsFileTitleFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadFileTitleFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsFileTitleFontFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

void MenuFile::PrintFileTitle() {
    u32 *buf;
    u16 *textBuffer;
    u16 *pageText;
    u16 pixelsSize;
    u32 dest;
    FontHolder *holder;
    SetObjPosition(mPageIconObjs[0], 0, 200);
    SetTextBuffer(&mTextPrinter, 12, 2, &mListTextPixels);
    holder = LoadFileTitleFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    textBuffer = (u16 *) AllocBlock(200);
    switch (mListKind) {
        case 1:
            switch (mListFilter) {
                case 46:
                    AppendMenuMessageAt(0, textBuffer, 0xd4005f, 1);
                    break;
                case 47:
                    AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40061, 0), textBuffer, 0xd4005f, 1);
                    break;
            }
            break;
        case 12:
            switch (mListFilter) {
                case 46:
                    AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40060, 0), textBuffer, 0xd4005f, 1);
                    break;
                case 47:
                    AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40061, 0), textBuffer, 0xd4005f, 1);
                    break;
            }
            break;
        case 2:
        case 13:
            AppendMenuMessageAt(
                AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40033, 0), textBuffer, 0xd40071, 0),
                textBuffer, gListFilterTextIds[mListFilter - 1], 1);
            break;
        case 3:
            AppendMenuMessageAt(
                AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40034, 0), textBuffer, 0xd40071, 0),
                textBuffer, gTypeNameTextIds[mListFilter - 10], 1);
            break;
        case 6:
            AppendMenuMessageAt(0, textBuffer, gLineTypeTextIds[mListFilter - 10], 1);
            break;
        case 7:
        case 15:
            AppendMenuMessageAt(AppendMenuMessageAt(0, textBuffer, 0xd40038, 0), textBuffer, 0xd40071, 1);
            SetObjPosition(mPageIconObjs[0], 220, 4);
            SetObjAnim(mPageIconObjs[0], mListFilter - 28);
            break;
        case 8:
        case 16:
            switch (mListFilter) {
                case 49:
                    AppendMenuMessageAt(0, textBuffer, 0xd40063, 1);
                    break;
                case 50:
                    AppendMenuMessageAt(0, textBuffer, 0xd40064, 1);
                    break;
            }
            break;
        case 9:
        case 17:
            switch (mListFilter) {
                case 51:
                    AppendMenuMessageAt(0, textBuffer, 0xd40066, 1);
                    break;
                case 52:
                    AppendMenuMessageAt(0, textBuffer, 0xd40067, 1);
                    break;
            }
            break;
        case 10:
            AppendMenuMessageAt(0, textBuffer, 0xd40037, 1);
            break;
    }
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mPageBg)) + 0x260;
    QueueCallThreeArgs(gCallQueue, 63, (s32) mTextPrinter.mPixels, dest, pixelsSize);
    if ((u32) mPage <= 1) {
        pageText = GetKindText(gMessageTextMgr, 22, 0xd4007b);
    } else if (mPage == 11) {
        pageText = GetKindText(gMessageTextMgr, 22, 0xd4007c);
    } else {
        pageText = GetKindText(gMessageTextMgr, 22, 0xd4007d);
    }
    buf = &mListTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 2, buf + 0xc0);
    holder = LoadFileTitleFont();
    SetTextFont(&mTextPrinter, holder->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, pageText);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixelsSize = mTextPrinter.mPixelsSize;
    dest = GetBlockOffset(GetBgCharsBlock(&mPageBg)) + 0x560;
    QueueCallThreeArgs(gCallQueue, 63, (s32) mTextPrinter.mPixels, dest, pixelsSize);

    FreeBlock(textBuffer);
}

static inline void SetFileRowTextBuffer(TextPrinter *printer, u8 *buffer, u32 tile) {
    tile = tile << 5;
    tile &= ~3;
    SetTextBuffer(printer, 19, 2, (u32 *) (buffer + tile));
}

static inline FontData *CreateFileRowFont(FontTableRow *fontRow) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    const char *widthFileName;
    FontData *font = new FontData;
    if (font != 0) {
        u8 glyphHeight = fontRow->mGlyphHeight;
        widthFileName = fontRow->mWidthFileName;
        glyphFileName = fontRow->mGlyphFileName;
        font->mCellWidth = fontRow->mCellWidth;
        font->mGlyphHeight = glyphHeight;
        InitAndOpenFile(&file, glyphFileName);
        size = GetFileDataSize(&file);
        font->mGlyphs = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mGlyphs, 0);
        DC_FlushRange(font->mGlyphs, size);
        OpenCompressibleFile(&file, widthFileName);
        size = GetFileDataSize(&file);
        font->mWidths = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mWidths, 0);
        DC_FlushRange(font->mWidths, size);
        if ((file.mStat & 0x10) != 0 ? 1 : 0) {
            FS_CloseFile(&file);
        }
    }
    return font;
}

static inline FontHolder *LoadFileRowFont() {
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        holder->mFont = CreateFileRowFont(fontRow);
    }
    return holder;
}

static inline s32 BuildFileEntryNumber(u16 *text, s32 number) {
    s32 length = AppendMenuMessageAt(0, text, 0xd4007e, 0);
    length = AppendNumberAt(length, text, number, 3, 1, 0);
    length = AppendMenuMessageAt(length, text, 0xd40071, 0);
    return length;
}

void MenuFile::PrintFileRows() {
    FontHolder *holder;
    u16 *name;
    u16 *rowText;
    s32 destTile;
    s32 bufferTile;
    s32 i;
    s32 length;
    u16 entryNo;
    u16 pixelsSize;
    u16 *textBuffer;
    u32 dest;
    textBuffer = (u16 *) AllocBlock(200);
    destTile = 63;
    bufferTile = 0;
    for (i = 0; i < 7; i++) {
        SetFileRowTextBuffer(&mTextPrinter, (u8 *) this + 0x1bd0, bufferTile);
        holder = LoadFileRowFont();
        SetTextFont(&mTextPrinter, holder->mFont);
        if (((mScroll + i) & 1) != 0) {
            SetTextColors(&mTextPrinter, 1, 2, 3);
        } else {
            SetTextColors(&mTextPrinter, 1, 2, 4);
        }
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        entryNo = mListEntries[mScroll + i];
        if (entryNo != 0) {
            if (mListKind < 11) {
                PokemonZukanEntry pokemonEntry = mListData.mPokemonEntries[entryNo];
                if (entryNo != 0) {
                    length = BuildFileEntryNumber(textBuffer, entryNo);
                    if (IsFilePokemonSeenOnly(entryNo) != 0 || IsFilePokemonCaptured(entryNo) != 0) {
                        if (pokemonEntry.mSpeciesNo == 213) {
                            name = GetPokemonName(gMessageTextMgr, pokemonEntry.mSpeciesNo, mDeoxysForm);
                        } else {
                            name = GetPokemonName(gMessageTextMgr, pokemonEntry.mSpeciesNo, 0);
                        }
                        AppendTextAt(length, textBuffer, name, 1);
                    } else {
                        AppendMenuMessageAt(length, textBuffer, 0xd40070, 1);
                    }
                } else {
                    AppendTextAt(0, textBuffer, data_020e8548, 1);
                }
            } else {
                YakumonoZukanEntry yakumonoEntry = mListData.mYakumonoEntries[entryNo];
                if (entryNo != 0) {
                    length =
                        AppendMenuMessageAt(AppendNumberAt(0, textBuffer, entryNo, 2, 1, 0), textBuffer, 0xd40071, 0);
                    name =
                        GetKindText(gMessageTextMgr, 1, gYakumonoCsv->mYakumono[yakumonoEntry.mYakumonoId].mNameTextId);
                    AppendTextAt(length, textBuffer, name, 1);
                } else {
                    AppendTextAt(0, textBuffer, data_020e8548, 1);
                }
            }
            rowText = textBuffer;
        } else {
            rowText = data_020e8548;
        }
        SetTextStart(&mTextPrinter, 16, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, rowText);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        pixelsSize = mTextPrinter.mPixelsSize;
        dest = GetBlockOffset(GetBgCharsBlock(&mListBg)) + (destTile << 5);
        QueueCallThreeArgs(gCallQueue, 64, (s32) mTextPrinter.mPixels, dest, pixelsSize);
        destTile += 38;
        bufferTile += 38;
    }
    FreeBlock(textBuffer);
}

static inline BOOL IsFileDetailFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetFileListBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void MenuFile::ScrollFileList(s32 amount) {
    s32 listCount;
    s32 endIndex;
    s32 i;
    if (amount > 0) {
        listCount = mListCount;
        for (i = 0; i < amount; i++) {
            endIndex = mScroll + 8;
            if (endIndex > listCount) {
                break;
            }
            mScroll++;
            if (endIndex == listCount) {
                break;
            }
            if (mListEntries[endIndex] == 0) {
                break;
            }
        }
    } else if (amount < 0) {
        mScroll = mScroll + amount;
        if (mScroll < 0) {
            mScroll = 0;
        }
    }
}

void MenuFile::RequestPageChange(s32 nextState, s32 nextPage, s32 soundKind, s32 listKind, s32 listFilter) {
    mPageState = 5;
    mNextPageState = nextState;
    mNextPage = nextPage;
    if (listKind != 0) {
        mListKind = listKind;
        gMenuMgr->mListKind = listKind;
    }
    if (listFilter != 0) {
        mListFilter = listFilter;
        gMenuMgr->mListFilter = listFilter;
    }
    switch (soundKind) {
        case 0:
            mMenuFgm.Play(31);
            break;
        case 1:
            mMenuFgm.Play(30);
            break;
        case 2:
            mMenuFgm.Play(31);
            break;
        case 3:
            mMenuFgm.Play(32);
            break;
        case 4:
            mMenuFgm.Play(36);
            break;
    }
}

void MenuFile::OpenFileList(s32 menuId) {
    if (mListData.mHoldsPokemonList == 0 && menuId == 10) {
        mDetailPage = 0;
    }
    if (LoadZukanList(&mListData, menuId) != 0) {
        mUnk_81ae = 1;
    }
    BuildFileList();
    PrintFileRows();
    StartDetailSlide(1);
}

void MenuFile::BuildFileList() {
    DataFile dataFile;
    CompressibleFile file;
    void *buffer;
    ZukanSortRow *sortRows;
    if (mListKind == 0) {
        return;
    }
    ClearDataFile(&dataFile);
    InitFile(&file);
    if (mListKind < 11) {
        OpenCompressibleFile(&file, "menu/pokemon_sort.dat");
        buffer = AllocBlock(GetFileListBufferSize(&file, 1));
        ReadFileData(&file, buffer, 0);
        DC_FlushRange(buffer, GetFileDataSize(&file));
        LoadDataFileData(&dataFile, buffer, GetFileDataSize(&file));
        sortRows = (ZukanSortRow *) FindDataFileEntry(&dataFile, "pokemon_sort");
    } else {
        OpenCompressibleFile(&file, "menu/yakumono_sort.dat");
        buffer = AllocBlock(GetFileListBufferSize(&file, 1));
        ReadFileData(&file, buffer, 0);
        DC_FlushRange(buffer, GetFileDataSize(&file));
        LoadDataFileData(&dataFile, buffer, GetFileDataSize(&file));
        sortRows = (ZukanSortRow *) FindDataFileEntry(&dataFile, "yakumono_sort");
    }
    MI_CpuFill8(mListEntries, 0, 0x1ac);
    mScroll = 0;
    mListCount = 0;
    mRow = 0;
    switch (mListKind) {
        case 1:
            BuildListKind1(sortRows);
            break;
        case 2:
            BuildListKind2(sortRows);
            break;
        case 8:
            BuildListKind8(sortRows);
            break;
        case 9:
            BuildListKind9(sortRows);
            break;
        case 3:
            BuildListKind3();
            break;
        case 6:
            BuildListKind6();
            break;
        case 7:
            BuildListKind7();
            break;
        case 10:
            BuildListKind10(sortRows);
            break;
        case 12:
            BuildListKind12();
            break;
        case 13:
            BuildListKind13(sortRows);
            break;
        case 15:
            BuildListKind15();
            break;
        case 16:
            BuildListKind16(sortRows);
            break;
        case 17:
            BuildListKind17(sortRows);
            break;
    }
    FreeBlock(buffer);
    if (IsFileDetailFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

u16 MenuFile::GetSortedFileEntry(ZukanSortRow *sortRows, u16 rowIndex) {
    switch (mListFilter) {
        case 49:
            return sortRows[rowIndex].mFilter49Entry;
        case 50:
            return sortRows[rowIndex].mFilter50Entry;
        case 51:
            return sortRows[rowIndex].mFilter51Entry;
        case 52:
            return sortRows[rowIndex].mFilter52Entry;
        case 48:
            return sortRows[rowIndex].mFilter48Entry;
        case 1:
            return sortRows[rowIndex].mFilter1Entry;
        case 2:
            return sortRows[rowIndex].mFilter2Entry;
        case 3:
            return sortRows[rowIndex].mFilter3Entry;
        case 4:
            return sortRows[rowIndex].mFilter4Entry;
        case 5:
            return sortRows[rowIndex].mFilter5Entry;
        case 6:
            return sortRows[rowIndex].mFilter6Entry;
        case 7:
            return sortRows[rowIndex].mFilter7Entry;
        case 8:
            return sortRows[rowIndex].mFilter8Entry;
        case 9:
            return sortRows[rowIndex].mFilter9Entry;
        case 0:
        default:
            return 0;
    }
}

void MenuFile::BuildListKind1(ZukanSortRow *sortRows) {
    s32 seenRemaining = mListData.mSeenCount;
    u16 k = 0;
    s32 j;
    u16 entry;
    switch (mListFilter) {
        case 46:
            for (j = 0; j < 213; j++) {
                while (k < 214) {
                    k = k + 1;
                    if (seenRemaining != 0) {
                        if (IsFilePokemonSeenOnly(k) != 0 || IsFilePokemonCaptured(k) != 0) {
                            seenRemaining = seenRemaining - 1;
                        }
                        mListEntries[j] = k;
                        mListCount = mListCount + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
        case 47:
            for (j = 0; j < 213; j++) {
                while (k <= 214) {
                    entry = GetSortedFileEntry(sortRows, k);
                    k = k + 1;
                    if (IsFilePokemonSeenOnly(entry) != 0 || IsFilePokemonCaptured(entry) != 0) {
                        mListEntries[j] = entry;
                        mListCount = mListCount + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
    }
}

void MenuFile::BuildListKind2(ZukanSortRow *sortRows) {
    u16 k = 0;
    s32 j = 0;
    u16 entry;
    for (; j < 214; j++) {
        while (k <= 214) {
            entry = GetSortedFileEntry(sortRows, k);
            k = k + 1;
            if (entry != 0) {
                if (IsFilePokemonSeenOnly(entry) != 0 || IsFilePokemonCaptured(entry) != 0) {
                    mListEntries[j] = entry;
                    mListCount = mListCount + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::BuildListKind8(ZukanSortRow *sortRows) {
    u16 k = 0;
    s32 j = 0;
    u16 entry;
    for (; j < 214; j++) {
        while (k <= 214) {
            entry = GetSortedFileEntry(sortRows, k);
            k = k + 1;
            if (entry != 0) {
                if (IsFilePokemonCaptured(entry) != 0) {
                    mListEntries[j] = entry;
                    mListCount = mListCount + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::BuildListKind9(ZukanSortRow *sortRows) {
    u16 k = 0;
    s32 j = 0;
    u16 entry;
    for (; j < 214; j++) {
        while (k <= 214) {
            entry = GetSortedFileEntry(sortRows, k);
            k = k + 1;
            if (entry != 0) {
                if (IsFilePokemonCaptured(entry) != 0) {
                    mListEntries[j] = entry;
                    mListCount = mListCount + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::BuildListKind3() {
    u16 k;
    s32 j;
    u16 typeIndex = mListFilter - 10;
    if (mListFilter < 10 || typeIndex > 16) {
        return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[k];
            if ((zukanEntry.mTypeIndex == typeIndex || zukanEntry.mSecondTypeIndex == typeIndex) &&
                IsFilePokemonCaptured(k) != 0) {
                mListEntries[j] = k;
                mListCount = mListCount + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void MenuFile::BuildListKind6() {
    u16 k;
    s32 j;
    u16 lineType = mListFilter - 10;
    if (mListFilter < 10 || mListFilter > 27) {
        return;
    }
    k = 0;
    if (mListFilter == 27) {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[k];
                if ((zukanEntry.mSpecies == 191 || zukanEntry.mSpecies == 193) && IsFilePokemonCaptured(k) != 0) {
                    mListEntries[j] = k;
                    mListCount = mListCount + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    } else {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[k];
                if (zukanEntry.mSpecies != 0 &&
                    lineType == gPokemonDataTable->mEntries[zukanEntry.mSpecies].mRecord->mCaptureParams->mLineType &&
                    IsFilePokemonCaptured(k) != 0) {
                    mListEntries[j] = k;
                    mListCount = mListCount + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    }
}

void MenuFile::BuildListKind7() {
    s32 wazaKind;
    u16 k;
    s32 j;
    switch (mListFilter) {
        case 28:
            wazaKind = 2;
            break;
        case 29:
            wazaKind = 3;
            break;
        case 30:
            wazaKind = 4;
            break;
        case 31:
            wazaKind = 5;
            break;
        case 32:
            wazaKind = 6;
            break;
        case 33:
            wazaKind = 7;
            break;
        case 34:
            wazaKind = 10;
            break;
        case 35:
            wazaKind = 9;
            break;
        case 36:
            wazaKind = 13;
            break;
        case 37:
            wazaKind = 14;
            break;
        case 38:
            wazaKind = 28;
            break;
        case 40:
            wazaKind = 17;
            break;
        case 42:
            wazaKind = 18;
            break;
        case 43:
            wazaKind = 24;
            break;
        case 44:
            wazaKind = 23;
            break;
        case 45:
            wazaKind = 30;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[k];
            if (zukanEntry.mSpecies != 0 &&
                wazaKind == gPokemonDataTable->mEntries[zukanEntry.mSpecies].mRecord->mFieldParams->mWazaKind &&
                IsFilePokemonCaptured(k) != 0) {
                mListEntries[j] = k;
                mListCount = mListCount + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void MenuFile::BuildListKind10(ZukanSortRow *sortRows) {
    u16 k = 0;
    s32 j = 0;
    u16 entry;
    for (; j < 214; j++) {
        while (k <= 214) {
            entry = GetSortedFileEntry(sortRows, k);
            k = k + 1;
            if (entry != 0) {
                if (IsFilePokemonSeenOnly(entry) != 0 || IsFilePokemonCaptured(entry) != 0) {
                    mListEntries[j] = entry;
                    mListCount = mListCount + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::BuildListKind12() {
    u16 k = 0;
    s32 j = 0;
    s16 *listCount = &mListCount;
    for (; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            if (IsFileYakumonoSeen(k) != 0 || IsFileYakumonoReactionSeen(k) != 0) {
                mListEntries[j] = k;
                *listCount = *listCount + 1;
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void MenuFile::BuildListKind13(ZukanSortRow *sortRows) {
    u16 k = 0;
    s32 j = 0;
    u16 entry;
    for (; j < 47; j++) {
        while (k <= 47) {
            entry = GetSortedFileEntry(sortRows, k);
            k = k + 1;
            if (entry != 0) {
                if (IsFileYakumonoSeen(entry) != 0 || IsFileYakumonoReactionSeen(entry) != 0) {
                    mListEntries[j] = entry;
                    mListCount = mListCount + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::BuildListKind15() {
    s32 wazaKind;
    u16 k;
    s32 j;
    s32 requirementIndex;
    s32 amountIndex;
    switch (mListFilter) {
        case 28:
            wazaKind = 2;
            break;
        case 29:
            wazaKind = 3;
            break;
        case 30:
            wazaKind = 4;
            break;
        case 31:
            wazaKind = 5;
            break;
        case 32:
            wazaKind = 6;
            break;
        case 33:
            wazaKind = 7;
            break;
        case 34:
            wazaKind = 10;
            break;
        case 35:
            wazaKind = 9;
            break;
        case 36:
            wazaKind = 13;
            break;
        case 37:
            wazaKind = 14;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            YakumonoZukanEntry zukanEntry = mListData.mYakumonoEntries[k];
            for (requirementIndex = 0; requirementIndex < 4; requirementIndex++) {
                for (amountIndex = 0; amountIndex < 4; amountIndex++) {
                    if (wazaKind == ((YakumonoRow *) ((u8 *) gYakumonoCsv->mYakumono + zukanEntry.mYakumonoId * 80))
                                        ->mRequirements[requirementIndex]
                                        .mRequiredAmounts[amountIndex]
                                        .mId) {
                        if (IsFileYakumonoSeen(k) != 0 || IsFileYakumonoReactionSeen(k) != 0) {
                            mListEntries[j] = k;
                            mListCount = mListCount + 1;
                        }
                        requirementIndex = 4;
                        amountIndex = requirementIndex;
                    }
                }
            }
            if (mListEntries[j] != 0) {
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void MenuFile::BuildListKind16(ZukanSortRow *sortRows) {
    u16 k = 0;
    s32 j = 0;
    u16 entry;
    for (; j < 47; j++) {
        while (k <= 47) {
            entry = GetSortedFileEntry(sortRows, k);
            k = k + 1;
            if (entry != 0) {
                if (IsFileYakumonoReactionSeen(entry) != 0) {
                    mListEntries[j] = entry;
                    mListCount = mListCount + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::BuildListKind17(ZukanSortRow *sortRows) {
    u16 k = 0;
    s32 j = 0;
    u16 entry;
    for (; j < 47; j++) {
        while (k <= 47) {
            entry = GetSortedFileEntry(sortRows, k);
            k = k + 1;
            if (entry != 0) {
                if (IsFileYakumonoReactionSeen(entry) != 0) {
                    mListEntries[j] = entry;
                    mListCount = mListCount + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::UpdateListSlide() {
    switch (mListSlideState) {
        case 1:
        case 4:
            mListScrollX += 16;
            if (mListScrollX > 160) {
                mListScrollX = 160;
                mListSlideState = 0;
            }
            break;
        case 2:
            mListScrollX -= 16;
            if (mListScrollX < 0) {
                mListScrollX = 0;
                mListSlideState = 0;
            }
            break;
    }
    QueueCallTwoArgs(gCallQueue, 97, mListScrollX & 0x1ff, 0);
}

s32 MenuFile::IsFilePokemonSeenOnly(s32 entry) {
    PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[entry];
    if (IsZukanEntrySeenOnly(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], zukanEntry.mSpeciesNo) ==
        1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::IsFilePokemonCaptured(s32 entry) {
    PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[entry];
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], zukanEntry.mSpeciesNo) ==
        1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::IsFileYakumonoSeen(s32 entry) {
    YakumonoZukanEntry zukanEntry = mListData.mYakumonoEntries[entry];
    if (IsYakumonoEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], zukanEntry.mYakumonoId) ==
        1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::IsFileYakumonoReactionSeen(s32 entry) {
    YakumonoZukanEntry zukanEntry = mListData.mYakumonoEntries[entry];
    if (IsYakumonoReactionSeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                               zukanEntry.mYakumonoId) == 1) {
        return 1;
    }
    return 0;
}

void MenuFile::LoadFileDetailBg() {
    DataFile dataFile;
    CompressibleFile file;
    u32 largestSize;
    u32 yakumonoSize;
    BgDesc *bgDesc;
    BgData *chars;
    ClearDataFile(&dataFile);
    InitFile(&file);
    if (mDetailBgFile == 0) {
        OpenCompressibleFile(&file, "menubg/poke_menu.dat");
        largestSize = GetFileDataSize(&file);
        OpenCompressibleFile(&file, "menubg/menu_yaku.dat");
        yakumonoSize = GetFileDataSize(&file);
        if (largestSize < yakumonoSize) {
            largestSize = GetFileDataSize(&file);
        }
        mDetailBgFile = AllocBlock(((largestSize >> 2) + 1) << 2);
        SetBgScreenEntryCount(&mDetailBg, 0x800);
        SetBgScreenMap(&mDetailBg, mDetailScreenMap);
        InitBg(&mDetailBg, 5, 0x2800, 0x60, 0x800);
    }
    if (mListData.mHoldsPokemonList != 0) {
        OpenCompressibleFile(&file, "menubg/poke_menu.dat");
    } else {
        OpenCompressibleFile(&file, "menubg/menu_yaku.dat");
    }
    ReadFileData(&file, mDetailBgFile, 0);
    DC_FlushRange(mDetailBgFile, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, mDetailBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) GetDataFileEntry(&dataFile, 0);
    chars = bgDesc->mChars;
    if (mListData.mHoldsPokemonList == 0) {
        chars->mSize = 0x1060;
    }
    SetupBg(&mDetailBg, bgDesc, 5, 0, 0);
    if (IsFileDetailFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuFile::PrintSelectedDetail() {
    if (mListData.mHoldsPokemonList != 0) {
        PrintFilePokemonDetail(mListEntries[mScroll + mRow]);
    } else {
        PrintFileYakumonoDetail(mListEntries[mScroll + mRow]);
    }
}

static inline BOOL IsFilePokemonFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontData *CreateFilePokemonFont(FontTableRow *fontRow) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    const char *widthFileName;
    FontData *font = new FontData;
    if (font != 0) {
        u8 glyphHeight = fontRow->mGlyphHeight;
        widthFileName = fontRow->mWidthFileName;
        glyphFileName = fontRow->mGlyphFileName;
        font->mCellWidth = fontRow->mCellWidth;
        font->mGlyphHeight = glyphHeight;
        InitAndOpenFile(&file, glyphFileName);
        size = GetFileDataSize(&file);
        font->mGlyphs = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mGlyphs, 0);
        DC_FlushRange(font->mGlyphs, size);
        OpenCompressibleFile(&file, widthFileName);
        size = GetFileDataSize(&file);
        font->mWidths = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mWidths, 0);
        DC_FlushRange(font->mWidths, size);
        if (IsFilePokemonFontFileOpen(&file) != 0) {
            FS_CloseFile(&file);
        }
    }
    return font;
}

static inline FontHolder *LoadFilePokemonFont() {
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        holder->mFont = CreateFilePokemonFont(fontRow);
    }
    return holder;
}

void MenuFile::PrintFilePokemonDetail(s32 entry) {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    u16 nameTile = 125;
    PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[entry];
    u32 speciesNo = zukanEntry.mSpeciesNo;
    FontHolder *fontHolder;
    u16 *text;
    void *pixels;
    s32 textPos;
    s32 fractionPos;
    if (mDetailPage != 0) {
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        fontHolder = LoadFilePokemonFont();
        SetTextFont(&mTextPrinter, fontHolder->mFont);
        SetTextColors(&mTextPrinter, 2, 3, 1);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 2, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        if (IsFilePokemonCaptured(entry) == 0) {
            textPos = AppendMenuMessageAt(0, textBuffer, 0xd40070, 0);
        } else {
            textPos = AppendTextAt(0, textBuffer,
                                   speciesNo == 0xd5 ? GetPokemonBunrui(gMessageTextMgr, speciesNo, mDeoxysForm)
                                                     : GetPokemonBunrui(gMessageTextMgr, speciesNo, 0),
                                   0);
        }
        AppendMenuMessageAt(textPos, textBuffer, 0xd4002d, 1);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, textBuffer);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        SetTextStart(&mTextPrinter, 2, 0);
        ClearTextBuffer(&mTextPrinter);
        text = GetKindText(gMessageTextMgr, 22, 0xd40077);
        PrintText(&mTextPrinter, text);
        if (IsFilePokemonCaptured(entry) == 0) {
            AppendMenuMessageAt(0, textBuffer, 0xd40070, 1);
        } else {
            u16 totalHundredths = zukanEntry.mUnk_04;
            fractionPos = AppendMenuMessageAt(AppendUnpaddedNumberAt(0, textBuffer, totalHundredths / 100, 0),
                                              textBuffer, 0xd40089, 0);
            AppendMenuMessageAt(AppendNumberAt(fractionPos, textBuffer, totalHundredths % 100, 2, 1, 0), textBuffer,
                                0xd4008a, 1);
        }
        mTextPrinter.mPenX = 40;
        PrintText(&mTextPrinter, textBuffer);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        SetTextStart(&mTextPrinter, 2, 0);
        ClearTextBuffer(&mTextPrinter);
        text = GetKindText(gMessageTextMgr, 22, 0xd40078);
        PrintText(&mTextPrinter, text);
        if (IsFilePokemonCaptured(entry) == 0) {
            textPos = AppendMenuMessageAt(0, textBuffer, 0xd40070, 0);
        } else {
            u16 totalTenths = zukanEntry.mUnk_06;
            fractionPos = AppendMenuMessageAt(AppendUnpaddedNumberAt(0, textBuffer, totalTenths / 10, 0), textBuffer,
                                              0xd4006d, 0);
            textPos = AppendNumberAt(fractionPos, textBuffer, totalTenths % 10, 1, 1, 0);
        }
        AppendMenuMessageAt(textPos, textBuffer, 0xd4006f, 1);
        mTextPrinter.mPenX = 40;
        PrintText(&mTextPrinter, textBuffer);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        text = GetKindText(gMessageTextMgr, 22, 0xd40074);
        PrintText(&mTextPrinter, text);
        mTextPrinter.mPenX = 40;
        if (IsFilePokemonCaptured(entry) == 0) {
            AppendMenuMessageAt(0, textBuffer, 0xd40070, 1);
            PrintText(&mTextPrinter, textBuffer);
        } else {
            u8 secondTypeIndex = zukanEntry.mSecondTypeIndex;
            u8 typeIndex = zukanEntry.mTypeIndex;
            if (typeIndex == secondTypeIndex) {
                AppendMenuMessageAt(0, textBuffer, gTypeNameTextIds[typeIndex], 1);
                PrintText(&mTextPrinter, textBuffer);
            } else {
                mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
                textPos = AppendMenuMessageAt(0, textBuffer, gTypeNameTextIds[typeIndex], 0);
                textPos = AppendMenuMessageAt(textPos, textBuffer, 0xd40072, 0);
                AppendMenuMessageAt(textPos, textBuffer, gTypeNameTextIds[secondTypeIndex], 1);
                PrintText(&mTextPrinter, textBuffer);
                mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
            }
        }
        SetTextColors(&mTextPrinter, 2, 3, 1);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
        nameTile += 0x80;
    } else {
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        fontHolder = LoadFilePokemonFont();
        SetTextFont(&mTextPrinter, fontHolder->mFont);
        SetTextColors(&mTextPrinter, 2, 3, 1);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 2, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        textPos = AppendMenuMessageAt(0, textBuffer, 0xd40073, 0);
        textPos = AppendMenuMessageAt(textPos, textBuffer, 0xd4007e, 0);
        AppendNumberAt(textPos, textBuffer, entry, 3, 1, 1);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, textBuffer);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        text = GetKindText(gMessageTextMgr, 22, 0xd40079);
        PrintText(&mTextPrinter, text);
        mTextPrinter.mPenX = 75;
        if (IsFilePokemonCaptured(entry) == 0) {
            text = GetKindText(gMessageTextMgr, 22, 0xd40070);
            PrintText(&mTextPrinter, text);
        } else {
            text = GetKindText(gMessageTextMgr, 22,
                               gTypeNameTextIds[gPokemonDataTable->mEntries[zukanEntry.mSpecies].mRecord->mTypeIndex]);
            PrintText(&mTextPrinter, text);
        }
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        text = GetKindText(gMessageTextMgr, 22, 0xd40075);
        PrintText(&mTextPrinter, text);
        if (IsFilePokemonCaptured(entry) == 0) {
            mTextPrinter.mPenX = 75;
            text = GetKindText(gMessageTextMgr, 22, 0xd40070);
            PrintText(&mTextPrinter, text);
        } else if (gPokemonDataTable->mEntries[zukanEntry.mSpecies].mRecord->mFieldParams->mWazaKind == 0) {
            mTextPrinter.mPenX = 75;
            text = GetKindText(gMessageTextMgr, 22, 0xd40056);
            PrintText(&mTextPrinter, text);
        }
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        text = GetKindText(gMessageTextMgr, 22, 0xd40076);
        PrintText(&mTextPrinter, text);
        if (IsFilePokemonCaptured(entry) == 0) {
            AppendMenuMessageAt(0, textBuffer, 0xd40070, 1);
        } else if (zukanEntry.mSpecies != 0) {
            AppendMenuMessageAt(
                0, textBuffer,
                gLineTypeTextIds[gPokemonDataTable->mEntries[zukanEntry.mSpecies].mRecord->mCaptureParams->mLineType],
                1);
        } else {
            AppendTextAt(0, textBuffer, data_020e8548, 1);
        }
        mTextPrinter.mPenX = 75;
        PrintText(&mTextPrinter, textBuffer);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
        nameTile += 0x80;
    }
    SetTextBuffer(&mTextPrinter, 10, 2, &mDetailTextPixels);
    ClearTextBuffer(&mTextPrinter);
    if (IsFilePokemonSeenOnly(entry) != 0 || IsFilePokemonCaptured(entry) != 0) {
        if (speciesNo == 0xd5) {
            PrintTextCentered(&mTextPrinter, GetPokemonName(gMessageTextMgr, speciesNo, mDeoxysForm));
        } else {
            PrintTextCentered(&mTextPrinter, GetPokemonName(gMessageTextMgr, speciesNo, 0));
        }
    } else {
        PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40070));
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, nameTile << 5, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, &mDetailTextPixels);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd4007f));
    AppendNumberAt(0, textBuffer, mListData.mCapturedCount, 3, 0, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG0CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 28, 5, &mDetailTextPixels);
    if (IsFilePokemonCaptured(entry) == 0) {
        text = GetKindText(gMessageTextMgr, 22, 0xd40070);
    } else {
        text = GetKindText(gMessageTextMgr, 20, speciesNo);
    }
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG0CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0, mTextPrinter.mPixelsSize);
    FreeBlock(textBuffer);
}

static inline BOOL IsFileYakumonoFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadFileYakumonoFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsFileYakumonoFontFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

void MenuFile::PrintFileYakumonoDetail(u16 entry) {
    u16 *textBuffer = (u16 *) AllocBlock(200);
    YakumonoZukanEntry zukanEntry = mListData.mYakumonoEntries[entry];
    FontHolder *fontHolder;
    u16 *text;
    void *pixels;
    SetTextBuffer(&mTextPrinter, 14, 2, &mDetailTextPixels);
    fontHolder = LoadFileYakumonoFont();
    SetTextFont(&mTextPrinter, fontHolder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40004));
    PrintTextNewline(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40005));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0x1060, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 14, 2, &mDetailTextPixels);
    fontHolder = LoadFileYakumonoFont();
    SetTextFont(&mTextPrinter, fontHolder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, data_020e8548);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0x13e0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 13, 2, &mDetailTextPixels);
    fontHolder = LoadFileYakumonoFont();
    SetTextFont(&mTextPrinter, fontHolder->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    text = GetKindText(gMessageTextMgr, 1, gYakumonoCsv->mYakumono[zukanEntry.mYakumonoId].mNameTextId);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0x1760, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, &mDetailTextPixels);
    AppendNumberAt(AppendMenuMessageAt(0, textBuffer, 0xd4007f, 0), textBuffer, mListData.mCapturedCount, 2, 0, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 4, 1);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, textBuffer);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG0CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 28, 5, &mDetailTextPixels);
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    text = GetKindText(gMessageTextMgr, 2, gYakumonoCsv->mYakumono[zukanEntry.mYakumonoId].mDescriptionTextId);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG0CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0, mTextPrinter.mPixelsSize);
    FreeBlock(textBuffer);
}

void MenuFile::UpdateDetailSlide() {
    switch (mDetailSlideState) {
        case 1:
            mDetailScrollX -= 64;
            if (mDetailScrollX <= 0) {
                mDetailScrollX += 512;
            }
            if (mDetailScrollX < 256) {
                mDetailScrollX = 256;
                mDetailSlideState = 3;
                LoadFileDetailBg();
            }
            break;
        case 4:
            mDetailScrollX -= 64;
            if (mDetailScrollX <= 0) {
                mDetailScrollX += 512;
            }
            if (mDetailScrollX < 256) {
                mDetailScrollX = 256;
                mDetailSlideState = 5;
            }
            break;
        case 3:
            PrintSelectedDetail();
            ShowSelectedWazaIcons();
            ShowSelectedPicture();
            mDetailSlideState = 2;
            mTitleIcon.mState = 3;
            mTitleIcon.mMoveTimer = 4;
            mTitleIcon.mDelayTimer = 0;
            CloseLineScrollSplit(gLineScrollMgr, 16);
            break;
        case 2:
            mDetailScrollX -= 64;
            if (mDetailScrollX < 0) {
                mDetailScrollX = 0;
                mDetailSlideState = 0;
                mUnk_81ae = 0;
            }
            break;
        case 5:
            break;
    }
    QueueCallTwoArgs(gCallQueue, 128, mDetailScrollX & 0x1ff, 0);
}

void MenuFile::StartDetailSlide(u8 slideState) {
    if (mDetailSlideState == 0) {
        mDetailSlideState = slideState;
        mTitleIcon.mState = 4;
        mTitleIcon.mMoveTimer = 4;
        mTitleIcon.mDelayTimer = 0;
        OpenLineScrollSplit(gLineScrollMgr, 16);
    }
}

void MenuFile::PlaceDetailObjs() {
    s32 i;
    u16 entry;
    if (mShowsPokemon != 0) {
        if (mDetailPage == 0) {
            for (i = 0; i < 3; i++) {
                SetObjPosition(mWazaIconObjs[i], i * 16 + 194 - mDetailScrollX, 88);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            SetObjPosition(mWazaIconObjs[i], i * 40 + 144 - mDetailScrollX, 72);
        }
    }
    entry = mListEntries[mScroll + mRow];
    if (mListData.mHoldsPokemonList != 0) {
        PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[entry];
        SetMenuPicturePosition(gMenuMgr, (zukanEntry.mPictureOffsetX + 67 - mDetailScrollX) & 0x1ff,
                               zukanEntry.mPictureOffsetY + 112);
    } else {
        YakumonoZukanEntry zukanEntry = mListData.mYakumonoEntries[entry];
        SetMenuPicturePosition(gMenuMgr, (zukanEntry.mPictureOffsetX + 63 - mDetailScrollX) & 0x1ff,
                               zukanEntry.mPictureOffsetY + 106);
    }
}

void MenuFile::ShowSelectedPicture() {
    u16 entry = mListEntries[mScroll + mRow];
    PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[entry];
    EnumInt species = (EnumInt) zukanEntry.mSpecies;
    u16 speciesNo = zukanEntry.mSpeciesNo;
    if (species != 0 && (IsFilePokemonSeenOnly(entry) != 0 || IsFilePokemonCaptured(entry) != 0)) {
        if (speciesNo == 213) {
            ShowMenuDeoxysPicture(gMenuMgr, mDeoxysForm);
            mDeoxysForm = mDeoxysForm + 1;
            if (mDeoxysForm == 4) {
                mDeoxysForm = 0;
            }
        } else {
            ShowMenuPokemonPicture(gMenuMgr, speciesNo, 0);
        }
    } else {
        SetMenuPictureParked(gMenuMgr, 1);
    }
}

void MenuFile::ShowSelectedWazaIcons() {
    u16 entry = mListEntries[mScroll + mRow];
    s32 animId;
    s32 iconCount;
    s32 parked;
    if (mListData.mHoldsPokemonList != 0) {
        PokemonZukanEntry zukanEntry = mListData.mPokemonEntries[entry];
        u32 species = zukanEntry.mSpecies;
        s32 i;
        for (i = 0; i < 3; i++) {
            SetObjParked(mWazaIconObjs[i], 1);
        }
        if (mDetailPage == 0 && species != 0) {
            animId = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[species].mRecord->mFieldParams->mWazaKind);
            iconCount = GetWazaIconCount(gPokemonDataTable, species);
            if (animId != -1) {
                if (IsFilePokemonCaptured(entry) == 1) {
                    parked = 0;
                    for (i = 0; i < iconCount; i++) {
                        SetObjPosition(mWazaIconObjs[i], i * 16 + 194 - mDetailScrollX, 88);
                        SetObjAnim(mWazaIconObjs[i], animId);
                        SetObjParked(mWazaIconObjs[i], parked);
                    }
                }
            }
        }
        mShowsPokemon = 1;
    } else {
        mShowsPokemon = 0;
    }
}

CaptureWinObj::CaptureWinObj(s16 x, s16 y)
    : mWindowObj(0), mFile(0), mState(0), mX(x), mY(y), mTargetX(0), mTargetY(0), mOffsetX(0), mOffsetY(0),
      mDelayTimer(0) {}

CaptureWinObj::~CaptureWinObj() {
    if (mWindowObj != 0) {
        delete mWindowObj;
    }
    if (mFile != 0) {
        FreeBlock(mFile);
    }
}

static inline u32 GetCaptureWinBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsCaptureWinFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void CaptureWinObj::UpdateWindow() {
    Obj *windowObj = mWindowObj;
    if (windowObj != 0) {
        switch (mState) {
            case 1:
                if (mDelayTimer != 0) {
                    mDelayTimer = mDelayTimer - 1;
                } else {
                    mState = 2;
                    ResetObjAnim(mWindowObj);
                    SetObjAnim(mWindowObj, 0);
                    mDelayTimer = 8;
                }
                break;
            case 2:
                if (mX > mTargetX) {
                    mX = mX - 16;
                    if (mX < mTargetX) {
                        mX = mTargetX;
                    }
                } else if (mX < mTargetX) {
                    mX = mX + 16;
                    if (mX > mTargetX) {
                        mX = mTargetX;
                    }
                }
                if (mY > mTargetY) {
                    mY = mY - 16;
                    if (mY < mTargetY) {
                        mY = mTargetY;
                    }
                } else if (mY < mTargetY) {
                    mY = mY + 16;
                    if (mY > mTargetY) {
                        mY = mTargetY;
                    }
                }
                if (mX == mTargetX && mY == mTargetY) {
                    mDelayTimer = mDelayTimer - 1;
                    if (mDelayTimer == 0) {
                        mState = 3;
                        ResetObjAnim(mWindowObj);
                        SetObjAnim(mWindowObj, 1);
                    }
                }
                break;
            case 3:
                if (IsObjAnimFinished(windowObj) != 0) {
                    OpenWindowNow(mX, mY);
                }
                break;
            case 4:
                UpdateContents();
                break;
            case 5:
                mState = 6;
                ResetObjAnim(mWindowObj);
                SetObjAnim(mWindowObj, 3);
                HideContents();
                break;
            case 6:
                if (IsObjAnimFinished(windowObj) != 0) {
                    mState = 7;
                    ResetObjAnim(mWindowObj);
                    SetObjAnim(mWindowObj, 0);
                    mDelayTimer = 8;
                }
                break;
            case 7:
                if (mDelayTimer != 0) {
                    mDelayTimer = mDelayTimer - 1;
                } else {
                    if (mX > mTargetX) {
                        mX = mX - 16;
                        if (mX < mTargetX) {
                            mX = mTargetX;
                        }
                    } else if (mX < mTargetX) {
                        mX = mX + 16;
                        if (mX > mTargetX) {
                            mX = mTargetX;
                        }
                    }
                    if (mY > mTargetY) {
                        mY = mY - 16;
                        if (mY < mTargetY) {
                            mY = mTargetY;
                        }
                    } else if (mY < mTargetY) {
                        mY = mY + 16;
                        if (mY > mTargetY) {
                            mY = mTargetY;
                        }
                    }
                    if (mX == mTargetX && mY == mTargetY) {
                        mState = 0;
                    }
                }
                break;
        }
        SetObjPosition(mWindowObj, mX + mOffsetX, mY + mOffsetY);
    }
}

void CaptureWinObj::OpenWindow(s32 x, s32 y, s32 delayTimer, u8 animated) {
    if (animated != 0) {
        SetStateAndTarget(1, x, y);
        mDelayTimer = delayTimer;
    } else {
        OpenWindowNow(x, y);
    }
}

void CaptureWinObj::OpenWindowNow(s32 x, s32 y) {
    mState = 4;
    ResetObjAnim(mWindowObj);
    SetObjAnim(mWindowObj, 2);
    ShowContents();
    mX = x;
    mY = y;
}

void CaptureWinObj::LoadWindow(const char *fileName) {
    DataFile dataFile;
    CompressibleFile file;
    u8 *objDesc;
    ClearDataFile(&dataFile);
    InitFile(&file);
    if (mFile == 0) {
        OpenCompressibleFile(&file, fileName);
        mFile = AllocBlock(GetCaptureWinBufferSize(&file, 1));
        ReadFileData(&file, mFile, 0);
        DC_FlushRange(mFile, GetFileDataSize(&file));
        LoadDataFileData(&dataFile, mFile, GetFileDataSize(&file));
        objDesc = GetDataFileEntry(&dataFile, 0);
        mWindowObj = new Obj(0x1020);
        SetObjDesc(mWindowObj, objDesc, 2, 1);
        SetObjPriority(mWindowObj, 0);
        SetObjPosition(mWindowObj, mX, mY);
        SetObjReverseParts(mWindowObj, 1);
    }
    if (IsCaptureWinFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void CaptureWinObj::SetStateAndTarget(s32 state, s32 targetX, s32 targetY) {
    mState = state;
    if (targetX != -1) {
        mTargetX = targetX;
    }
    if (targetY != -1) {
        mTargetY = targetY;
    }
}

CaptureNameWinObj::CaptureNameWinObj(s16 x, s16 y) : CaptureWinObj(x, y) {
    mPaletteFile = 0;
    mPalettes = 0;
    mFlashFrames = 0;
}

CaptureNameWinObj::~CaptureNameWinObj() {
    if (mPaletteFile != 0) {
        FreeBlock(mPaletteFile);
    }
}

void CaptureNameWinObj::LoadNameWindow() {
    DataFile dataFile;
    CompressibleFile file;
    LoadWindow("menu/menu_capwin1.dat");
    if (mPaletteFile == 0) {
        ClearDataFile(&dataFile);
        InitFile(&file);
        OpenCompressibleFile(&file, "menubg/menu_capwin1_paPalt.dat");
        mPaletteFile = AllocBlock(GetCaptureWinBufferSize(&file, 1));
        ReadFileData(&file, mPaletteFile, 0);
        DC_FlushRange(mPaletteFile, GetFileDataSize(&file));
        LoadDataFileData(&dataFile, mPaletteFile, GetFileDataSize(&file));
        mPalettes = (u8 **) GetDataFileEntry(&dataFile, 0);
        if (IsCaptureWinFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
}

void CaptureNameWinObj::UpdateContents() {
    if (mFlashFrames == 0) {
        QueueSubObjPalette(mWindowObj, *mPalettes, 32);
    } else if (mFlashFrames == 60) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 62) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 64, 32);
    } else if (mFlashFrames == 64) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 66) {
        QueueSubObjPalette(mWindowObj, *mPalettes, 32);
    } else if (mFlashFrames == 68) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 70) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 64, 32);
    } else if (mFlashFrames == 72) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 74) {
        mFlashFrames = -1;
    }
    mFlashFrames = mFlashFrames + 1;
}

void CaptureNameWinObj::ShowContents() {
    mFlashFrames = 0;
}

void CaptureNameWinObj::HideContents() {}

CaptureTimeWinObj::CaptureTimeWinObj(s16 x, s16 y) : CaptureWinObj(x, y) {
    mFile = 0;
    mShownTime = 0;
}

CaptureTimeWinObj::~CaptureTimeWinObj() {
    for (s32 i = 0; i < 5; i++) {
        Obj *digitObj = mDigitObjs[i];
        if (digitObj != 0) {
            delete digitObj;
        }
    }
    if (mFile != 0) {
        FreeBlock(mFile);
    }
}

void CaptureTimeWinObj::LoadTimeWindow() {
    DataFile dataFile;
    CompressibleFile file;
    u8 *objDesc;
    LoadWindow("menu/menu_capwin3.dat");
    if (mFile == 0) {
        ClearDataFile(&dataFile);
        InitFile(&file);
        OpenCompressibleFile(&file, "menu/menu_capture.dat");
        mFile = AllocBlock(GetCaptureWinBufferSize(&file, 1));
        ReadFileData(&file, mFile, 0);
        DC_FlushRange(mFile, GetFileDataSize(&file));
        LoadDataFileData(&dataFile, mFile, GetFileDataSize(&file));
        objDesc = GetDataFileEntry(&dataFile, 0);
        mDigitObjs[0] = new Obj(0x20);
        SetObjDesc(mDigitObjs[0], objDesc, 1, 1);
        SetObjPriority(mDigitObjs[0], 0);
        SetObjParked(mDigitObjs[0], 1);
        for (s32 i = 1; i < 5; i++) {
            mDigitObjs[i] = new Obj(*mDigitObjs[0]);
        }
        if (IsCaptureWinFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
}

void CaptureTimeWinObj::ShowContents() {
    PlaceTimeDigits();
    for (s32 i = 0; i < 5; i++) {
        SetObjParked(mDigitObjs[i], 0);
    }
}

void CaptureTimeWinObj::OpenTimeWindowForKind(s32 x, s32 y, s32 delayTimer, u32 lineType, u8 animated) {
    switch (lineType) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 17:
        case 18:
            return;
        default:
            OpenWindow(x, y, delayTimer, animated);
            break;
    }
}

void CaptureTimeWinObj::HideContents() {
    for (s32 i = 0; i < 5; i++) {
        SetObjParked(mDigitObjs[i], 1);
    }
}

void CaptureTimeWinObj::UpdateContents() {
    PlaceTimeDigits();
}

void CaptureTimeWinObj::PlaceTimeDigits() {
    s32 y;
    s32 offsetX;
    offsetX = mOffsetX;
    y = (s32) mOffsetY;
    SetObjAnim(mDigitObjs[0], mShownTime / 600 % 10);
    y = (s32) (y + 125);
    SetObjPosition(mDigitObjs[0], offsetX + 166, y);
    SetObjAnim(mDigitObjs[1], mShownTime / 60 % 10);
    SetObjPosition(mDigitObjs[1], offsetX + 182, y);
    SetObjAnim(mDigitObjs[2], 10);
    SetObjPosition(mDigitObjs[2], offsetX + 197, y);
    SetObjAnim(mDigitObjs[3], mShownTime % 60 * 100 / 600 + 11);
    SetObjPosition(mDigitObjs[3], offsetX + 205, y);
    SetObjAnim(mDigitObjs[4], mShownTime % 60 * 100 / 60 % 10 + 11);
    SetObjPosition(mDigitObjs[4], offsetX + 219, y);
}

void CaptureTimeWinObj::SetShownTime(u32 shownTime) {
    mShownTime = shownTime;
}

CaptureExpWinObj::CaptureExpWinObj(s16 x, s16 y) : CaptureWinObj(x, y) {
    mIconFile = 0;
    mIconObj = 0;
    mPaletteFile = 0;
    mPalettes = 0;
    mFlashFrames = 0;
}

CaptureExpWinObj::~CaptureExpWinObj() {
    Obj *iconObj = mIconObj;
    if (iconObj != 0) {
        delete iconObj;
    }
    if (mIconFile != 0) {
        FreeBlock(mIconFile);
    }
    if (mPaletteFile != 0) {
        FreeBlock(mPaletteFile);
    }
}

void CaptureExpWinObj::LoadExpWindow() {
    DataFile dataFile;
    CompressibleFile file;
    u8 *objDesc;
    LoadWindow("menu/menu_capwin2.dat");
    ClearDataFile(&dataFile);
    InitFile(&file);
    if (mIconFile == 0) {
        OpenCompressibleFile(&file, "menu/menu_capicon.dat");
        mIconFile = AllocBlock(GetCaptureWinBufferSize(&file, 1));
        ReadFileData(&file, mIconFile, 0);
        DC_FlushRange(mIconFile, GetFileDataSize(&file));
        LoadDataFileData(&dataFile, mIconFile, GetFileDataSize(&file));
        objDesc = GetDataFileEntry(&dataFile, 0);
        mIconObj = new Obj(0x60);
        SetObjDesc(mIconObj, objDesc, 3, 1);
        SetObjPriority(mIconObj, 0);
        SetObjPosition(mIconObj, -64, -200);
        SetObjParked(mIconObj, 0);
        SetObjReverseParts(mIconObj, 1);
    }
    if (mPaletteFile == 0) {
        OpenCompressibleFile(&file, "menubg/menu_capwin2_paPalt.dat");
        mPaletteFile = AllocBlock(GetCaptureWinBufferSize(&file, 1));
        ReadFileData(&file, mPaletteFile, 0);
        DC_FlushRange(mPaletteFile, GetFileDataSize(&file));
        LoadDataFileData(&dataFile, mPaletteFile, GetFileDataSize(&file));
        mPalettes = (u8 **) GetDataFileEntry(&dataFile, 0);
    }
    if (IsCaptureWinFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void CaptureExpWinObj::OpenExpWindowForKind(s32 x, s32 y, s32 delayTimer, s32 lineType, u8 animated) {
    switch (lineType) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            return;
        case 5:
        case 6:
        case 10:
            SetObjAnim(mIconObj, 4);
            break;
        case 2:
        case 3:
        case 4:
        case 12:
            SetObjAnim(mIconObj, 0);
            break;
        case 1:
        case 7:
        case 9:
        case 13:
            SetObjAnim(mIconObj, 1);
            break;
    }
    OpenWindow(x, y, delayTimer, animated);
}

void CaptureExpWinObj::ShowContents() {
    SetObjPosition(mIconObj, 200, 47);
    mFlashFrames = 0;
}

void CaptureExpWinObj::HideContents() {
    SetObjPosition(mIconObj, -64, -200);
}

void CaptureExpWinObj::UpdateContents() {
    if (mFlashFrames == 0) {
        QueueSubObjPalette(mWindowObj, *mPalettes, 32);
    } else if (mFlashFrames == 60) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 62) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 64, 32);
    } else if (mFlashFrames == 64) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 66) {
        QueueSubObjPalette(mWindowObj, *mPalettes, 32);
    } else if (mFlashFrames == 68) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 70) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 64, 32);
    } else if (mFlashFrames == 72) {
        QueueSubObjPalette(mWindowObj, *mPalettes + 32, 32);
    } else if (mFlashFrames == 74) {
        mFlashFrames = -1;
    }
    mFlashFrames = mFlashFrames + 1;
}

MenuCapture::MenuCapture(const MenuParams &params)
    : MenuBase(params), mUnk_3b68(0), mCapture1File(0), mCapture3File(0), mCapture2File(0), mUnk_3b78(0),
      mCapture1Bg(0), mCapture3Bg(0), mCapture2Bg(0), mUnk_3c18(0), mCapture3PaletteFile(0), mColorPaletteFile(0),
      mCapture2BgDesc(0), mUnk_3c28(0), mCapture3Palettes(0), mColorPalettes(0), mNameWindow(80, -28),
      mTimeWindow(0x138, 127), mExpWindow(0x138, 47), mUnk_3cc4(0), mPaletteFrames(15), mPaletteIndex(0),
      mPictureState(0), mPictureFrames(0), mShownSpeciesNo(0), mPendingSpeciesNo(0), mShownPokemonId(0),
      mPendingPokemonId(0), mPictureBobY(0), mBobFrames(0), mBobbingUp(0), mMenuIcons(0, 3), mYesNoIcons(0, 2),
      mChoice(-1), mPickedIcon(-1), mNextMenuId(0), mState(0), mWindowOffsetSet(0) {
    DataFile dataFile;
    CompressibleFile file;
    BgDesc *bgDesc;
    mNameWindow.LoadNameWindow();
    mTimeWindow.LoadTimeWindow();
    mExpWindow.LoadExpWindow();
    ClearDataFile(&dataFile);
    InitFile(&file);
    SetSubVisiblePlanes(this, 22);
    QueueCallTwoArgs(gCallQueue, 128, 0, 0);
    QueueCallTwoArgs(gCallQueue, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 1;
    OpenCompressibleFile(&file, "menubg/menu_capture1.dat");
    mCapture1File = AllocBlock(GetCaptureWinBufferSize(&file, 1));
    ReadFileData(&file, mCapture1File, 0);
    DC_FlushRange(mCapture1File, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, mCapture1File, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&dataFile, "menu_capture1Desc");
    SetBgScreenEntryCount(&mCapture1Bg, 0x400);
    SetBgScreenMap(&mCapture1Bg, &mCapture1ScreenMap);
    InitBg(&mCapture1Bg, 4, 0x4000, 32, 0x400);
    SetupBg(&mCapture1Bg, bgDesc, 4, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_capture3.dat");
    mCapture3File = AllocBlock(GetCaptureWinBufferSize(&file, 1));
    ReadFileData(&file, mCapture3File, 0);
    DC_FlushRange(mCapture3File, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, mCapture3File, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&dataFile, "menu_capture3Desc");
    SetBgScreenEntryCount(&mCapture3Bg, 0x800);
    SetBgScreenMap(&mCapture3Bg, &mCapture3ScreenMap);
    InitBg(&mCapture3Bg, 5, 0x2400, 0x60, 0x800);
    SetupBg(&mCapture3Bg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "menubg/menu_capture2.dat");
    mCapture2File = AllocBlock(GetCaptureWinBufferSize(&file, 1));
    ReadFileData(&file, mCapture2File, 0);
    DC_FlushRange(mCapture2File, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, mCapture2File, GetFileDataSize(&file));
    mCapture2BgDesc = (BgDesc *) FindDataFileEntry(&dataFile, "menu_capture2Desc");
    SetBgScreenEntryCount(&mCapture2Bg, 0x400);
    SetBgScreenMap(&mCapture2Bg, &mCapture2ScreenMap);
    InitBg(&mCapture2Bg, 6, 0x1c00, 0x40, 0x400);
    SetupBg(&mCapture2Bg, mCapture2BgDesc, 6, 0, 0);
    OpenCompressibleFile(&file, gColorPaletteFileNames[0]);
    mColorPaletteFile = AllocBlock(GetCaptureWinBufferSize(&file, 1));
    if (params.mCaptureSpeciesNo != 0) {
        ShowCapturePokemon(this, params.mCaptureCharacterId, params.mCaptureSpeciesNo, 0);
        PrintCaptureNames(this);
    } else {
        LoadCaptureBgPalette(this, 0);
        LoadCaptureColorPalette(this, 0);
    }
    StopLineScrollsOfKind(gLineScrollMgr, 16, LINE_SCROLL_TYPE_SPLIT);
    if (IsCaptureWinFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

MenuCapture::~MenuCapture() {
    MenuCapture *menu = this;
    SetMenuPictureParked(gMenuMgr, 1);
    ReleaseMenuPicture(gMenuMgr);
    if (menu->mColorPaletteFile != 0) {
        FreeBlock(menu->mColorPaletteFile);
    }
    if (menu->mCapture3PaletteFile != 0) {
        FreeBlock(menu->mCapture3PaletteFile);
    }
    if (menu->mUnk_3c18 != 0) {
        FreeBlock(menu->mUnk_3c18);
    }
    if (menu->mUnk_3b68 != 0) {
        FreeBlock(menu->mUnk_3b68);
    }
    if (menu->mCapture3File != 0) {
        FreeBlock(menu->mCapture3File);
    }
    if (menu->mCapture2File != 0) {
        FreeBlock(menu->mCapture2File);
    }
    if (menu->mCapture1File != 0) {
        FreeBlock(menu->mCapture1File);
    }
    QueueCallTwoArgs(gCallQueue, 127, 0, 4);
    QueueCallTwoArgs(gCallQueue, 128, 0, 0);
    QueueCallTwoArgs(gCallQueue, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
}

s32 MenuCapture::UpdateMenu() {
    MenuCapture *menu = this;
    s32 iconKind;
    UpdateMenuIcons(&menu->mMenuIcons);
    UpdateMenuIcons(&menu->mYesNoIcons);
    menu->mNameWindow.UpdateWindow();
    menu->mTimeWindow.UpdateWindow();
    menu->mExpWindow.UpdateWindow();
    menu->mPaletteFrames += 1;
    if (menu->mPaletteFrames >= 15) {
        menu->mPaletteFrames = 0;
        menu->mPaletteIndex += 1;
        if (menu->mPaletteIndex >= 16) {
            menu->mPaletteIndex = 0;
        }
        QueueBgPaletteWrapper(&menu->mCapture3Bg, 5, *menu->mCapture3Palettes + (menu->mPaletteIndex << 5), 32);
    }
    UpdateCapturePictureBob(this);
    switch (menu->mState) {
        case 0:
            ClearCaptureText(this);
            PrintCaptureNames(this);
            if (IsItemObtained(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], 12) == 0) {
                mParams.mFadeInSubScreen = 0;
            }
            FadeInMenuScreens(this, 10);
            menu->mState = 1;
        case 1:
            UpdateCapturePicture(this);
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                iconKind = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                menu->mPickedIcon = iconKind;
                switch (menu->mPickedIcon) {
                    case 19:
                    case 21:
                    case 23:
                    case 24:
                        gModeMgr->func_v80(0);
                        CloseMenuIcons(&menu->mMenuIcons, (s8) (u8) menu->mPickedIcon, 5, 5, 2, 4, 4);
                        menu->mState = 2;
                        FadeOutMenuScreens(this, 0, 1, 8, 0);
                        menu->mNextMenuId = 16;
                        SetupLineScrollSplit(gLineScrollMgr, 16, 11, 5, 127);
                        OpenLineScrollSplit(gLineScrollMgr, 16);
                        break;
                    case 18:
                    case 22:
                        menu->mState = 2;
                        CloseMenuIcons(&menu->mMenuIcons, (s8) (u8) menu->mPickedIcon, 4, 4, 2, 10, 5);
                        gModeMgr->RequestCaptureEnd(0);
                        break;
                    case 20:
                        break;
                }
                if (IsMenuChoiceOpen() != 0) {
                    iconKind =
                        GetTouchedMenuIcon(&menu->mYesNoIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    if (iconKind == 34) {
                        menu->mChoice = 0;
                        mMenuFgm.Play(35);
                        CloseMenuIcons(&menu->mYesNoIcons, (s8) (u8) iconKind, 6, 6, 2, 10, 5);
                    }
                }
                iconKind = GetTouchedMenuIcon(&menu->mYesNoIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (iconKind) {
                    case 14:
                        menu->mChoice = 0;
                        mMenuFgm.Play(36);
                        CloseMenuIcons(&menu->mYesNoIcons, (s8) (u8) iconKind, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        menu->mChoice = 1;
                        mMenuFgm.Play(37);
                        CloseMenuIcons(&menu->mYesNoIcons, (s8) (u8) iconKind, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 2:
            if (IsMenuCloseDone() != 0) {
                if (menu->mNextMenuId != 0) {
                    return menu->mNextMenuId;
                }
            }
            break;
    }
    return 20;
}

static inline BOOL IsCaptureFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetCaptureBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline FontHolder *LoadCaptureTextFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsCaptureFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

void MenuCapture::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 16, 0);
    if (IsItemObtained(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], 12) == 0) {
        mParams.mTitleIconX = 24;
        mParams.mTitleIconY = -32;
    }
    SetupLineScrollSplit(gLineScrollMgr, 16, 11, 5, 127);
    OpenLineScrollSplit(gLineScrollMgr, 16);
    mNextMenuId = 0;
}

s32 MenuCapture::IsMenuCloseDone() {
    return IsSubScreenFadeDone(this);
}

s32 MenuCapture::GetMenuPick(s32 x, s32 y) {
    MenuCapture *menu = this;
    u8 iconKind;
    if (IsAnyMenuIconUsed(&menu->mMenuIcons)) {
        iconKind = GetTouchedMenuIcon(&menu->mMenuIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    if (IsAnyMenuIconUsed(&menu->mYesNoIcons)) {
        iconKind = GetTouchedMenuIcon(&menu->mYesNoIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    return -1;
}

void MenuCapture::OpenMenuIconSet(s32 setIndex) {
    MenuCapture *menu = this;
    MenuIcon **iconSlot;
    s32 bottomRightIndex;
    s32 bottomLeftIndex;
    s32 topRightIndex;
    switch (setIndex) {
        case 16:
            if (gModeMgr->IsCompeRunning(0) == 0) {
                if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
                    ShowMenuIcons(&menu->mMenuIcons, 16, 0);
                } else {
                    ShowMenuIcons(&menu->mMenuIcons, 17, 0);
                }
            } else {
                ShowMenuIcons(&menu->mMenuIcons, 20, 0);
            }
            bottomRightIndex = FindMenuIcon(&menu->mMenuIcons, 23);
            bottomLeftIndex = FindMenuIcon(&menu->mMenuIcons, 22);
            topRightIndex = FindMenuIcon(&menu->mMenuIcons, 24);
            if (bottomRightIndex == -1) {
                bottomRightIndex = FindMenuIcon(&menu->mMenuIcons, 19);
            }
            if (bottomRightIndex != -1) {
                if (menu->mMenuIcons.mIcons[bottomRightIndex] != 0) {
                    SetMenuIconOrigin(menu->mMenuIcons.mIcons[bottomRightIndex], 0x116, 214);
                }
            }
            if (bottomLeftIndex != -1) {
                iconSlot = &menu->mMenuIcons.mIcons[bottomLeftIndex];
                if (*iconSlot != 0) {
                    SetMenuIconPosition(*iconSlot, -24, 214);
                }
                if (*iconSlot != 0) {
                    SetMenuIconOrigin(*iconSlot, -24, 214);
                }
            }
            if (topRightIndex != -1) {
                iconSlot = &menu->mMenuIcons.mIcons[topRightIndex];
                if (*iconSlot != 0) {
                    SetMenuIconPosition(*iconSlot, 0x116, -24);
                }
                if (*iconSlot != 0) {
                    SetMenuIconOrigin(*iconSlot, 0x116, -24);
                }
            }
            break;
        case 15:
            OpenMenuIcons(&menu->mYesNoIcons, 15, 128, 96, 30, 0);
            menu->mChoice = -1;
            break;
    }
}

void MenuCapture::CloseMenuIconSet(s32 setIndex) {
    MenuCapture *menu = this;
    switch (setIndex) {
        case 16:
            CloseMenuIcons(&menu->mMenuIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
        case 18:
            CloseMenuIcons(&menu->mYesNoIcons, 0, 6, 6, 2, 10, 5);
            break;
    }
}

void MenuCapture::SlideInMenuIcon(s32 iconKind) {
    MenuCapture *menu = this;
    s32 iconIndex = FindMenuIcon(&menu->mMenuIcons, (s8) iconKind);
    MenuIcon **iconSlot;
    MenuIcon *icon;
    if (iconIndex == -1) {
        if (iconKind == 18) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 22);
        } else if (iconKind == 19) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 23);
        } else if (iconKind == 21) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 24);
        }
    }
    if (iconIndex != -1) {
        iconSlot = &menu->mMenuIcons.mIcons[iconIndex];
        icon = *iconSlot;
        if (icon != 0 && icon->mLoaded == 1) {
            icon->mState = 1;
        }
        if (*iconSlot != 0) {
            SetMenuIconTimers(*iconSlot, 4, 0);
        }
        if (*iconSlot != 0) {
            SetMenuIconParked(*iconSlot, 0);
        }
    }
}

void MenuCapture::SlideOutMenuIcon(s32 iconKind) {
    MenuCapture *menu = this;
    s32 iconIndex = FindMenuIcon(&menu->mMenuIcons, (s8) iconKind);
    MenuIcon **iconSlot;
    MenuIcon *icon;
    if (iconIndex == -1) {
        if (iconKind == 18) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 22);
        } else if (iconKind == 19) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 23);
        } else if (iconKind == 21) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 24);
        }
    }
    if (iconIndex != -1) {
        iconSlot = &menu->mMenuIcons.mIcons[iconIndex];
        icon = *iconSlot;
        if (icon != 0 && icon->mLoaded == 1) {
            icon->mState = 4;
        }
        if (*iconSlot != 0) {
            SetMenuIconTimers(*iconSlot, 4, 0);
        }
    }
}

void MenuCapture::SlideOutMenuEscapeIcons() {
    SlideOutMenuIcon(18);
    SlideOutMenuIcon(19);
}

void MenuCapture::ShowMenuEscapeIcons() {
    OpenMenuIconSet(16);
    SlideInMenuIcon(19);
    SlideOutMenuIcon(21);
}

void MenuCapture::SetMenuShownTime(s32 shownTime) {
    MenuCapture *menu = this;
    menu->mTimeWindow.SetShownTime(shownTime);
}

void MenuCapture::SetMenuIconKindParked(s32 iconKind, s32 parked) {
    MenuCapture *menu = this;
    s32 iconIndex = FindMenuIcon(&menu->mMenuIcons, (s8) iconKind);
    MenuIcon **iconSlot;
    if (iconIndex == -1) {
        if (iconKind == 18) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 22);
        } else if (iconKind == 19) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 23);
        } else if (iconKind == 21) {
            iconIndex = FindMenuIcon(&menu->mMenuIcons, 24);
        }
    }
    if (iconIndex != -1) {
        iconSlot = &menu->mMenuIcons.mIcons[iconIndex];
        if (*iconSlot != 0) {
            SetMenuIconParked(*iconSlot, parked);
        }
        if (*iconSlot != 0) {
            SetMenuIconEnabled(*iconSlot, parked == 0);
        }
    }
}

void MenuCapture::ShowMenuCapturePokemon(s32 pokemonId, s32 speciesNo) {
    MenuCapture *menu = this;
    menu->mPendingPokemonId = pokemonId;
    menu->mPendingSpeciesNo = speciesNo;
    mParams.mCaptureSpeciesNo = speciesNo;
    mParams.mCaptureCharacterId = pokemonId;
}

void ShowCapturePokemon(MenuCapture *owner, u16 pokemonId, u16 speciesNo, u8 animated) {
    MenuCapture *menu = owner;
    u8 lineType;
    if (menu->mShownPokemonId == 0) {
        menu->mShownSpeciesNo = speciesNo;
        menu->mShownPokemonId = pokemonId;
        if ((u16) (menu->mShownSpeciesNo + 0xffe4) <= 1) {
            if (animated == 0) {
                ShowMenuPokemonPictureEntry(gMenuMgr, menu->mShownSpeciesNo, "standObjDesc", 0);
                menu->mPictureState = 4;
            } else {
                ShowMenuPokemonPictureEntry(gMenuMgr, menu->mShownSpeciesNo, "walk_standObjDesc", 1);
                menu->mPictureState = 3;
            }
            SetMenuPicturePosition(gMenuMgr, 78, 130 - menu->mPictureBobY);
        } else {
            ShowMenuPokemonPicture(gMenuMgr, menu->mShownSpeciesNo, 0);
            if (animated == 0) {
                SetMenuPicturePosition(gMenuMgr, 78, 130);
                menu->mPictureState = 4;
            } else {
                SetMenuPicturePosition(gMenuMgr, 144, 0);
                menu->mPictureState = 1;
            }
        }
        EnumInt tableIndex = (EnumInt) menu->mShownPokemonId;
        lineType = gPokemonDataTable->mEntries[tableIndex].mRecord->mCaptureParams->mLineType;
        menu->mNameWindow.OpenWindow(80, 20, 32, animated);
        menu->mTimeWindow.OpenTimeWindowForKind(200, 127, 16, lineType, animated);
        menu->mExpWindow.OpenExpWindowForKind(200, 47, 10, lineType, animated);
        LoadCaptureBgPalette(owner, lineType);
        LoadCaptureColorPalette(owner, lineType);
        menu->mPictureFrames = 0;
    }
}

void MenuCapture::HideMenuCapturePokemon() {
    MenuCapture *menu = this;
    if ((u16) (menu->mShownSpeciesNo + 0xffe4) <= 1) {
        ShowMenuPokemonPictureEntry(gMenuMgr, menu->mShownSpeciesNo, "stand_walkObjDesc", 1);
        SetMenuPicturePosition(gMenuMgr, 78, 130 - menu->mPictureBobY);
        menu->mPictureState = 6;
    } else {
        menu->mPictureState = 5;
        menu->mPictureFrames = 0;
    }
    menu->mNameWindow.SetStateAndTarget(5, 80, -28);
    menu->mTimeWindow.SetStateAndTarget(5, 0x138, 127);
    menu->mExpWindow.SetStateAndTarget(5, 0x138, 47);
    LoadCaptureBgPalette(this, 0);
    LoadCaptureColorPalette(this, 0);
    if (menu->mPendingPokemonId == 0) {
        mParams.mCaptureSpeciesNo = 0;
        mParams.mCaptureCharacterId = 0;
    }
}

void UpdateCapturePicture(MenuCapture *owner) {
    MenuCapture *menu = owner;
    s32 x;
    s32 y;
    switch (menu->mPictureState) {
        case 0:
            if (menu->mPendingPokemonId != 0) {
                ShowCapturePokemon(owner, menu->mPendingPokemonId, menu->mPendingSpeciesNo, 1);
                menu->mPendingPokemonId = 0;
                menu->mPendingSpeciesNo = 0;
                PrintCaptureNames(owner);
            }
            break;
        case 1:
            menu->mPictureFrames += 1;
            x = (s16) GetMenuPictureX(gMenuMgr);
            y = (s16) GetMenuPictureY(gMenuMgr);
            y = (s16) (y + menu->mPictureFrames / 3 * 2);
            SetMenuPicturePosition(gMenuMgr, (s16) (x - 4), y);
            if ((s16) (x - 4) <= 78) {
                menu->mPictureFrames = 0;
                menu->mPictureState = 2;
                SetMenuPicturePosition(gMenuMgr, 78, 130);
            }
            break;
        case 3:
            if (IsMenuPictureAnimDone(gMenuMgr) != 0) {
                ShowMenuPokemonPictureEntry(gMenuMgr, menu->mShownSpeciesNo, "standObjDesc", 1);
                menu->mPictureState = 4;
            }
            SetMenuPicturePosition(gMenuMgr, 78, 130 - menu->mPictureBobY);
            break;
        case 2: {
            menu->mPictureFrames += 1;
            if (menu->mPictureFrames < 5) {
                s32 hopOffsets[5] = {0, 3, 5, 4, 2};
                SetMenuPicturePosition(gMenuMgr, 78, 130 - hopOffsets[menu->mPictureFrames]);
            } else {
                SetMenuPicturePosition(gMenuMgr, 78, 130);
                menu->mPictureState = 4;
            }
            break;
        }
        case 4:
            SetMenuPicturePosition(gMenuMgr, 78, 130 - menu->mPictureBobY);
            if (menu->mPendingPokemonId != 0) {
                owner->HideMenuCapturePokemon();
            }
            break;
        case 5:
            menu->mPictureFrames += 1;
            x = (s16) GetMenuPictureX(gMenuMgr);
            y = (s16) GetMenuPictureY(gMenuMgr);
            y = (s16) (y - (4 - menu->mPictureFrames / 3));
            SetMenuPicturePosition(gMenuMgr, (s16) (x - 2), y);
            if ((s16) (x - 2) <= -8) {
                menu->mPictureState = 0;
                menu->mShownSpeciesNo = 0;
                menu->mShownPokemonId = 0;
                SetMenuPictureParked(gMenuMgr, 1);
            }
            break;
        case 6:
            SetMenuPicturePosition(gMenuMgr, 78, 130 - menu->mPictureBobY);
            if (IsMenuPictureAnimDone(gMenuMgr) != 0) {
                menu->mPictureState = 0;
                menu->mShownSpeciesNo = 0;
                menu->mShownPokemonId = 0;
                SetMenuPictureParked(gMenuMgr, 1);
            }
            break;
    }
}

void ClearCaptureText(MenuCapture *owner) {
    MenuCapture *menu = owner;
    FontHolder *holder;
    u32 *pixels;
    SetTextBuffer(&menu->mTextPrinter, 28, 2, menu->mTextPixels);
    holder = LoadCaptureTextFont();
    SetTextFont(&menu->mTextPrinter, holder->mFont);
    SetTextColors(&menu->mTextPrinter, 2, 3, 1);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&menu->mTextPrinter, 2, 0);
    SetTextSpacing(&menu->mTextPrinter, 0, 3);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintText(&menu->mTextPrinter, data_020e8548);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixels = menu->mTextPrinter.mPixels;
    LoadBG0CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&menu->mCapture1Bg)) + 0x200, menu->mTextPrinter.mPixelsSize);
}

void PrintCaptureNames(MenuCapture *owner) {
    MenuCapture *menu = owner;
    FontHolder *holder;
    u16 *text;
    SetTextBuffer(&menu->mTextPrinter, 10, 2, menu->mTextPixels + 0x380);
    holder = LoadCaptureTextFont();
    SetTextFont(&menu->mTextPrinter, holder->mFont);
    SetTextColors(&menu->mTextPrinter, 2, 3, 1);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&menu->mTextPrinter, 0, 0);
    SetTextSpacing(&menu->mTextPrinter, 0, 2);
    if (menu->mShownPokemonId != 0) {
        text = GetKindText(gMessageTextMgr, 22, 0xd40019);
    } else {
        text = data_020e8548;
    }
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, text);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels,
                      menu->mTimeWindow.mWindowObj->mCharsVram->mBlock->mStart + 0x1a0, menu->mTextPrinter.mPixelsSize);
    SetTextBuffer(&menu->mTextPrinter, 10, 2, menu->mTextPixels + 0x420);
    SetTextColors(&menu->mTextPrinter, 2, 3, 1);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    if (menu->mShownPokemonId != 0) {
        text = GetPokemonName(gMessageTextMgr, menu->mShownSpeciesNo, 0);
    } else {
        text = data_020e8548;
    }
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, text);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels,
                      menu->mNameWindow.mWindowObj->mCharsVram->mBlock->mStart + 0xc0, menu->mTextPrinter.mPixelsSize);
}

void MenuCapture::SetMenuWindowOffset(s32 *offset) {
    MenuCapture *menu = this;
    s32 offsetX;
    s32 offsetY;
    menu->mWindowOffsetSet = 1;
    offsetX = offset[0] >> 8;
    offsetY = offset[2] >> 8;
    QueueCallTwoArgs(gCallQueue, 128, offsetX, offsetY);
    QueueCallTwoArgs(gCallQueue, 129, offsetX, offsetY);
    menu->mNameWindow.mOffsetX = offsetX;
    menu->mNameWindow.mOffsetY = offsetY;
    menu->mTimeWindow.mOffsetX = offsetX;
    menu->mTimeWindow.mOffsetY = offsetY;
    menu->mExpWindow.mOffsetX = offsetX;
    menu->mExpWindow.mOffsetY = offsetY;
}

void MenuCapture::ClearMenuWindowOffset() {
    MenuCapture *menu = this;
    if (menu->mWindowOffsetSet != 0) {
        menu->mWindowOffsetSet = 0;
        QueueCallTwoArgs(gCallQueue, 128, 0, 0);
        QueueCallTwoArgs(gCallQueue, 129, 0, 0);
        menu->mNameWindow.mOffsetX = 0;
        menu->mNameWindow.mOffsetY = 0;
        menu->mTimeWindow.mOffsetX = 0;
        menu->mTimeWindow.mOffsetY = 0;
        menu->mExpWindow.mOffsetX = 0;
        menu->mExpWindow.mOffsetY = 0;
    }
}

void LoadCaptureBgPalette(MenuCapture *owner, s32 lineType) {
    MenuCapture *menu = owner;
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, gCapture3PaletteFileNames[lineType]);
    if (menu->mCapture3PaletteFile == 0) {
        menu->mCapture3PaletteFile = AllocBlock(GetCaptureBufferSize(&file, 1));
    }
    ReadFileData(&file, menu->mCapture3PaletteFile, 0);
    DC_FlushRange(menu->mCapture3PaletteFile, GetFileDataSize(&file));
    LoadDataFileData(&data, menu->mCapture3PaletteFile, GetFileDataSize(&file));
    menu->mCapture3Palettes = (u8 **) GetDataFileEntry(&data, 0);
    if (IsCaptureFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void LoadCaptureColorPalette(MenuCapture *owner, s32 lineType) {
    MenuCapture *menu = owner;
    DataFile data;
    CompressibleFile file;
    if (gCaptureColors[lineType].mPaletteIndex != -1) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, gColorPaletteFileNames[gCaptureColors[lineType].mFileIndex]);
        ReadFileData(&file, menu->mColorPaletteFile, 0);
        DC_FlushRange(menu->mColorPaletteFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mColorPaletteFile, GetFileDataSize(&file));
        menu->mColorPalettes = (u8 **) GetDataFileEntry(&data, 0);
        QueueBgPaletteWrapper(&menu->mCapture2Bg, 6,
                              *menu->mColorPalettes + (gCaptureColors[lineType].mPaletteIndex << 5), 64);
        if (IsCaptureFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    } else {
        QueueBgPaletteWrapper(&menu->mCapture2Bg, 6, menu->mCapture2BgDesc->mPalette->mData, 64);
    }
}

void UpdateCapturePictureBob(MenuCapture *owner) {
    MenuCapture *menu = owner;
    u16 bobFrames = menu->mBobFrames;
    if (bobFrames < 10) {
        if ((bobFrames & 3) == 0) {
            if (menu->mBobbingUp == 0) {
                menu->mPictureBobY -= 1;
            } else {
                menu->mPictureBobY += 1;
            }
        }
    } else if (bobFrames < 20) {
        if ((bobFrames & 1) == 0) {
            if (menu->mBobbingUp == 0) {
                menu->mPictureBobY -= 1;
            } else {
                menu->mPictureBobY += 1;
            }
        }
    } else if (bobFrames < 30) {
        if ((bobFrames & 3) == 0) {
            if (menu->mBobbingUp == 0) {
                menu->mPictureBobY -= 1;
            } else {
                menu->mPictureBobY += 1;
            }
        }
    } else {
        u16 bobbingUp = menu->mBobbingUp;
        if (bobbingUp == 0 && bobFrames == 40) {
            menu->mBobFrames = 0;
            menu->mBobbingUp = 1;
        } else if (bobbingUp != 0 && bobFrames == 50) {
            menu->mBobFrames = 0;
            menu->mBobbingUp = 0;
        }
    }
    menu->mBobFrames += 1;
    QueueCallTwoArgs(gCallQueue, 129, 0, menu->mPictureBobY);
}

MenuContest::MenuContest(const MenuParams &params)
    : MenuBase(params), mBgFile(0), mBg(0), mMenuIcons(0, 3), mYesNoIcons(0, 2), mChoice(-1), mStandObjDesc(0),
      mObjFile(0), mLabelObj(0), mShownTime(-1), mShownScore(-1), mShownRemovedCount(-1), mPendingAmount(0),
      mInputDisabled(0) {
    SetSubVisiblePlanes(this, 20);
    LoadContestBg(this);
    LoadContestObjs(this);
    PrintContestLabels(this);
    FadeInMenuScreens(this, 10);
}

MenuContest::~MenuContest() {
    for (s32 i = 0; i < 4; i++) {
        Obj *digitObj = mRemovedCountDigitObjs[i];
        if (digitObj != 0) {
            delete digitObj;
        }
    }
    for (s32 i = 0; i < 7; i++) {
        Obj *digitObj = mScoreDigitObjs[i];
        if (digitObj != 0) {
            delete digitObj;
        }
    }
    for (s32 i = 0; i < 3; i++) {
        Obj *markObj = mTimeMarkObjs[i];
        if (markObj != 0) {
            delete markObj;
        }
    }
    for (s32 i = 0; i < 5; i++) {
        Obj *digitObj = mTimeDigitObjs[i];
        if (digitObj != 0) {
            delete digitObj;
        }
    }
    {
        Obj *labelObj = mLabelObj;
        if (labelObj != 0) {
            delete labelObj;
        }
    }
    if (mBgFile != 0) {
        FreeBlock(mBgFile);
    }
    if (mObjFile != 0) {
        FreeBlock(mObjFile);
    }
}

s32 MenuContest::UpdateMenu() {
    s32 menuPick;
    s32 contestPick;
    UpdateMenuIcons(&mMenuIcons);
    UpdateMenuIcons(&mYesNoIcons);
    UpdateContestTimeDisplay();
    UpdateContestScoreDisplay();
    UpdateContestRemovedDisplay();
    if (mInputDisabled == 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            menuPick = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            if (menuPick == 18 || menuPick == 22) {
                mInputDisabled = 1;
                CloseMenuIcons(&mMenuIcons, (s8) (u8) menuPick, 4, 4, 2, 10, 5);
                gModeMgr->RequestCaptureEnd(0);
            }
        }
        contestPick = GetContestPick(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        switch (contestPick) {
            case 14:
                mChoice = 0;
                mMenuFgm.Play(36);
                CloseMenuIcons(&mYesNoIcons, (s8) (u8) contestPick, 6, 6, 2, 10, 5);
                break;
            case 15:
                mChoice = 1;
                mMenuFgm.Play(37);
                CloseMenuIcons(&mYesNoIcons, (s8) (u8) contestPick, 6, 6, 2, 10, 5);
                break;
        }
    }
    return 28;
}

static inline BOOL IsContestFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetContestBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline FontData *CreateContestFont(FontTableRow *fontRow) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    const char *widthFileName;
    FontData *font = new FontData;
    if (font != 0) {
        u8 glyphHeight = fontRow->mGlyphHeight;
        widthFileName = fontRow->mWidthFileName;
        glyphFileName = fontRow->mGlyphFileName;
        font->mCellWidth = fontRow->mCellWidth;
        font->mGlyphHeight = glyphHeight;
        InitAndOpenFile(&file, glyphFileName);
        size = GetFileDataSize(&file);
        font->mGlyphs = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mGlyphs, 0);
        DC_FlushRange(font->mGlyphs, size);
        OpenCompressibleFile(&file, widthFileName);
        size = GetFileDataSize(&file);
        font->mWidths = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mWidths, 0);
        DC_FlushRange(font->mWidths, size);
        if (IsContestFileOpen(&file) != 0) {
            FS_CloseFile(&file);
        }
    }
    return font;
}

static inline FontHolder *LoadContestFont() {
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        holder->mFont = CreateContestFont(fontRow);
    }
    return holder;
}

void MenuContest::StartMenuClose() {
    FadeOutMenuScreens(this, 1, 1, 10, 0);
    mInputDisabled = 1;
}

s32 MenuContest::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this)) {
        if (IsSubScreenFadeDone(this)) {
            return 1;
        }
    }
    return 0;
}

s32 MenuContest::GetMenuPick(s32 x, s32 y) {
    u8 iconKind;
    if (IsAnyMenuIconUsed(&mMenuIcons)) {
        iconKind = GetTouchedMenuIcon(&mMenuIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    if (IsAnyMenuIconUsed(&mYesNoIcons)) {
        iconKind = GetTouchedMenuIcon(&mYesNoIcons, x, y);
        if (iconKind != 0) {
            return iconKind;
        }
    }
    return -1;
}

s32 GetContestPick(MenuContest *menu, s32 x, s32 y) {
    if (IsAnyMenuIconOpen(&menu->mYesNoIcons)) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            u8 icon = GetTouchedMenuIcon(&menu->mYesNoIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mYesNoIcons.mOpenTimer == 0) {
            if (GetPressedKeys(&gInputMgr->mInput) & 1) {
                return 14;
            }
            if (GetPressedKeys(&gInputMgr->mInput) & 2) {
                return 15;
            }
        }
    }
    return -1;
}

void MenuContest::OpenMenuIconSet(s32 setIndex) {
    MenuIcon **iconSlot;
    s32 iconIndex;
    switch (setIndex) {
        case 19:
            ShowMenuIcons(&mMenuIcons, 20, 0);
            iconIndex = FindMenuIcon(&mMenuIcons, 22);
            iconSlot = &mMenuIcons.mIcons[iconIndex];
            if (mMenuIcons.mIcons[iconIndex] != 0) {
                SetMenuIconPosition(mMenuIcons.mIcons[iconIndex], -24, 214);
            }
            if (*iconSlot != 0) {
                SetMenuIconOrigin(*iconSlot, -24, 214);
            }
            break;
        case 15:
            OpenMenuIcons(&mYesNoIcons, 15, 128, 96, 30, 0);
            mChoice = -1;
            break;
    }
}

void MenuContest::CloseMenuIconSet(s32 setIndex) {
    switch (setIndex) {
        case 19:
            CloseMenuIcons(&mMenuIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            CloseMenuIcons(&mYesNoIcons, 0, 6, 6, 2, 10, 5);
            break;
    }
}

void MenuContest::SlideInMenuIcon(s32 iconKind) {
    s32 iconIndex = FindMenuIcon(&mMenuIcons, (signed char) iconKind);
    MenuIcon **iconSlot;
    if (iconIndex == -1 && iconKind == 18) {
        iconIndex = FindMenuIcon(&mMenuIcons, 22);
    }
    if (iconIndex != -1) {
        MenuIcon *icon;
        iconSlot = &mMenuIcons.mIcons[iconIndex];
        icon = mMenuIcons.mIcons[iconIndex];
        if (icon != 0 && icon->mLoaded == 1) {
            icon->mState = 1;
        }
        if (*iconSlot != 0) {
            SetMenuIconTimers(*iconSlot, 8, 0);
        }
        if (*iconSlot != 0) {
            SetMenuIconParked(*iconSlot, 0);
        }
    }
}

void MenuContest::SlideOutMenuIcon(s32 iconKind) {
    s32 iconIndex = FindMenuIcon(&mMenuIcons, (signed char) iconKind);
    MenuIcon **iconSlot;
    if (iconIndex == -1 && iconKind == 18) {
        iconIndex = FindMenuIcon(&mMenuIcons, 22);
    }
    if (iconIndex != -1) {
        MenuIcon *icon;
        iconSlot = &mMenuIcons.mIcons[iconIndex];
        icon = mMenuIcons.mIcons[iconIndex];
        if (icon != 0 && icon->mLoaded == 1) {
            icon->mState = 4;
        }
        if (*iconSlot != 0) {
            SetMenuIconTimers(*iconSlot, 8, 0);
        }
    }
}

void MenuContest::SlideOutMenuEscapeIcons() {
    SlideOutMenuIcon(18);
}

void MenuContest::AddMenuContestAmount(s32 amount) {
    mPendingAmount += amount;
}

void LoadContestBg(MenuContest *menu) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/capture_taikai_BG.dat");
    menu->mBgFile = AllocBlock(GetContestBufferSize(&file, 1));
    ReadFileData(&file, menu->mBgFile, 0);
    DC_FlushRange(menu->mBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, menu->mBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "capture_taikai_BGDesc");
    SetBgScreenEntryCount(&menu->mBg, 0x400);
    SetBgScreenMap(&menu->mBg, &menu->mScreenMap);
    InitBg(&menu->mBg, 6, 0x4000, 0x80, 0x400);
    SetupBg(&menu->mBg, bgDesc, 6, 0, 0);
    if (IsContestFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void LoadContestObjs(MenuContest *owner) {
    DataFile data;
    CompressibleFile file;
    s32 i;
    s32 x;
    if (owner->mObjFile == 0) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "menu/capture_taikai.dat");
        owner->mObjFile = AllocBlock(GetContestBufferSize(&file, 1));
        ReadFileData(&file, owner->mObjFile, 0);
        DC_FlushRange(owner->mObjFile, GetFileDataSize(&file));
        LoadDataFileData(&data, owner->mObjFile, GetFileDataSize(&file));
        owner->mStandObjDesc = FindDataFileEntry(&data, "standObjDesc");
        if (IsContestFileOpen(&file) != 0) {
            FS_CloseFile(&file);
        }
    }
    if (owner->mLabelObj == 0) {
        owner->mLabelObj = new Obj(32);
        SetObjDesc(owner->mLabelObj, owner->mStandObjDesc, 4, 1);
        SetObjAnim(owner->mLabelObj, 30);
        SetObjPosition(owner->mLabelObj, 128, 96);
    }
    x = 40;
    for (i = 0; i < 5; i++) {
        owner->mTimeDigitObjs[i] = new Obj(*owner->mLabelObj);
        SetObjPosition(owner->mTimeDigitObjs[i], x, 60);
        if ((i & 1) == 0) {
            x += 48;
        } else {
            x += 40;
        }
    }
    x = 60;
    for (i = 0; i < 3; i++) {
        owner->mTimeMarkObjs[i] = new Obj(*owner->mLabelObj);
        SetObjAnim(owner->mTimeMarkObjs[i], 31);
        SetObjPosition(owner->mTimeMarkObjs[i], x, 32);
        if ((i & 1) == 0) {
            x += 84;
        } else {
            x += 8;
        }
    }
    for (i = 0; i < 7; i++) {
        owner->mScoreDigitObjs[i] = new Obj(*owner->mLabelObj);
        SetObjPosition(owner->mScoreDigitObjs[i], i * 15 + 89, 122);
    }
    for (i = 0; i < 4; i++) {
        owner->mRemovedCountDigitObjs[i] = new Obj(*owner->mLabelObj);
        SetObjPosition(owner->mRemovedCountDigitObjs[i], i * 12 + 150, 166);
    }
    owner->UpdateContestTimeDisplay();
    owner->UpdateContestScoreDisplay();
    owner->UpdateContestRemovedDisplay();
}

void PrintContestLabels(MenuContest *menu) {
    FontHolder *holder;
    u32 dest;
    SetTextBuffer(&menu->mTextPrinter, 12, 2, OFFSET_PTR(u32, menu, 0x44));
    holder = LoadContestFont();
    SetTextFont(&menu->mTextPrinter, holder->mFont);
    SetTextColors(&menu->mTextPrinter, 1, 2, 0);
    menu->mTextPrinter.mFlags &= ~2;
    SetTextStart(&menu->mTextPrinter, 0, 0);
    SetTextSpacing(&menu->mTextPrinter, 0, 2);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40028));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    dest = menu->mLabelObj->mCharsVram->mBlock->mStart + 0x1280;
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels, dest,
                      menu->mTextPrinter.mPixelsSize);
    SetTextBuffer(&menu->mTextPrinter, 8, 2, OFFSET_PTR(u32, menu, 0x44) + 0xc0);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40029));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    dest = menu->mLabelObj->mCharsVram->mBlock->mStart + 0x1580;
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels, dest,
                      menu->mTextPrinter.mPixelsSize);
    SetTextBuffer(&menu->mTextPrinter, 5, 2, OFFSET_PTR(u32, menu, 0x44) + 0x140);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd4002a));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    dest = menu->mLabelObj->mCharsVram->mBlock->mStart + 0x1780;
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels, dest,
                      menu->mTextPrinter.mPixelsSize);
    SetTextBuffer(&menu->mTextPrinter, 13, 2, OFFSET_PTR(u32, menu, 0x44) + 0x190);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd4002b));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    dest = menu->mLabelObj->mCharsVram->mBlock->mStart + 0x18c0;
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels, dest,
                      menu->mTextPrinter.mPixelsSize);
    SetTextBuffer(&menu->mTextPrinter, 5, 2, OFFSET_PTR(u32, menu, 0x44) + 0x260);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd4002c));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    dest = menu->mLabelObj->mCharsVram->mBlock->mStart + 0x1c00;
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels, dest,
                      menu->mTextPrinter.mPixelsSize);
}

void MenuContest::UpdateContestTimeDisplay() {
    u32 time;
    u32 pendingAmount;
    u32 minutes;
    u32 seconds;
    u32 hundredths;
    s32 i;

    pendingAmount = mPendingAmount;
    if (pendingAmount != 0) {
        if ((s32) pendingAmount < 20) {
            gModeMgr->NopModeBase(0, pendingAmount);
            mPendingAmount = 0;
        } else {
            gModeMgr->NopModeBase(0, 20);
            mPendingAmount = mPendingAmount - 20;
        }
    }
    time = gModeMgr->GetPlayerTrialTime(0);
    if (time >= 0x8ca0) {
        time = 0x8c9f;
    }
    if (mShownTime == time) {
        return;
    }
    if (mShownTime > 0x258 && time <= 0x258) {
        for (i = 0; i < 5; i++) {
            mTimeDigitObjs[i]->mPaletteOffset = 1;
        }
        for (i = 0; i < 3; i++) {
            mTimeMarkObjs[i]->mPaletteOffset = 1;
        }
    } else if (mShownTime <= 0x258 && time > 0x258) {
        for (i = 0; i < 5; i++) {
            mTimeDigitObjs[i]->mPaletteOffset = 0;
        }
        for (i = 0; i < 3; i++) {
            mTimeMarkObjs[i]->mPaletteOffset = 0;
        }
    }
    mShownTime = time;
    if (time < 0x8c9f) {
        minutes = time / 3600;
        seconds = (time - minutes * 3600) / 60;
        hundredths = (time % 60) * 100 / 60;
    } else {
        minutes = 9;
        seconds = 59;
        hundredths = 99;
    }
    SetObjAnim(mTimeDigitObjs[0], minutes + 20);
    SetObjAnim(mTimeDigitObjs[1], seconds / 10 + 20);
    SetObjAnim(mTimeDigitObjs[2], seconds % 10 + 20);
    SetObjAnim(mTimeDigitObjs[3], hundredths / 10 + 20);
    SetObjAnim(mTimeDigitObjs[4], hundredths % 10 + 20);
}

void MenuContest::UpdateContestScoreDisplay() {
    u32 score;
    s32 i;
    s32 showsDigit;

    score = gModeMgr->GetTrialScore(0);
    if (score >= 0x98967f) {
        score = 0x98967f;
    }
    if (mShownScore != score) {
        mShownScore = score;
        showsDigit = 1;
        for (i = 0; i < 7; i++) {
            if (showsDigit) {
                SetObjParked(mScoreDigitObjs[6 - i], 0);
                SetObjAnim(mScoreDigitObjs[6 - i], score % 10 + 10);
                score = score / 10;
                if (score == 0) {
                    showsDigit = 0;
                }
            } else {
                SetObjParked(mScoreDigitObjs[6 - i], 1);
            }
        }
    }
}

void MenuContest::UpdateContestRemovedDisplay() {
    u32 removedCount;
    s32 i;
    s32 showsDigit;

    removedCount = gModeMgr->GetTrialRemovedCount(0);
    if (removedCount >= 0x270f) {
        removedCount = 0x270f;
    }
    if (mShownRemovedCount != removedCount) {
        mShownRemovedCount = removedCount;
        showsDigit = 1;
        for (i = 0; i < 4; i++) {
            if (showsDigit) {
                SetObjParked(mRemovedCountDigitObjs[3 - i], 0);
                SetObjAnim(mRemovedCountDigitObjs[3 - i], removedCount % 10);
                removedCount = removedCount / 10;
                if (removedCount == 0) {
                    showsDigit = 0;
                }
            } else {
                SetObjParked(mRemovedCountDigitObjs[3 - i], 1);
            }
        }
    }
}

MenuClearChecker::MenuClearChecker(const MenuParams &params)
    : MenuPlayerSub(params), mRecord1BgFile(0), mRecord2BgFile(0), mRecord1Bg(0), mRecord2Bg(0), mRecord2IconFile(0),
      mRecord1IconFile(0), mCloseButton(0), mScrollBar(3) {
    mScrollY = 0;
    mState = 0;
    mScrollState = 0;
    mScroll = 0;
    mRowsMoving = 0;
    SetBgHandleBg(*this, 2);
    LoadPlayerSub(this);
    PrintPlayerDataIfLoaded(this);
    LoadMenuTitleIcon(&mTitleIcon, gMenuIconDataTable[9].mFileName);
    SetObjPosition(&mTitleIcon.mObj, 24, -32);
    SetObjParked(&mTitleIcon.mObj, 0);
    mTitleIcon.mState = 3;
    mTitleIcon.mMoveTimer = 8;
    mTitleIcon.mDelayTimer = 0;
}

MenuClearChecker::~MenuClearChecker() {
    s32 i;
    WhitePaletteCursorObj *obj;

    obj = mCloseButton;
    if (obj != 0) {
        delete obj;
    }
    for (i = 0; i < 4; i++) {
        obj = mRowObjs[i];
        if (obj != 0) {
            delete obj;
        }
    }
    if (mRecord1IconFile != 0) {
        FreeBlock(mRecord1IconFile);
    }
    if (mRecord2IconFile != 0) {
        FreeBlock(mRecord2IconFile);
    }
    if (mRecord1BgFile != 0) {
        FreeBlock(mRecord1BgFile);
    }
    if (mRecord2BgFile != 0) {
        FreeBlock(mRecord2BgFile);
    }
    DeactivateBgHandle(*this);
    QueueCallOneArg(gCallQueue, 0x56, 1);
}

s32 MenuClearChecker::UpdateMenu() {
    s32 touchX;
    s32 touchY;
    s32 jumpDownRow;
    s32 lastRow;
    s32 jumpUpRow;
    s32 jumpDownParked;
    s32 jumpDownStartX;
    s32 jumpDownTargetX;
    s32 jumpDownDelay;
    s32 stepDownDelay;
    s32 stepDownParked;
    s32 jumpUpParked;
    s32 jumpUpStartX;
    s32 jumpUpTargetX;
    s32 jumpUpDelay;
    s32 stepUpDelay;
    s32 stepUpParked;
    s32 i;
    s32 reusedIndex;
    s32 stepDownX;
    s32 stepUpX;
    u8 barScroll;
    u8 oldScroll;

    UpdateMenuTitleIcon(&mTitleIcon);
    UpdatePlayerSub(this);
    switch (mState) {
        case 0:
            LoadClearCheckerBg(this);
            LoadClearCheckerIcons(this);
            mState = 2;
            FadeInMenuScreens(this, 10);
            break;
        case 2:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            touchX = gInputMgr->mInput.mTouchX;
            touchY = gInputMgr->mInput.mTouchY;
            UpdateScrollBar(&mScrollBar, touchX, touchY);
            if (mRowsMoving == 1) {
                for (i = 0; i < 4; i++) {
                    if (mRowObjs[i]->mCursorObj.mDelayed != 0) {
                        break;
                    }
                    if (mRowObjs[i]->mCursorObj.mMoving != 0) {
                        break;
                    }
                }
                if (i == 4) {
                    mRowsMoving = 0;
                }
            }
            if (mRowsMoving == 0) {
                barScroll = mScrollBar.mScroll;
                oldScroll = mScroll;
                if (barScroll != oldScroll) {
                    lastRow = oldScroll + 3;
                    reusedIndex = lastRow % 4;
                    if (oldScroll < barScroll) {
                        if (barScroll - oldScroll > 1) {
                            mScroll = barScroll - 1;
                            jumpDownParked = 0;
                            jumpDownDelay = 0;
                            for (i = 0; i < 4; i++) {
                                jumpDownRow = mScroll + i;
                                PrintClearCheckerValue(this, jumpDownRow % 4, (signed char) jumpDownRow);
                                SetCursorObjParked(&mRowObjs[(mScroll + i) % 4]->mCursorObj, jumpDownParked);
                                jumpDownStartX = GetObjX(&mRowObjs[0]->mCursorObj);
                                SetCursorObjPosition(&mRowObjs[(mScroll + i) % 4]->mCursorObj, jumpDownStartX,
                                                     i * 48 + 64);
                                jumpDownTargetX = GetObjX(&mRowObjs[i]->mCursorObj);
                                StartCursorObjMove(&mRowObjs[(mScroll + i) % 4]->mCursorObj, jumpDownTargetX,
                                                   (i - 1) * 48 + 64, jumpDownDelay, 16);
                            }
                        } else {
                            PrintClearCheckerValue(this, reusedIndex, (signed char) lastRow);
                            stepDownX = GetObjX(&mRowObjs[0]->mCursorObj);
                            SetCursorObjPosition(&mRowObjs[reusedIndex]->mCursorObj, (s16) stepDownX, 0xd0);
                            stepDownDelay = 0;
                            stepDownParked = 0;
                            for (i = 0; i < 4; i++) {
                                stepDownX = GetObjX(&mRowObjs[i]->mCursorObj);
                                StartCursorObjMove(&mRowObjs[(mScroll + i) % 4]->mCursorObj, stepDownX,
                                                   (i - 1) * 48 + 64, stepDownDelay, 16);
                                SetCursorObjParked(&mRowObjs[(mScroll + i) % 4]->mCursorObj, stepDownParked);
                            }
                        }
                        StartClearCheckerScroll(this, 2);
                        mScroll = mScroll + 1;
                    } else {
                        if (oldScroll - barScroll > 1) {
                            mScroll = barScroll;
                            jumpUpParked = 0;
                            jumpUpDelay = 0;
                            for (i = 0; i < 4; i++) {
                                jumpUpRow = mScroll + i;
                                PrintClearCheckerValue(this, jumpUpRow % 4, (signed char) jumpUpRow);
                                SetCursorObjParked(&mRowObjs[(mScroll + i) % 4]->mCursorObj, jumpUpParked);
                                jumpUpStartX = GetObjX(&mRowObjs[0]->mCursorObj);
                                SetCursorObjPosition(&mRowObjs[(mScroll + i) % 4]->mCursorObj, jumpUpStartX,
                                                     (i - 1) * 48 + 64);
                                jumpUpTargetX = GetObjX(&mRowObjs[i]->mCursorObj);
                                StartCursorObjMove(&mRowObjs[(mScroll + i) % 4]->mCursorObj, jumpUpTargetX, i * 48 + 64,
                                                   jumpUpDelay, 16);
                            }
                        } else {
                            PrintClearCheckerValue(this, reusedIndex, (signed char) (oldScroll - 1));
                            stepUpX = GetObjX(&mRowObjs[0]->mCursorObj);
                            SetCursorObjPosition(&mRowObjs[reusedIndex]->mCursorObj, (s16) stepUpX, 16);
                            stepUpDelay = 0;
                            stepUpParked = 0;
                            for (i = 0; i < 4; i++) {
                                stepUpX = GetObjX(&mRowObjs[i]->mCursorObj);
                                StartCursorObjMove(&mRowObjs[(mScroll + i) % 4]->mCursorObj, stepUpX,
                                                   ((i + 1) % 4) * 48 + 64, stepUpDelay, 16);
                                SetCursorObjParked(&mRowObjs[(mScroll + i) % 4]->mCursorObj, stepUpParked);
                            }
                            mScroll = mScroll - 1;
                        }
                        StartClearCheckerScroll(this, 1);
                    }
                    mRowsMoving = 1;
                    if (mScrollBar.mKnobGrabbed != 0) {
                        mMenuFgm.Play(0x25);
                    }
                }
            }
            if (IsClearCheckerCloseChosen(touchX, touchY)) {
                mMenuFgm.Play(0x20);
                PressCursorObj(&mCloseButton->mCursorObj, 0, 1, 1, 0, 0);
                mTitleIcon.mState = 4;
                mTitleIcon.mMoveTimer = 8;
                mTitleIcon.mDelayTimer = 0;
                mState = 3;
            }
            break;
        case 3:
            if (mCloseButton->mCursorObj.mPressTimer == 0) {
                StartMenuClose();
            }
            break;
        case 4:
            if (IsMenuCloseDone()) {
                mParams.mTitleIconX = 24;
                mParams.mTitleIconY = -32;
                return 3;
            }
            break;
    }
    UpdateClearCheckerScroll(this);
    return 27;
}

void MenuClearChecker::StartMenuClose() {
    FadeOutMenuScreens(this, 1, 0, 10, 0);
    mState = 4;
}

s32 MenuClearChecker::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this)) {
        if (IsSubScreenFadeDone(this)) {
            return 1;
        }
    }
    return 0;
}

int MenuClearChecker::IsClearCheckerCloseChosen(int touchX, int touchY) {
    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
        if (IsPointInTouchArea(&mCloseButton->mCursorObj, touchX, touchY)) {
            return 1;
        }
    } else {
        if (GetPressedKeys(&gInputMgr->mInput) & 2) {
            return 1;
        }
        if (GetPressedKeys(&gInputMgr->mInput) & 8) {
            mParams.mCloseRequested = 1;
            return 1;
        }
    }
    return 0;
}

static inline BOOL IsClearCheckerFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadClearCheckerFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsClearCheckerFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

static inline u32 GetClearCheckerRowOffset(u32 row) {
    row = row * 0x980;
    return row;
}

static inline u32 GetClearCheckerLabelOffset(u32 rowOffset) {
    return (u32) rowOffset;
}

void MenuClearChecker::vfunc_2() {
    DataFile dataFile;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&dataFile);
    InitFile(&file);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    QueueCallThreeArgs(gCallQueue, 39, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 74, 1, 0, 1, 4);
    OpenCompressibleFile(&file, "menubg/menu_record2_R.dat");
    if (mRecord2BgFile == 0) {
        mRecord2BgFile = AllocBlock(GetClearCheckerBufferSize(&file, 1));
    }
    ReadFileData(&file, mRecord2BgFile, 0);
    DC_FlushRange(mRecord2BgFile, GetFileDataSize(&file));
    LoadDataFileData(&dataFile, mRecord2BgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) GetDataFileEntry(&dataFile, 0);
    SetBgScreenEntryCount(&mRecord2Bg, 0x800);
    SetBgScreenMap(&mRecord2Bg, &mScreenMaps[0x800]);
    InitBg(&mRecord2Bg, 2, 0x2c00, 0x20, 0x800);
    SetupBg(&mRecord2Bg, bgDesc, 2, 0, 0);
    QueueCallTwoArgs(gCallQueue, 97, 0, 0);
    if (IsClearCheckerFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuClearChecker::ReleaseBg() {
    QueueCallTwoArgs(gCallQueue, 97, 0, 0);
    QueueCallThreeArgs(gCallQueue, 39, 1, 5, 1);
    QueueCallFourArgs(gCallQueue, 76, 2, 0, 1, 4);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
}

void LoadClearCheckerIcons(MenuClearChecker *owner) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    WhitePaletteCursorObj *cursor;
    WhitePaletteCursorObj *cursorCopy;
    s32 i;
    ClearDataFile(&data);
    InitFile(&file);
    if (owner->mRecord2IconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_record2.dat");
        owner->mRecord2IconFile = AllocBlock(GetClearCheckerBufferSize(&file, 1));
        ReadFileData(&file, owner->mRecord2IconFile, 0);
        DC_FlushRange(owner->mRecord2IconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, owner->mRecord2IconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        cursor = new WhitePaletteCursorObj(0x800);
        owner->mCloseButton = cursor;
        InitCursorObjWithWhitePalette(&owner->mCloseButton->mCursorObj, desc, 0, 1, 2, 1, 1);
        SetCursorObjPosition(&owner->mCloseButton->mCursorObj, 204, 24);
        SetCursorObjAnim(&owner->mCloseButton->mCursorObj, 0);
        SetTouchObjArea(&owner->mCloseButton->mCursorObj, TOUCH_AREA_AT_OBJ, -32, -12, 32, 8);
        owner->mCloseButton->mCursorObj.mTouchEnabled = 1;
    }
    if (owner->mRecord1IconFile == 0) {
        OpenCompressibleFile(&file, "menu/icon_record1.dat");
        owner->mRecord1IconFile = AllocBlock(GetClearCheckerBufferSize(&file, 1));
        ReadFileData(&file, owner->mRecord1IconFile, 0);
        DC_FlushRange(owner->mRecord1IconFile, GetFileDataSize(&file));
        LoadDataFileData(&data, owner->mRecord1IconFile, GetFileDataSize(&file));
        desc = GetDataFileEntry(&data, 0);
        cursor = new WhitePaletteCursorObj(0x800);
        owner->mRowObjs[0] = cursor;
        InitCursorObjWithWhitePalette(&owner->mRowObjs[0]->mCursorObj, desc, 0, 0, 2, 1, 0);
        SetCursorObjPosition(&owner->mRowObjs[0]->mCursorObj, 112, 64);
        SetCursorObjAnim(&owner->mRowObjs[0]->mCursorObj, 0);
        SetCursorObjPriority(&owner->mRowObjs[0]->mCursorObj, 1, 1);
        PrintClearCheckerValue(owner, 0, 0);
        for (i = 1; i < 4; i++) {
            cursorCopy = new WhitePaletteCursorObj(owner->mRowObjs[0]->mCursorObj);
            owner->mRowObjs[i] = cursorCopy;
            SetCursorObjPosition(&owner->mRowObjs[i]->mCursorObj, 112, i * 48 + 64);
            SetCursorObjAnim(&owner->mRowObjs[i]->mCursorObj, i);
            PrintClearCheckerValue(owner, i, i);
        }
    }
    PrintClearCheckerButtonLabel(owner);
    owner->mScrollBar.InitArrows();
    SetupScrollBar(&owner->mScrollBar, 16, 0);
    if (IsClearCheckerFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

static inline u32 GetClearCheckerBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void LoadClearCheckerBg(MenuClearChecker *menu) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menubg/menu_record1_R.dat");
    if (menu->mRecord1BgFile == 0) {
        menu->mRecord1BgFile = AllocBlock(GetClearCheckerBufferSize(&file, 1));
    }
    ReadFileData(&file, menu->mRecord1BgFile, 0);
    DC_FlushRange(menu->mRecord1BgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, menu->mRecord1BgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) GetDataFileEntry(&data, 0);
    bgDesc->mChars->mSize = 0xb20;
    SetBgScreenEntryCount(&menu->mRecord1Bg, 0x400);
    SetBgScreenMap(&menu->mRecord1Bg, &menu->mScreenMaps);
    InitBg(&menu->mRecord1Bg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&menu->mRecord1Bg, bgDesc, 1, 0, 0);
    QueueCallOneArg(gCallQueue, 86, 0);
    PrintClearCheckerTitle(menu);
    ActivateBgHandle(*menu);
    if (IsClearCheckerFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void PrintClearCheckerTitle(MenuClearChecker *menu) {
    FontHolder *holder;
    u32 *pixels;
    SetTextBuffer(&menu->mTextPrinter, 12, 2, &menu->mTitleTextPixels);
    holder = LoadClearCheckerFont();
    SetTextFont(&menu->mTextPrinter, holder->mFont);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&menu->mTextPrinter, 1, 14, 13);
    SetTextStart(&menu->mTextPrinter, 0, 0);
    SetTextSpacing(&menu->mTextPrinter, 0, 2);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40012));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixels = menu->mTextPrinter.mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&menu->mRecord1Bg)) + 0xb20, menu->mTextPrinter.mPixelsSize);
}

void PrintClearCheckerButtonLabel(MenuClearChecker *menu) {
    FontHolder *holder;
    SetTextBuffer(&menu->mTextPrinter, 4, 2, &menu->mCloseTextPixels);
    holder = LoadClearCheckerFont();
    SetTextFont(&menu->mTextPrinter, holder->mFont);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&menu->mTextPrinter, 1, 2, 0);
    SetTextStart(&menu->mTextPrinter, 0, 0);
    SetTextSpacing(&menu->mTextPrinter, 0, 2);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40013));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) menu->mTextPrinter.mPixels,
                      menu->mCloseButton->mCursorObj.mCharsVram->mBlock->mStart + 0x480,
                      menu->mTextPrinter.mPixelsSize);
}

void PrintClearCheckerValue(MenuClearChecker *menu, int row, signed char lineIndex) {
    u32 value;
    u32 statId;
    u32 valueMax;
    u32 titleOffset;
    u32 valueOffset;
    if (lineIndex == 9) {
        if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
            gMessageTextMgr->mSpeciesNo1 = 180;
        } else {
            gMessageTextMgr->mSpeciesNo1 = 179;
        }
    }
    value = 0;
    statId = gClearCheckerRows[lineIndex].mStatId;
    if (statId != 0) {
        u32 statGroup = statId & 0x0f000000;
        switch (statGroup) {
            case 0x01000000:
                value = GetStat(gPlayStats, statId);
                break;

            case 0x02000000:
                value = NopGetStat(gPlayStats, statId);
                break;
        }

    } else {
        switch (lineIndex) {
            case 0:
                value = ConvertWalkedDistance(GetSignedStat64(gPlayStats, 0x14000000)) +
                        ConvertRiddenDistance(GetSignedStat64(gPlayStats, 0x14000002));
                break;

            case 6:
                value = ConvertLineLength(GetSignedStat64(gPlayStats, 0x14000003)) * 33 / 10 / 100;
                break;

            case 9:
                if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
                    value = GetStatEntry(gPlayStats, 0x21000000, 18);
                } else {
                    value = GetStatEntry(gPlayStats, 0x21000000, 17);
                }
                break;

            case 12:
                value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mExperience;
                break;
        }
    }
    valueMax = gClearCheckerRows[lineIndex].mValueMax;
    if (value > valueMax) {
        value = valueMax;
    }
    gMessageTextMgr->mNumber1 = value;
    titleOffset = GetClearCheckerRowOffset(row);
    titleOffset = GetClearCheckerLabelOffset(titleOffset);
    SetTextBuffer(&menu->mTextPrinter, 24, 2, &menu->mRowTextPixels + (titleOffset >> 2));
    SetTextFont(&menu->mTextPrinter, LoadClearCheckerFont()->mFont);
    SetTextColors(&menu->mTextPrinter, 1, 2, 0);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&menu->mTextPrinter, 0, 0);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, GetKindText(gMessageTextMgr, 19, gClearCheckerRows[lineIndex].mTitleTextId));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) menu->mTextPrinter.mPixels,
                      titleOffset + menu->mRowObjs[0]->mCursorObj.mCharsVram->mBlock->mStart,
                      menu->mTextPrinter.mPixelsSize);
    row = row * 0x4c + 0x30;
    valueOffset = row;
    valueOffset <<= 5;
    SetTextBuffer(&menu->mTextPrinter, 14, 2, &menu->mRowTextPixels + (valueOffset >> 2));
    SetTextFont(&menu->mTextPrinter, LoadClearCheckerFont()->mFont);
    SetTextColors(&menu->mTextPrinter, 1, 2, 0);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&menu->mTextPrinter, 0, 0);
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextRightAligned(&menu->mTextPrinter,
                          GetKindText(gMessageTextMgr, 19, gClearCheckerRows[lineIndex].mValueTextId));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) menu->mTextPrinter.mPixels,
                      valueOffset + menu->mRowObjs[0]->mCursorObj.mCharsVram->mBlock->mStart,
                      menu->mTextPrinter.mPixelsSize);
}

static inline BOOL IsDictionaryFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetDictionaryBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void UpdateClearCheckerScroll(MenuClearChecker *menu) {
    switch (menu->mScrollState) {
        case 1:
            menu->mScrollY = (menu->mScrollY - 16) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x61, 0, menu->mScrollY);
            if (menu->mScrollY == 0) {
                menu->mScrollState = 0;
            }
            break;
        case 2:
            menu->mScrollY = (menu->mScrollY + 16) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x61, 0, menu->mScrollY);
            if (menu->mScrollY == 0x30) {
                menu->mScrollState = 0;
            }
            break;
    }
}

void StartClearCheckerScroll(MenuClearChecker *menu, int scrollState) {
    menu->mScrollState = scrollState;
    if (scrollState == 1) {
        menu->mScrollY = 0x30;
    }
    if (scrollState == 2) {
        menu->mScrollY = 0;
    }
    QueueCallTwoArgs(gCallQueue, 0x61, 0, menu->mScrollY);
}

MenuDictionary::MenuDictionary(const MenuParams &params)
    : MenuBase(params), mTitleBgFile(0), mListBgFile(0), mEntryBgFile(0), mZitenBgFile(0), mPictureFile(0), mTitleBg(0),
      mViewBg(0), mZitenBg(0), mPictureBg(0), mRowButtonFile(0), mRowMarkFile(0), mCloseButtonFile(0),
      mArrowButtonFile(0), mUnk_7550(0), mUnk_7554(0), mRowButtonObjDesc(0), mRowMarkObjDesc(0), mCloseButtonObjDesc(0),
      mArrowButtonObjDesc(0), mUnk_7568(0), mUnk_756c(0), mCloseButton(0), mUnk_75ac(0), mUnk_75b0(0), mScrollBar(5) {
    s32 i;
    u8 *entryCount;
    mDictionaryCsvFile = 0;
    mEntries = 0;
    mEntryCount = 0;
    mPickedRow = -1;
    mView = 0;
    mState = 0;
    mEntryIndex = 0;
    mListIndex = 0;
    mScroll = 0;
    mRowsMoving = 0;
    SetBgHandleBg(*this, 2);
    for (i = 0; i < 6; i++) {
        mRowButtons[i] = 0;
        mRowMarkObjs[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        mArrowButtons[i] = 0;
    }
    MI_CpuFill8(mListEntries, 0, 0x50);
    i = 1;
    entryCount = &mEntryCount;
    for (; i < 0x50; i++) {
        if (IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != 0 ||
            IsDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != 0) {
            u8 listIndex = mEntryCount;
            *entryCount = *entryCount + 1;
            mListEntries[listIndex] = i;
        }
    }
    LoadDictionaryData(this);
    LoadDictionaryZitenBg(this);
    LoadDictionaryBgs(this);
    LoadDictionaryIcons(this);
    mScroll = gMenuMgr->mDictionaryScroll;
    SetDictionaryView(this, 0);
}

MenuDictionary::~MenuDictionary() {
    WhitePaletteCursorObj *closeButton;
    gMenuMgr->mDictionaryScroll = mScroll;
    DeleteDictionaryRowButtons(this);
    DeleteDictionaryArrows(this);
    closeButton = mCloseButton;
    if (closeButton != 0) {
        delete closeButton;
    }
    if (mUnk_75ac != 0) {
        delete mUnk_75ac;
    }
    if (mUnk_75b0 != 0) {
        delete mUnk_75b0;
    }
    if (mRowButtonFile != 0) {
        FreeBlock(mRowButtonFile);
    }
    if (mRowMarkFile != 0) {
        FreeBlock(mRowMarkFile);
    }
    if (mCloseButtonFile != 0) {
        FreeBlock(mCloseButtonFile);
    }
    if (mArrowButtonFile != 0) {
        FreeBlock(mArrowButtonFile);
    }
    if (mUnk_7550 != 0) {
        FreeBlock(mUnk_7550);
    }
    if (mUnk_7554 != 0) {
        FreeBlock(mUnk_7554);
    }
    if (mTitleBgFile != 0) {
        FreeBlock(mTitleBgFile);
    }
    if (mListBgFile != 0) {
        FreeBlock(mListBgFile);
    }
    if (mEntryBgFile != 0) {
        FreeBlock(mEntryBgFile);
    }
    if (mZitenBgFile != 0) {
        FreeBlock(mZitenBgFile);
    }
    if (mPictureFile != 0) {
        FreeBlock(mPictureFile);
    }
    if (mDictionaryCsvFile != 0) {
        FreeBlock(mDictionaryCsvFile);
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    DeactivateBgHandle(*this);
}

void MenuDictionary::vfunc_2() {
    DataFile dataFile;
    CompressibleFile file;
    ClearDataFile(&dataFile);
    InitFile(&file);
    QueueCallThreeArgs(gCallQueue, 0x27, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 0x4a, 1, 0, 1, 4);
    SetBgScreenEntryCount(&mViewBg, 0x800);
    SetBgScreenMap(&mViewBg, mViewScreenMap);
    InitBg(&mViewBg, 2, 0x4000, 0x20, 0x800);
    if (IsDictionaryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void MenuDictionary::ReleaseBg() {
    QueueCallThreeArgs(gCallQueue, 0x27, 1, 5, 1);
    QueueCallFourArgs(gCallQueue, 0x4c, 2, 0, 1, 4);
}

s32 MenuDictionary::UpdateMenu() {
    u16 touchX = gInputMgr->mInput.mTouchX;
    u16 touchY = gInputMgr->mInput.mTouchY;
    if (mView == 0) {
        return UpdateDictionaryList(touchX, touchY);
    } else {
        return UpdateDictionaryEntry(this, touchX, touchY);
    }
}

void MenuDictionary::StartMenuClose() {
    FadeOutMenuScreens(this, 1, 1, 10, 0);
    mParams.mTitleIconX = 24;
    mParams.mTitleIconY = -32;
}

s32 MenuDictionary::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this)) {
        if (IsSubScreenFadeDone(this)) {
            return 1;
        }
    }
    return 0;
}

void LoadDictionaryData(MenuDictionary *menu) {
    DataFile data;
    CompressibleFile file;
    if (menu->mEntries == 0) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "mainmenu/dictionary_csv.dat");
        if (menu->mDictionaryCsvFile == 0) {
            menu->mDictionaryCsvFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        }
        ReadFileData(&file, menu->mDictionaryCsvFile, 0);
        DC_FlushRange(menu->mDictionaryCsvFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mDictionaryCsvFile, GetFileDataSize(&file));
        menu->mEntries = (DictionaryEntry *) FindDataFileEntry(&data, "dictionary_param");
        if (IsDictionaryFileOpen(&file) != 0) {
            FS_CloseFile(&file);
        }
    }
}

void LoadDictionaryZitenBg(MenuDictionary *menu) {
    vu16 zero;
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    zero = 0;
    MIi_CpuClear16(zero, menu->mZitenScreenMap, 0x1000);
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/ziten_TX.dat");
    menu->mZitenBgFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
    ReadFileData(&file, menu->mZitenBgFile, 0);
    DC_FlushRange(menu->mZitenBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, menu->mZitenBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "ziten_TXDesc");
    SetBgScreenEntryCount(&menu->mZitenBg, 0x800);
    SetBgScreenMap(&menu->mZitenBg, menu->mZitenScreenMap);
    InitBg(&menu->mZitenBg, 5, 0xe00, 0x20, 0x800);
    SetupBg(&menu->mZitenBg, bgDesc, 5, 0, 0);
    if (IsDictionaryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void LoadDictionaryBgs(MenuDictionary *menu) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&data);
    InitFile(&file);
    if (menu->mTitleBgFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict1.dat");
        menu->mTitleBgFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        ReadFileData(&file, menu->mTitleBgFile, 0);
        DC_FlushRange(menu->mTitleBgFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mTitleBgFile, GetFileDataSize(&file));
        bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_rangerdict1Desc");
        bgDesc->mChars->mSize = 0x400;
        SetBgScreenEntryCount(&menu->mTitleBg, 0x400);
        SetBgScreenMap(&menu->mTitleBg, menu->mTitleScreenMap);
        InitBg(&menu->mTitleBg, 1, 0x4000, 0x40, 0x400);
        SetupBg(&menu->mTitleBg, bgDesc, 1, 0, 0);
    }
    if (menu->mListBgFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict2.dat");
        menu->mListBgFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        ReadFileData(&file, menu->mListBgFile, 0);
        DC_FlushRange(menu->mListBgFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mListBgFile, GetFileDataSize(&file));
        menu->mListBgDesc = FindDataFileEntry(&data, "menu_rangerdict2Desc");
    }
    if (menu->mEntryBgFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict3.dat");
        menu->mEntryBgFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        ReadFileData(&file, menu->mEntryBgFile, 0);
        DC_FlushRange(menu->mEntryBgFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mEntryBgFile, GetFileDataSize(&file));
        menu->mEntryBgDesc = FindDataFileEntry(&data, "menu_rangerdict3Desc");
    }
    ActivateBgHandle(*OFFSET_PTR(BgHandle, menu, 0x44));
    if (IsDictionaryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void SetupDictionaryListBg(MenuDictionary *menu) {
    SetupBg(&menu->mViewBg, (BgDesc *) menu->mListBgDesc, 2, 0, 0);
}

void SetupDictionaryEntryBg(MenuDictionary *menu) {
    SetupBg(&menu->mViewBg, (BgDesc *) menu->mEntryBgDesc, 2, 0, 0);
}

void LoadDictionaryPicture(MenuDictionary *menu, s32 pictureIndex) {
    DataFile data;
    CompressibleFile file;
    void *nameData;
    ClearDataFile(&data);
    InitFile(&file);
    if (menu->mPictureFile == 0) {
        menu->mPictureFile = AllocBlock(0x6400);
        SetBgScreenEntryCount(&menu->mPictureBg, 0x400);
        SetBgScreenMap(&menu->mPictureBg, menu->mPictureScreenMap);
        InitBg(&menu->mPictureBg, 6, 0x5000, 0x1e0, 0x400);
    }
    OpenCompressibleFile(&file, "mainmenu/dictionary_filename_csv.dat");
    nameData = AllocBlock(GetDictionaryBufferSize(&file, 1));
    ReadFileData(&file, nameData, 0);
    DC_FlushRange(nameData, GetFileDataSize(&file));
    LoadDataFileData(&data, nameData, GetFileDataSize(&file));
    OpenCompressibleFile(&file, ((const char **) FindDataFileEntry(&data, "dictionary_filename"))[pictureIndex]);
    ReadFileData(&file, menu->mPictureFile, 0);
    DC_FlushRange(menu->mPictureFile, GetFileDataSize(&file));
    LoadDataFileData(&data, menu->mPictureFile, GetFileDataSize(&file));
    SetupBg(&menu->mPictureBg, (BgDesc *) GetDataFileEntry(&data, 0), 6, 0, 0);
    FreeBlock(nameData);
    if (IsDictionaryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void LoadDictionaryIcons(MenuDictionary *menu) {
    DataFile data;
    CompressibleFile file;
    WhitePaletteCursorObj *cursor;
    ClearDataFile(&data);
    InitFile(&file);
    if (menu->mRowButtonFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict1.dat");
        menu->mRowButtonFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        ReadFileData(&file, menu->mRowButtonFile, 0);
        DC_FlushRange(menu->mRowButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mRowButtonFile, GetFileDataSize(&file));
        menu->mRowButtonObjDesc = FindDataFileEntry(&data, "standObjDesc");
    }
    if (menu->mRowMarkFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict4.dat");
        menu->mRowMarkFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        ReadFileData(&file, menu->mRowMarkFile, 0);
        DC_FlushRange(menu->mRowMarkFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mRowMarkFile, GetFileDataSize(&file));
        menu->mRowMarkObjDesc = FindDataFileEntry(&data, "standObjDesc");
    }
    if (menu->mCloseButtonFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict2.dat");
        menu->mCloseButtonFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        ReadFileData(&file, menu->mCloseButtonFile, 0);
        DC_FlushRange(menu->mCloseButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mCloseButtonFile, GetFileDataSize(&file));
        menu->mCloseButtonObjDesc = FindDataFileEntry(&data, "standObjDesc");
    }
    if (menu->mCloseButton == 0) {
        cursor = new WhitePaletteCursorObj(0x800);
        menu->mCloseButton = cursor;
        InitCursorObjWithWhitePalette(&menu->mCloseButton->mCursorObj, menu->mCloseButtonObjDesc, 0, 2, 2, 1, 1);
        SetCursorObjPosition(&menu->mCloseButton->mCursorObj, 0xd7, 0x14);
        SetCursorObjAnim(&menu->mCloseButton->mCursorObj, 0);
        SetCursorObjPriority(&menu->mCloseButton->mCursorObj, 0, 1);
        SetTouchObjArea(&menu->mCloseButton->mCursorObj, TOUCH_AREA_AT_OBJ, -40, -10, 40, 10);
        menu->mCloseButton->mCursorObj.mTouchEnabled = 1;
    }
    PrintDictionaryButtonLabel(menu);
    if (menu->mArrowButtonFile == 0) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict5.dat");
        menu->mArrowButtonFile = AllocBlock(GetDictionaryBufferSize(&file, 1));
        ReadFileData(&file, menu->mArrowButtonFile, 0);
        DC_FlushRange(menu->mArrowButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&data, menu->mArrowButtonFile, GetFileDataSize(&file));
        menu->mArrowButtonObjDesc = FindDataFileEntry(&data, "standObjDesc");
    }
    menu->mScrollBar.InitArrows();
    if (IsDictionaryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void CreateDictionaryRowButtons(MenuDictionary *menu) {
    DataFile data;
    CompressibleFile file;
    WhitePaletteCursorObj *cursor;
    Obj *obj;
    s32 i;
    ClearDataFile(&data);
    InitFile(&file);
    if (menu->mRowButtons[0] == 0) {
        cursor = new WhitePaletteCursorObj(0x800);
        menu->mRowButtons[0] = cursor;
        InitCursorObjWithWhitePalette(&menu->mRowButtons[0]->mCursorObj, menu->mRowButtonObjDesc, 0, 0, 2, 1, 0);
        SetCursorObjPosition(&menu->mRowButtons[0]->mCursorObj, 0x73, 0x31);
        SetCursorObjAnim(&menu->mRowButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&menu->mRowButtons[0]->mCursorObj, 3, 1);
        SetTouchObjArea(&menu->mRowButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -100, -16, 100, 16);
        menu->mRowButtons[0]->mCursorObj.mTouchEnabled = 1;
    }
    for (i = 1; i < 6; i++) {
        if (menu->mRowButtons[i] == 0) {
            cursor = new WhitePaletteCursorObj(menu->mRowButtons[0]->mCursorObj);
            menu->mRowButtons[i] = cursor;
            SetCursorObjPosition(&menu->mRowButtons[i]->mCursorObj, 0x73, i * 30 + 0x31);
            SetCursorObjAnim(&menu->mRowButtons[i]->mCursorObj, i);
            SetCursorObjPriority(&menu->mRowButtons[i]->mCursorObj, 3, 1);
            SetTouchObjArea(&menu->mRowButtons[i]->mCursorObj, TOUCH_AREA_AT_OBJ, -100, -16, 100, 16);
            menu->mRowButtons[i]->mCursorObj.mTouchEnabled = 1;
        }
    }
    if (menu->mRowMarkObjs[0] == 0) {
        menu->mRowMarkObjs[0] = new Obj(0);
        SetObjDesc(menu->mRowMarkObjs[0], menu->mRowMarkObjDesc, 1, 1);
        SetObjAnim(menu->mRowMarkObjs[0], 0);
        SetObjPriority(menu->mRowMarkObjs[0], 2);
        SetObjParked(menu->mRowMarkObjs[0], 1);
    }
    for (i = 1; i < 6; i++) {
        if (menu->mRowMarkObjs[i] == 0) {
            menu->mRowMarkObjs[i] = new Obj(*menu->mRowMarkObjs[0]);
        }
    }
    if (IsDictionaryFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void CreateDictionaryArrows(MenuDictionary *menu) {
    DataFile data;
    CompressibleFile file;
    WhitePaletteCursorObj *cursor;
    ClearDataFile(&data);
    InitFile(&file);
    if (menu->mArrowButtons[0] == 0) {
        cursor = new WhitePaletteCursorObj(0x800);
        menu->mArrowButtons[0] = cursor;
        InitCursorObjWithWhitePalette(&menu->mArrowButtons[0]->mCursorObj, menu->mArrowButtonObjDesc, 0, 2, 2, 1, 0);
        CreateCursorObjShadow(&menu->mArrowButtons[0]->mCursorObj, 0, 2, 1);
        SetCursorObjPosition(&menu->mArrowButtons[0]->mCursorObj, 234, 176);
        SetCursorObjAnim(&menu->mArrowButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&menu->mArrowButtons[0]->mCursorObj, 0, 1);
        SetTouchObjArea(&menu->mArrowButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -12, -8, 16, 8);
        menu->mArrowButtons[0]->mCursorObj.mTouchEnabled = 1;
    }
    if (menu->mArrowButtons[1] == 0) {
        cursor = new WhitePaletteCursorObj(menu->mArrowButtons[0]->mCursorObj);
        menu->mArrowButtons[1] = cursor;
        CreateCursorObjShadow(&menu->mArrowButtons[1]->mCursorObj, 0, 2, 3);
        SetCursorObjPosition(&menu->mArrowButtons[1]->mCursorObj, 22, 176);
        SetCursorObjAnim(&menu->mArrowButtons[1]->mCursorObj, 2);
        SetCursorObjPriority(&menu->mArrowButtons[1]->mCursorObj, 0, 1);
        SetTouchObjArea(&menu->mArrowButtons[1]->mCursorObj, TOUCH_AREA_AT_OBJ, -12, -8, 16, 8);
        menu->mArrowButtons[1]->mCursorObj.mTouchEnabled = 1;
    }
    if (menu->mListIndex == 0) {
        SetCursorObjPosition(&menu->mArrowButtons[0]->mCursorObj, 234, 176);
        SetCursorObjPosition(&menu->mArrowButtons[1]->mCursorObj, 22, 200);
    } else if (menu->mListIndex >= menu->mEntryCount - 1) {
        SetCursorObjPosition(&menu->mArrowButtons[0]->mCursorObj, 234, 200);
        SetCursorObjPosition(&menu->mArrowButtons[1]->mCursorObj, 22, 176);
    }
    if (IsDictionaryPrintFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void DeleteDictionaryRowButtons(MenuDictionary *menu) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (menu->mRowButtons[i] != 0) {
            SetCursorObjFollowObj(&menu->mRowButtons[i]->mCursorObj, 0, 0, 0);
            WhitePaletteCursorObj *cursor = menu->mRowButtons[i];
            delete cursor;
            menu->mRowButtons[i] = 0;
        }
        if (menu->mRowMarkObjs[i] != 0) {
            delete menu->mRowMarkObjs[i];
            menu->mRowMarkObjs[i] = 0;
        }
    }
}

void DeleteDictionaryArrows(MenuDictionary *menu) {
    s32 i;
    for (i = 0; i < 2; i++) {
        WhitePaletteCursorObj *cursor = menu->mArrowButtons[i];
        if (cursor != 0) {
            delete cursor;
            menu->mArrowButtons[i] = 0;
        }
    }
}

static inline BOOL IsDictionaryPrintFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void PrintDictionaryTitle(MenuDictionary *menu, u16 *text) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    const char *widthFileName;
    FontData *font;
    void *pixels;
    SetTextBuffer((&menu->mTextPrinter), 20, 3, menu->mTextPixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsDictionaryPrintFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont((&menu->mTextPrinter), holder->mFont);
    SetTextColors((&menu->mTextPrinter), 1, 3, 2);
    menu->mTextPrinter.mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 0, 3);
    SetTextSpacing((&menu->mTextPrinter), 0, 3);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintTextCentered((&menu->mTextPrinter), text);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixels = menu->mTextPrinter.mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&menu->mTitleBg)) + 0x400, menu->mTextPrinter.mPixelsSize);
}

void PrintDictionaryBody(MenuDictionary *menu, u16 *text) {
    u16 *line;
    s32 i;
    s32 j;
    s32 k;
    void *pixels;
    CompressibleFile file;
    CompressibleFile blankFile;
    FontTableRow *fontRow;
    FontTableRow *blankFontRow;
    FontTableRow *candidate;
    FontTableRow *blankCandidate;
    s32 fontRowIndex;
    s32 blankFontRowIndex;
    const char *widthFileName;
    const char *blankWidthFileName;
    FontHolder *holder;
    FontHolder *blankHolder;
    u32 size;
    u32 blankSize;
    const char *glyphFileName;
    const char *blankGlyphFileName;
    FontData *font;
    FontData *blankFont;
    line = (u16 *) AllocBlock(0x5c);
    i = 0;
    j = 0;
    k = 0;
    while (text[i] != 0 && k < 8) {
        line[j++] = text[i++];
        if (j == 45 || text[i] == 10 || text[i] == 0) {
            line[j] = 0;
            SetTextBuffer((&menu->mTextPrinter), 30, 2, menu->mTextPixels);
            holder = gFontHolder;
            if (holder->mFont == 0) {
                fontRow = gMenuFontTable;
                for (fontRowIndex = 0; fontRowIndex < 1; fontRowIndex++) {
                    candidate = &gMenuFontTable[fontRowIndex];
                    if (candidate->mId == 0) {
                        fontRow = candidate;
                        break;
                    }
                }
                font = new FontData;
                if (font != 0) {
                    u8 glyphHeight = fontRow->mGlyphHeight;
                    widthFileName = fontRow->mWidthFileName;
                    glyphFileName = fontRow->mGlyphFileName;
                    font->mCellWidth = fontRow->mCellWidth;
                    font->mGlyphHeight = glyphHeight;
                    InitAndOpenFile(&file, glyphFileName);
                    size = GetFileDataSize(&file);
                    font->mGlyphs = (u8 *) AllocBlock(size);
                    ReadFileData(&file, font->mGlyphs, 0);
                    DC_FlushRange(font->mGlyphs, size);
                    OpenCompressibleFile(&file, widthFileName);
                    size = GetFileDataSize(&file);
                    font->mWidths = (u8 *) AllocBlock(size);
                    ReadFileData(&file, font->mWidths, 0);
                    DC_FlushRange(font->mWidths, size);
                    if (IsDictionaryPrintFileOpen(&file) != 0) {
                        FS_CloseFile(&file);
                    }
                }
                holder->mFont = font;
            }
            SetTextFont((&menu->mTextPrinter), holder->mFont);
            if ((k & 1) != 0) {
                SetTextColors((&menu->mTextPrinter), 1, 4, 3);
            } else {
                SetTextColors((&menu->mTextPrinter), 1, 4, 2);
            }
            menu->mTextPrinter.mFlags &= ~2;
            SetTextStart((&menu->mTextPrinter), 14, 0);
            SetTextSpacing((&menu->mTextPrinter), 0, 3);
            ClearTextBuffer((&menu->mTextPrinter));
            PrintText((&menu->mTextPrinter), line);
            DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
            pixels = menu->mTextPrinter.mPixels;
            LoadBG2Char(pixels, k * 0x780 + GetBlockOffset(GetBgCharsBlock(&menu->mViewBg)),
                        menu->mTextPrinter.mPixelsSize);
            j = 0;
            k++;
            if (text[i] == 10) {
                i++;
            }
        }
    }
    line[0] = 0;
    for (; k < 8; k++) {
        SetTextBuffer((&menu->mTextPrinter), 30, 2, menu->mTextPixels);
        blankHolder = gFontHolder;
        if (blankHolder->mFont == 0) {
            blankFontRow = gMenuFontTable;
            for (blankFontRowIndex = 0; blankFontRowIndex < 1; blankFontRowIndex++) {
                blankCandidate = &gMenuFontTable[blankFontRowIndex];
                if (blankCandidate->mId == 0) {
                    blankFontRow = blankCandidate;
                    break;
                }
            }
            blankFont = new FontData;
            if (blankFont != 0) {
                u8 blankGlyphHeight = blankFontRow->mGlyphHeight;
                blankWidthFileName = blankFontRow->mWidthFileName;
                blankGlyphFileName = blankFontRow->mGlyphFileName;
                blankFont->mCellWidth = blankFontRow->mCellWidth;
                blankFont->mGlyphHeight = blankGlyphHeight;
                InitAndOpenFile(&blankFile, blankGlyphFileName);
                blankSize = GetFileDataSize(&blankFile);
                blankFont->mGlyphs = (u8 *) AllocBlock(blankSize);
                ReadFileData(&blankFile, blankFont->mGlyphs, 0);
                DC_FlushRange(blankFont->mGlyphs, blankSize);
                OpenCompressibleFile(&blankFile, blankWidthFileName);
                blankSize = GetFileDataSize(&blankFile);
                blankFont->mWidths = (u8 *) AllocBlock(blankSize);
                ReadFileData(&blankFile, blankFont->mWidths, 0);
                DC_FlushRange(blankFont->mWidths, blankSize);
                if (IsDictionaryPrintFileOpen(&blankFile) != 0) {
                    FS_CloseFile(&blankFile);
                }
            }
            blankHolder->mFont = blankFont;
        }
        SetTextFont((&menu->mTextPrinter), blankHolder->mFont);
        if ((k & 1) != 0) {
            SetTextColors((&menu->mTextPrinter), 1, 4, 3);
        } else {
            SetTextColors((&menu->mTextPrinter), 1, 4, 2);
        }
        menu->mTextPrinter.mFlags &= ~2;
        SetTextStart((&menu->mTextPrinter), 0, 0);
        SetTextSpacing((&menu->mTextPrinter), 0, 3);
        ClearTextBuffer((&menu->mTextPrinter));
        PrintText((&menu->mTextPrinter), line);
        DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
        pixels = menu->mTextPrinter.mPixels;
        LoadBG2Char(pixels, k * 0x780 + GetBlockOffset(GetBgCharsBlock(&menu->mViewBg)),
                    menu->mTextPrinter.mPixelsSize);
    }
    FreeBlock(line);
}

void PrintDictionaryListText(MenuDictionary *menu, u16 *text) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    const char *widthFileName;
    FontData *font;
    void *pixels;
    SetTextBuffer((&menu->mTextPrinter), 26, 4, menu->mTextPixels);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsDictionaryPrintFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont((&menu->mTextPrinter), holder->mFont);
    SetTextColors((&menu->mTextPrinter), 1, 2, 0);
    menu->mTextPrinter.mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 2, 0);
    SetTextSpacing((&menu->mTextPrinter), 0, 3);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintText((&menu->mTextPrinter), text);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    pixels = menu->mTextPrinter.mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&menu->mZitenBg)) + 32, menu->mTextPrinter.mPixelsSize);
}

void PrintDictionaryButtonLabel(MenuDictionary *menu) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    const char *widthFileName;
    FontData *font;
    SetTextBuffer((&menu->mTextPrinter), 4, 2, menu->mTextPixels + 0x820);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsDictionaryPrintFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont((&menu->mTextPrinter), holder->mFont);
    SetTextColors((&menu->mTextPrinter), 2, 3, 0);
    menu->mTextPrinter.mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 0, 0);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintText((&menu->mTextPrinter), GetKindText(gMessageTextMgr, 18, 0x00d80002));
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 0x96, (s32) GX_LoadOBJ, (s32) menu->mTextPrinter.mPixels,
                      menu->mCloseButton->mCursorObj.mCharsVram->mBlock->mStart + 0x400,
                      menu->mTextPrinter.mPixelsSize);
}

void PrintDictionaryRow(MenuDictionary *menu, s32 row, u16 *text) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    FontHolder *holder;
    FontTableRow *fontRow;
    FontTableRow *candidate;
    s32 i;
    const char *widthFileName;
    s32 dest;
    FontData *font;
    SetTextBuffer((&menu->mTextPrinter), 23, 2, menu->mTextPixels + 0x860 + row * 0x170);
    holder = gFontHolder;
    if (holder->mFont == 0) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontRow = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != 0) {
            u8 glyphHeight = fontRow->mGlyphHeight;
            widthFileName = fontRow->mWidthFileName;
            glyphFileName = fontRow->mGlyphFileName;
            font->mCellWidth = fontRow->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsDictionaryPrintFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    SetTextFont((&menu->mTextPrinter), holder->mFont);
    if ((row & 1) != 0) {
        SetTextColors((&menu->mTextPrinter), 1, 4, 3);
    } else {
        SetTextColors((&menu->mTextPrinter), 1, 4, 2);
    }
    menu->mTextPrinter.mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 0, 0);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintText((&menu->mTextPrinter), text);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    if (row != 0) {
        row = row * 46 + 88;
        s32 rowOffset = row * 32;
        dest = rowOffset + menu->mRowButtons[0]->mCursorObj.mCharsVram->mBlock->mStart;
    } else {
        dest = menu->mRowButtons[0]->mCursorObj.mCharsVram->mBlock->mStart + 0x580;
    }
    QueueCallFourArgs(gCallQueue, 0x96, (s32) GX_LoadOBJ, (s32) menu->mTextPrinter.mPixels, dest,
                      menu->mTextPrinter.mPixelsSize);
}

s32 GetTouchedDictionaryRow(MenuDictionary *menu, u16 x, u16 y) {
    s32 touchedRow = -1;
    s32 i;
    for (i = 0; i < 5; i++) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            if (IsPointInTouchArea(&menu->mRowButtons[(menu->mScroll + i) % 6]->mCursorObj, x, y)) {
                touchedRow = i;
            }
        }
    }
    return touchedRow;
}

s32 IsDictionaryCloseChosen(MenuDictionary *menu, u16 x, u16 y) {
    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
        if (IsPointInTouchArea(&menu->mCloseButton->mCursorObj, x, y)) {
            return 1;
        }
    } else {
        if (GetPressedKeys(&gInputMgr->mInput) & 2) {
            return 1;
        }
        if (GetPressedKeys(&gInputMgr->mInput) & 8) {
            menu->mParams.mCloseRequested = 1;
            return 1;
        }
    }
    return 0;
}

s32 GetDictionaryArrowInput(MenuDictionary *menu, u16 x, u16 y) {
    s32 arrow = -1;
    s32 i;
    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
        for (i = 0; i < 2; i++) {
            if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                if (IsPointInTouchArea(&menu->mArrowButtons[i]->mCursorObj, x, y)) {
                    arrow = i;
                }
            }
        }
    } else if (GetPressedKeys(&gInputMgr->mInput) & 0x10) {
        arrow = 0;
    } else if (GetPressedKeys(&gInputMgr->mInput) & 0x20) {
        arrow = 1;
    }
    return arrow;
}

static inline s32 GetDictionaryRowButtonX(Obj *rowButton) {
    return GetObjX(rowButton);
}

s32 MenuDictionary::UpdateDictionaryList(u16 touchX, u16 touchY) {
    s32 i;
    s32 firstButtonIndex;
    s32 buttonIndex;
    s32 reusedIndex;
    u8 barScroll;
    u8 oldScroll;
    switch (mState) {
        case 0:
            CreateDictionaryRowButtons(this);
            PrintDictionaryTitle(this, GetKindText(gMessageTextMgr, 18, 0xd80001));
            firstButtonIndex = mScroll % 6;
            for (i = 0; i < 6; i++) {
                buttonIndex = (firstButtonIndex + i) % 6;
                PrintDictionaryRow(this, buttonIndex,
                                   GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[mScroll + i]].mTitleTextId));
                SetCursorObjParked(&mRowButtons[buttonIndex]->mCursorObj, 0);
                SetCursorObjPosition(&mRowButtons[buttonIndex]->mCursorObj, GetObjX(&mRowButtons[0]->mCursorObj),
                                     i * 30 + 49);
                SetObjParked(mRowMarkObjs[buttonIndex],
                             IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                     mListEntries[mScroll + i]) == 0);
                SetCursorObjFollowObj(&mRowButtons[buttonIndex]->mCursorObj, mRowMarkObjs[buttonIndex], -93, 0);
            }
            if (mEntryCount > 5) {
                SetupScrollBar(&mScrollBar, mEntryCount - 5, mScroll);
            } else {
                SetupScrollBar(&mScrollBar, 0, 0);
            }
            PrintDictionaryListText(this, GetKindText(gMessageTextMgr, 18, mEntries->mListTextId));
            LoadDictionaryPicture(this, mEntries->mPictureIndex);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x600;
            FadeInMainScreen(this, 10);
            FadeInSubScreen(this, 10);
            mState = 1;
            break;
        case 1:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    mState = 2;
                }
            }
            break;
        case 2:
            UpdateScrollBar(&mScrollBar, touchX, touchY);
            if (mRowsMoving == 1) {
                for (i = 0; i < 6; i++) {
                    if (mRowButtons[i]->mCursorObj.mDelayed != 0) {
                        break;
                    }
                    if (mRowButtons[i]->mCursorObj.mMoving != 0) {
                        break;
                    }
                }
                if (i == 6) {
                    mRowsMoving = 0;
                }
            }
            if (mRowsMoving == 0) {
                barScroll = mScrollBar.mScroll;
                oldScroll = mScroll;
                if (barScroll != oldScroll) {
                    reusedIndex = (oldScroll + 5) % 6;
                    if (oldScroll < barScroll) {
                        if (barScroll - oldScroll > 1) {
                            mScroll = barScroll - 1;
                            for (i = 0; i < 6; i++) {
                                buttonIndex = (mScroll + i) % 6;
                                PrintDictionaryRow(
                                    this, buttonIndex,
                                    GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[mScroll + i]].mTitleTextId));
                                SetCursorObjParked(&mRowButtons[buttonIndex]->mCursorObj, 0);
                                SetCursorObjPosition(&mRowButtons[buttonIndex]->mCursorObj,
                                                     GetObjX(&mRowButtons[0]->mCursorObj), i * 30 + 49);
                                StartCursorObjMove(&mRowButtons[buttonIndex]->mCursorObj,
                                                   GetObjX(&mRowButtons[i]->mCursorObj), (i - 1) * 30 + 49, 0, 10);
                                SetObjParked(mRowMarkObjs[buttonIndex],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mListEntries[mScroll + i]) == 0);
                                SetCursorObjFollowObj(&mRowButtons[buttonIndex]->mCursorObj, mRowMarkObjs[buttonIndex],
                                                      -93, 0);
                            }
                        } else {
                            PrintDictionaryRow(
                                this, reusedIndex,
                                GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[oldScroll + 5]].mTitleTextId));
                            SetObjParked(
                                mRowMarkObjs[reusedIndex],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mListEntries[mScroll + 5]) == 0);
                            SetCursorObjPosition(&mRowButtons[reusedIndex]->mCursorObj,
                                                 (s16) GetObjX(&mRowButtons[0]->mCursorObj), 199);
                            for (i = 0; i < 6; i++) {
                                buttonIndex = (mScroll + i) % 6;
                                StartCursorObjMove(&mRowButtons[buttonIndex]->mCursorObj,
                                                   GetDictionaryRowButtonX(&mRowButtons[i]->mCursorObj),
                                                   (i - 1) * 30 + 49, 0, 10);
                                SetCursorObjParked(&mRowButtons[buttonIndex]->mCursorObj, 0);
                                if (reusedIndex != buttonIndex) {
                                    SetObjParked(mRowMarkObjs[buttonIndex],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mListEntries[mScroll + i]) == 0);
                                    SetCursorObjFollowObj(&mRowButtons[buttonIndex]->mCursorObj,
                                                          mRowMarkObjs[buttonIndex], -93, 0);
                                }
                            }
                        }
                        mScroll++;
                    } else {
                        if (oldScroll - barScroll > 1) {
                            mScroll = barScroll;
                            for (i = 0; i < 6; i++) {
                                buttonIndex = (mScroll + i) % 6;
                                PrintDictionaryRow(
                                    this, buttonIndex,
                                    GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[mScroll + i]].mTitleTextId));
                                SetCursorObjParked(&mRowButtons[buttonIndex]->mCursorObj, 0);
                                SetCursorObjPosition(&mRowButtons[buttonIndex]->mCursorObj,
                                                     GetObjX(&mRowButtons[0]->mCursorObj), (i - 1) * 30 + 49);
                                StartCursorObjMove(&mRowButtons[buttonIndex]->mCursorObj,
                                                   GetObjX(&mRowButtons[i]->mCursorObj), i * 30 + 49, 0, 10);
                                SetObjParked(mRowMarkObjs[buttonIndex],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mListEntries[mScroll + i]) == 0);
                                SetCursorObjFollowObj(&mRowButtons[buttonIndex]->mCursorObj, mRowMarkObjs[buttonIndex],
                                                      -93, 0);
                            }
                        } else {
                            PrintDictionaryRow(
                                this, reusedIndex,
                                GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[oldScroll - 1]].mTitleTextId));
                            SetCursorObjPosition(&mRowButtons[reusedIndex]->mCursorObj,
                                                 (s16) GetDictionaryRowButtonX(&mRowButtons[0]->mCursorObj), 19);
                            SetObjParked(
                                mRowMarkObjs[reusedIndex],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mListEntries[mScroll - 1]) == 0
                                    ? 1
                                    : 0);
                            for (i = 0; i < 6; i++) {
                                buttonIndex = (mScroll + i) % 6;
                                StartCursorObjMove(&mRowButtons[buttonIndex]->mCursorObj,
                                                   GetDictionaryRowButtonX(&mRowButtons[i]->mCursorObj),
                                                   ((i + 1) % 6) * 30 + 49, 0, 10);
                                SetCursorObjParked(&mRowButtons[buttonIndex]->mCursorObj, 0);
                                if (reusedIndex != buttonIndex) {
                                    SetObjParked(mRowMarkObjs[buttonIndex],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mListEntries[mScroll + i]) == 0);
                                    SetCursorObjFollowObj(&mRowButtons[buttonIndex]->mCursorObj,
                                                          mRowMarkObjs[buttonIndex], -93, 0);
                                }
                            }
                            mScroll--;
                        }
                    }
                    mRowsMoving = 1;
                    if (mScrollBar.mKnobGrabbed != 0) {
                        mDictionaryFgm.Play(37);
                    }
                } else {
                    mPickedRow = GetTouchedDictionaryRow(this, touchX, touchY);
                }
            }
            if (mPickedRow != -1) {
                mListIndex = mScroll + mPickedRow;
                mEntryIndex = mListEntries[mListIndex];
                SetDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                       mListEntries[mListIndex]);
                PressCursorObj(&mRowButtons[mListIndex % 6]->mCursorObj, 0, 0, 1, 0, 0);
                mDictionaryFgm.Play(29);
                mState = 3;
            } else {
                if (IsDictionaryCloseChosen(this, touchX, touchY) != 0 || mParams.mCloseRequested == 1) {
                    PressCursorObj(&mCloseButton->mCursorObj, 0, 2, 1, 0, 0);
                    mDictionaryFgm.Play(32);
                    mState = 5;
                }
            }
            break;
        case 3:
            if (mRowButtons[(mScroll + mPickedRow) % 6]->mCursorObj.mPressTimer == 0) {
                StartMainFadeToBlack(this, 10);
                StartSubFadeToBlack(this, 10);
                mState = 4;
            }
            break;
        case 4:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    DeleteDictionaryRowButtons(this);
                    mScrollBar.SetParked(1);
                    SetDictionaryView(this, mEntries[mEntryIndex].mView);
                }
            }
            break;
        case 5:
            if (mCloseButton->mCursorObj.mPressTimer == 0) {
                StartMenuClose();
                mState = 6;
            }
            break;
        case 6:
            if (IsMenuCloseDone() != 0) {
                return 3;
            }
            break;
    }
    return 29;
}

inline HSN::HeapExpBuf::HeapExpBuf(u32 a)
    : std::auto_ptr<u8>(static_cast<u8 *>(AllocBlock(a))), HeapExp((u32 *) get(), a) {}

inline HSN::HeapExpBuf::~HeapExpBuf() {}

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = 0;
}

s32 UpdateDictionaryEntry(MenuDictionary *menu, u16 x, u16 y) {
    switch (menu->mState) {
        case 0:
            PrintDictionaryBody(menu, GetKindText(gMessageTextMgr, 18, menu->mEntries[menu->mEntryIndex].mBodyTextId));
            PrintDictionaryTitle(menu,
                                 GetKindText(gMessageTextMgr, 18, menu->mEntries[menu->mEntryIndex].mTitleTextId));
            LoadDictionaryPicture(menu, menu->mEntries[menu->mEntryIndex].mPictureIndex);
            CreateDictionaryArrows(menu);
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x400;
            FadeInMainScreen(menu, 10);
            FadeInSubScreen(menu, 10);
            menu->mState = 1;
            break;
        case 1:
            if (IsMainScreenFadeDone(menu) != 0) {
                if (IsSubScreenFadeDone(menu) != 0) {
                    menu->mState = 2;
                }
            }
            break;
        case 2:
            if (IsDictionaryCloseChosen(menu, x, y) != 0) {
                PressCursorObj(&menu->mCloseButton->mCursorObj, 0, 2, 1, 0, 0);
                menu->mDictionaryFgm.Play(37);
                menu->mState = 5;
            } else {
                s32 arrow = GetDictionaryArrowInput(menu, x, y);
                if (arrow == 1) {
                    if (menu->mListIndex != 0) {
                        menu->mListIndex--;
                        if (menu->mScroll != 0) {
                            menu->mScroll--;
                        }
                        menu->mEntryIndex = menu->mListEntries[menu->mListIndex];
                        menu->mState = 3;
                        PressCursorObj(&menu->mArrowButtons[arrow]->mCursorObj, 0, 2, 1, 0, 0);
                        menu->mDictionaryFgm.Play(29);
                    }
                } else if (arrow == 0) {
                    if (menu->mListIndex < menu->mEntryCount - 1) {
                        menu->mListIndex++;
                        if (menu->mScroll < menu->mEntryCount - 5) {
                            menu->mScroll++;
                        }
                        menu->mEntryIndex = menu->mListEntries[menu->mListIndex];
                        menu->mState = 3;
                        PressCursorObj(&menu->mArrowButtons[arrow]->mCursorObj, 0, 2, 1, 0, 0);
                        menu->mDictionaryFgm.Play(29);
                    }
                }
            }
            break;
        case 3:
            if (menu->mArrowButtons[0]->mCursorObj.mPressTimer == 0) {
                if (menu->mArrowButtons[1]->mCursorObj.mPressTimer == 0) {
                    StartMainFadeToBlack(menu, 10);
                    StartSubFadeToBlack(menu, 10);
                    menu->mState = 4;
                }
            }
            break;
        case 4:
            if (IsMainScreenFadeDone(menu) != 0) {
                if (IsSubScreenFadeDone(menu) != 0) {
                    SetDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                           menu->mEntryIndex);
                    DeleteDictionaryArrows(menu);
                    SetDictionaryView(menu, menu->mEntries[menu->mEntryIndex].mView);
                }
            }
            break;
        case 5:
            if (menu->mCloseButton->mCursorObj.mPressTimer == 0) {
                StartMainFadeToBlack(menu, 10);
                StartSubFadeToBlack(menu, 10);
                menu->mState = 6;
            }
            break;
        case 6:
            if (IsMainScreenFadeDone(menu) != 0) {
                if (IsSubScreenFadeDone(menu) != 0) {
                    DeleteDictionaryArrows(menu);
                    SetDictionaryView(menu, 0);
                }
            }
            break;
    }
    return 29;
}

void SetDictionaryView(MenuDictionary *menu, s32 view) {
    menu->mView = view;
    menu->mState = 0;
    menu->mPickedRow = -1;
    if (menu->mView == 0) {
        SetupDictionaryListBg(menu);
    } else {
        SetupDictionaryEntryBg(menu);
    }
}

MenuMgr::MenuMgr()
    : mHeap(0x22500), mMenu(0), mMenuId(0), mNextMenuId(0), mPicture(0), mPokemonPictureId(0), mYakumonoPictureId(0),
      mHp(0) {
    HSN::HeapExpBase *volatile previousHeap;
    HSN::HeapExpBase *menuHeap;
    HSN::HeapExpBase *restoreHeap;
    mMenuRequested = 0;
    mListKind = 1;
    mListFilter = 46;
    mYesChosen = 0;
    mDictionaryScroll = 0;
    gMenuMgr = this;
    ClearMenuYesChosen(this);
    SetLineScrollEnabled(gLineScrollMgr, 1);
    SetupLineScrollSplit(gLineScrollMgr, 16, 8, 7, 127);
    LoadHpGaugeFiles(&mHpGauge);
    LoadMenuCompeTimer(&mCompeTimer);
    ClearMenuCaptureList(this);
    ClearMenuParams(&mParams);
    mParams.mFadeInSubScreen = 1;
    menuHeap = &mHeap;
    previousHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &menuHeap);
    if (mPicture == 0) {
        mPicture = new SubTextureObj();
    }
    restoreHeap = previousHeap;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &restoreHeap);
    reg_GXS_DB_DISPCNT |= 0x10000;
}

inline SubTextureObj::SubTextureObj() : Obj(0x60) {
    mLoaded = 0;
    mFileBufferSize = 0x6400;
    mFileBuffer = AllocBlock(0x6400);
}

MenuMgr::~MenuMgr() {
    if (mPicture != 0) {
        delete mPicture;
        mPicture = 0;
    }
    if (mMenu != 0) {
        delete mMenu;
        mMenu = 0;
    }
}

void UpdateMenuMgr(MenuMgr *mgr) {
    HSN::HeapExpBase *volatile prevHeap;
    HSN::HeapExpBase *heap;
    HSN::HeapExpBase *restoredHeap;
    UpdateHpGauge(&mgr->mHpGauge);
    mgr->mCompeTimer.UpdateTimer();
    heap = &mgr->mHeap;
    prevHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &heap);
    if (mgr->mMenu != 0) {
        s32 nextMenuId = mgr->mMenu->UpdateMenu();
        if (nextMenuId != mgr->mMenuId) {
            mgr->mNextMenuId = nextMenuId;
            mgr->mMenuRequested = 1;
        }
    }
    if (mgr->mMenuRequested != 0) {
        if (mgr->mMenu != 0) {
            if (mgr->mMenu->IsMenuCloseDone() != 0) {
                ChangeOpenMenu(mgr, mgr->mNextMenuId);
            }
        } else {
            ChangeOpenMenu(mgr, mgr->mNextMenuId);
        }
    }
    restoredHeap = prevHeap;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &restoredHeap);
}

void DrawMenuMgr(MenuMgr *mgr) {
    if (mgr->mMenu != 0) {
        mgr->mMenu->DrawMenu();
    }
}

void RequestNextMenu(MenuMgr *mgr, s32 menuId) {
    if (mgr->mMenu != 0) {
        mgr->mMenu->StartMenuClose();
    }
    if (menuId == 1 || menuId == 2) {
        if (IsItemObtained(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], 12) == 0) {
            mgr->mNextMenuId = 1;
        } else {
            mgr->mNextMenuId = 2;
        }
    } else {
        mgr->mNextMenuId = menuId;
    }
    mgr->mMenuRequested = 1;
}

void ChangeOpenMenu(MenuMgr *mgr, s32 menuId) {
    MenuParams params;
    if (mgr->mMenu != 0) {
        mgr->mMenu->WriteParams(&params);
        delete mgr->mMenu;
        mgr->mMenu = 0;
        mgr->mParams.mFadeInMainScreen = params.mFadeInMainScreen;
        mgr->mParams.mFadeInSubScreen = params.mFadeInSubScreen;
        mgr->mParams.mTitleIconX = params.mTitleIconX;
        mgr->mParams.mTitleIconY = params.mTitleIconY;
        mgr->mParams.mCloseRequested = params.mCloseRequested;
        mgr->mParams.mCaptureSpeciesNo = params.mCaptureSpeciesNo;
        mgr->mParams.mCaptureCharacterId = params.mCaptureCharacterId;
    }
    CreateMenu(mgr, menuId, mgr->mParams);
}

void CreateMenu(MenuMgr *mgr, s32 menuId, const MenuParams &params) {
    switch (menuId) {
        case 1:
            mgr->mMenu = new (::operator new(0x8e8)) MenuMiniMapFirst(params);
            break;
        case 2:
            if (gModeMgr->IsCompeRunning(0)) {
                mgr->mMenu = new (::operator new(0x59b4)) MenuMiniMapCapture(params);
            } else {
                mgr->mMenu = new (::operator new(0x59c0)) MenuMiniMapNormal(params);
            }
            break;
        case 3:
            mgr->mMenu = new (::operator new(0x4dc0)) MenuPlayer(params);
            break;
        case 4:
            mgr->mMenu = new (::operator new(0x4d48)) MenuPlayerNoMenu(params);
            break;
        case 5:
            mgr->mMenu = new (::operator new(0x40a4)) MenuNote(params);
            break;
        case 6:
            mgr->mMenu = new (::operator new(0x3368)) MenuNoteTap(params);
            break;
        case 7:
            mgr->mMenu = new (::operator new(0x5500)) MenuMission(params);
            break;
        case 10:
            mgr->mMenu = new (::operator new(0x81b4)) MenuFile(params);
            break;
        case 13:
            mgr->mMenu = new (::operator new(0x60f0)) MenuPokemon(params, 13, 3);
            break;
        case 14:
            mgr->mMenu = new (::operator new(0x5fe8)) MenuPokemonTap(params, 14);
            break;
        case 15:
            mgr->mMenu = new (::operator new(0x60f0)) MenuPokemon(params, 15, 2);
            break;
        case 16:
            mgr->mMenu = new (::operator new(0x60f0)) MenuPokemon(params, 16, 20);
            break;
        case 17:
            mgr->mMenu = new (::operator new(0x5fe8)) MenuPokemonTap(params, 17);
            break;
        case 18:
            mgr->mMenu = new (::operator new(0x5fd0)) MenuPokemonNewEntry(params);
            break;
        case 19:
            mgr->mMenu = new (::operator new(0x5ff4)) MenuYakumono(params);
            break;
        case 20:
            mgr->mMenu = new (::operator new(0x3dc8)) MenuCapture(params);
            break;
        case 21:
            mgr->mMenu = new (::operator new(0x7d38)) MenuSetUp(params);
            break;
        case 27:
            mgr->mMenu = new (::operator new(0xa318)) MenuClearChecker(params);
            break;
        case 28:
            mgr->mMenu = new (::operator new(0x14a4)) MenuContest(params);
            break;
        case 22:
            mgr->mMenu = new (::operator new(0x54f8)) MenuRangerTest(params);
            break;
        case 23:
            mgr->mMenu = new (::operator new(0x54f8)) MenuCaptureCompe(params);
            break;
        case 24:
            mgr->mMenu = new (::operator new(0x4814)) MenuRangerTestRanking(params);
            break;
        case 25:
            mgr->mMenu = new (::operator new(0x4814)) MenuCaptureCompeRanking(params);
            break;
        case 29:
            mgr->mMenu = new (::operator new(0x7650)) MenuDictionary(params);
            break;
    }
    mgr->mMenuId = menuId;
    mgr->mMenuRequested = 0;
}

void RequestMapMenu(MenuMgr *mgr, s32 mapId) {
    mgr->mParams.mMapId = mapId;
    mgr->mParams.mReturnMenuId = 0;
    RequestNextMenu(mgr, 2);
}

void RequestNoteTapMenu(MenuMgr *mgr, s32 mapId) {
    mgr->mParams.mMapId = mapId;
    mgr->mParams.mReturnMenuId = 0;
    RequestMenuByKind(mgr, 15, 128, 96, 0);
}

void RequestPlayerMenu(MenuMgr *mgr) {
    if (mgr->mMenuId != 3) {
        mgr->mParams.mTitleIconX = 24;
        mgr->mParams.mTitleIconY = -32;
        mgr->mParams.mDetailsHidden = 0;
        mgr->mParams.mPokeIconOnly = 0;
        mgr->mParams.mReturnMenuId = 0;
        mgr->mParams.mCloseRequested = 0;
        RequestNextMenu(mgr, 3);
    }
}

void RequestMenuByKind(MenuMgr *mgr, s32 kind, s32 x, s32 y, u8 pokeIconOnly) {
    if (mgr->mMenuId == 3) {
        return;
    }
    mgr->mParams.mIconOriginX = x;
    mgr->mParams.mIconOriginY = y;
    mgr->mParams.mTitleIconX = 24;
    mgr->mParams.mTitleIconY = -32;
    mgr->mParams.mDetailsHidden = 0;
    mgr->mParams.mPokeIconOnly = pokeIconOnly;
    mgr->mParams.mReturnMenuId = 0;
    mgr->mParams.mCloseRequested = 0;
    switch (kind) {
        case 1:
            mgr->mFgm.Play(29);
            ClearMenuYesChosen(mgr);
            DeleteMenuCompeTimer(mgr);
            ReleaseMenuHpGauge(mgr);
            RequestNextMenu(mgr, 3);
            break;
        case 2:
            RequestNextMenu(mgr, 4);
            break;
        case 8:
            if (mgr->mMenuId != 20) {
                RequestNextMenu(mgr, 20);
            }
            break;
        case 7:
            mgr->mMenu->OpenMenuIconSet(15);
            break;
        case 9:
            mgr->mMenu->OpenMenuIconSet(18);
            break;
        case 10:
            RequestNextMenu(mgr, 15);
            break;
        case 11:
            RequestNextMenu(mgr, 22);
            break;
        case 12:
            RequestNextMenu(mgr, 23);
            break;
        case 13:
            RequestNextMenu(mgr, 24);
            break;
        case 14:
            RequestNextMenu(mgr, 25);
            break;
        case 15:
            RequestNextMenu(mgr, 6);
            break;
        case 16:
            RequestNextMenu(mgr, 28);
            break;
        case 17:
            if (mgr->mMenuId == 2) {
                mgr->mMenu->OpenMenuIconSet(29);
            } else {
                RequestMapMenu(mgr, mgr->mParams.mMapId);
                mgr->mParams.mReturnMenuId = 29;
            }
            break;
    }
}

void RequestDetailMenuIfAllowed(MenuMgr *mgr, s32 kind, s32 species, s32 noInKind, u8 detailsHidden) {
    if (mgr->mMenuId != 3 && mgr->mMenuId != 20) {
        RequestDetailMenu(mgr, kind, species, noInKind, detailsHidden);
    }
}

void RequestDetailMenu(MenuMgr *mgr, s32 kind, s32 species, s32 noInKind, u8 detailsHidden) {
    mgr->mParams.mSpecies = species;
    mgr->mParams.mNoInKind = noInKind;
    mgr->mParams.mDetailsHidden = detailsHidden;
    mgr->mParams.mPokeIconOnly = 0;
    mgr->mParams.mIconOriginX = 128;
    mgr->mParams.mIconOriginY = 96;
    mgr->mParams.mTitleIconX = 24;
    mgr->mParams.mTitleIconY = -32;
    mgr->mParams.mReturnMenuId = 0;
    mgr->mParams.mCloseRequested = 0;
    switch (kind) {
        case 3:
            RequestNextMenu(mgr, 14);
            break;
        case 4:
            RequestNextMenu(mgr, 17);
            break;
        case 5:
            RequestNextMenu(mgr, 19);
            break;
        case 6:
            RequestNextMenu(mgr, 18);
            break;
    }
}

void RequestRangerTestMenu(MenuMgr *mgr, s32 trialIndex) {
    mgr->mParams.mTrialIndex = trialIndex;
    RequestMenuByKind(mgr, 11, 128, 96, 0);
}

int IsMenuClosable(MenuMgr *mgr) {
    s32 menuId = mgr->mMenuId;
    if (mgr->mNextMenuId == menuId) {
        switch (menuId) {
            case 3:
            case 4:
            case 6:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 22:
            case 23:
            case 24:
            case 25:
                return 1;
        }
    }
    return 0;
}

void CloseMenuToMap(MenuMgr *mgr) {
    if (IsMenuClosable(mgr)) {
        RequestNextMenu(mgr, 2);
    }
}

int IsNonDetailMenuOpen(MenuMgr *mgr) {
    if (mgr->mMenuId == mgr->mNextMenuId) {
        if (IsDetailMenuOpen(mgr)) {
            return 0;
        }
        if ((u32) mgr->mMenuId <= 2) {
            return 0;
        }
    }
    return 1;
}

int IsDetailMenuOpen(MenuMgr *mgr) {
    if (mgr->mMenuId == 17 || mgr->mMenuId == 14 || mgr->mMenuId == 19) {
        return 1;
    }
    if (mgr->mNextMenuId == 17 || mgr->mNextMenuId == 14 || mgr->mNextMenuId == 19) {
        return 1;
    }
    return 0;
}

int IsPointOnMenu(MenuMgr *mgr, s32 x, s32 y) {
    MenuBase *menu = mgr->mMenu;
    if (menu != 0 && menu->GetMenuPick(x, y) != -1) {
        return 1;
    }
    return 0;
}

int IsMenuMgrChoiceOpen(MenuMgr *mgr) {
    MenuBase *menu = mgr->mMenu;
    if (menu == 0) {
        return 0;
    }
    return menu->IsMenuChoiceOpen();
}

void SetMenuHpGaugeHpNow(MenuMgr *mgr, s32 hitPoints, s32 hpMax) {
    mgr->mHp = hitPoints;
    SetHpGaugeHpNow(&mgr->mHpGauge, hitPoints, hpMax);
}

void SetMenuHpGaugeHp(MenuMgr *mgr, s32 hitPoints) {
    mgr->mHp = hitPoints;
    SetHpGaugeHp(&mgr->mHpGauge, mgr->mHp);
}

void SetMenuHpGaugeHpMax(MenuMgr *mgr, s32 hpMax) {
    SetHpGaugeHpMax(&mgr->mHpGauge, hpMax);
}

void DecrementMenuHpGaugeHp(MenuMgr *mgr) {
    if (mgr->mHp > 0) {
        mgr->mHp = mgr->mHp - 1;
    }
    DecrementHpGaugeHp(&mgr->mHpGauge);
}

void IncrementMenuHpGaugeHp(MenuMgr *mgr) {
    if (mgr->mHp < 90) {
        mgr->mHp = mgr->mHp + 1;
    }
    SetHpGaugeHp(&mgr->mHpGauge, mgr->mHp);
}

void SetMenuHpGaugePartnerValue(MenuMgr *mgr, s32 value) {
    SetHpGaugePartnerValue(&mgr->mHpGauge, value);
}

void SetMenuHpGaugePartnerFraction(MenuMgr *mgr, s32 fraction) {
    SetHpGaugePartnerFraction(&mgr->mHpGauge, fraction);
}

void SetMenuHpGaugePartnerMax(MenuMgr *mgr, s32 max) {
    SetHpGaugePartnerMax(&mgr->mHpGauge, max);
}

void AddMenuHpGaugePartnerFraction(MenuMgr *mgr, s32 amount) {
    AddHpGaugePartnerFraction(&mgr->mHpGauge, amount);
}

void ShowMenuHpGauge(MenuMgr *mgr) {
    SetupHpGaugeObjs(&mgr->mHpGauge);
    SetHpGaugeParked(&mgr->mHpGauge, 0);
    UpdateHpGaugePositions(&mgr->mHpGauge);
}

static inline u32 GetMenuPictureBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsMenuPictureFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void ReleaseMenuHpGauge(MenuMgr *mgr) {
    SetHpGaugeParked(OFFSET_PTR(InfoHpGauge, mgr, 0xb4), 1);
    PlaceHpGaugeOffScreen(&mgr->mHpGauge);
    ReleaseHpGaugeObjs(&mgr->mHpGauge);
}

static inline const char *GetMenuYakumonoPictureFileName(YakumonoCsv *csv, s32 yakumonoIndex) {
    if (csv->mYakumono[yakumonoIndex].mPictureFileName != 0) {
        return *csv->mYakumono[yakumonoIndex].mPictureFileName;
    } else if (csv->mYakumono[yakumonoIndex].mDrawDesc != 0) {
        return csv->mYakumono[yakumonoIndex].mDrawDesc->mFileName;
    } else {
        return NULL;
    }
}

void ShowMenuCompeTimer(MenuMgr *mgr, s32 showMode) {
    if (gModeMgr->IsCompeRunning(0)) {
        CreateMenuCompeTimerObjs(&mgr->mCompeTimer, showMode);
    }
}

void DeleteMenuCompeTimer(MenuMgr *mgr) {
    DeleteMenuCompeTimerObjs(&mgr->mCompeTimer);
}

void ClearMenuCaptureList(MenuMgr *mgr) {
    s32 zero = 0;
    s32 i;
    for (i = 0; i < 7; i++) {
        mgr->mCapturedSpeciesNos[i] = zero;
        mgr->mCapturedScores[i] = zero;
    }
    mgr->mCapturedCount = zero;
    mgr->mCapturedChanged = zero;
}

void AddMenuCaptureListEntry(MenuMgr *mgr, s32 speciesNo, s32 score) {
    s32 i;
    for (i = 6; i > 0; i--) {
        mgr->mCapturedSpeciesNos[i] = mgr->mCapturedSpeciesNos[i - 1];
        mgr->mCapturedScores[i] = mgr->mCapturedScores[i - 1];
    }
    mgr->mCapturedSpeciesNos[0] = speciesNo;
    mgr->mCapturedScores[0] = score;
    mgr->mCapturedCount = mgr->mCapturedCount + 1;
    mgr->mCapturedChanged = 1;
}

void ClearMenuYesChosen(MenuMgr *mgr) {
    mgr->mYesChosen = 0;
}

void ShowMenuPokemonPicture(MenuMgr *mgr, s32 pokemonPictureId, s32 reload) {
    DataFile data;
    CompressibleFile file;
    void *buffer;
    u8 *fileNames;
    if (pokemonPictureId == 0) {
        if (mgr->mPicture->mLoaded != 0) {
            ReleaseSubTextureObj(mgr->mPicture);
        }
        SetObjParked(mgr->mPicture, 1);
    } else {
        if (mgr->mPokemonPictureId == pokemonPictureId && reload == 0) {
            if (mgr->mPicture->mLoaded != 0) {
                ReleaseSubTextureObj(mgr->mPicture);
            }
            SetSubTextureObjDesc(mgr->mPicture, 1);
        } else if (mgr->mPokemonPictureId != 0 && mgr->mPokemonPictureId == pokemonPictureId && reload == 0) {
        } else {
            if (mgr->mPicture->mLoaded != 0) {
                ReleaseSubTextureObj(mgr->mPicture);
            }
            ClearDataFile(&data);
            InitFile(&file);
            OpenCompressibleFile(&file, "menu/pokemon_filename.dat");
            buffer = AllocBlock(GetMenuPictureBufferSize(&file, 1));
            ReadFileData(&file, buffer, 0);
            DC_FlushRange(buffer, GetFileDataSize(&file));
            LoadDataFileData(&data, buffer, GetFileDataSize(&file));
            fileNames = FindDataFileEntry(&data, "pokemon_filename");
            if ((u32) (pokemonPictureId - 28) <= 1) {
                LoadSubTextureObjEntry(mgr->mPicture, ((char **) fileNames)[pokemonPictureId], "standObjDesc", 1);
            } else {
                LoadSubTextureObj(mgr->mPicture, ((char **) fileNames)[pokemonPictureId], 1);
            }
            FreeBlock(buffer);
            if (IsMenuPictureFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        }
        SetObjPosition(mgr->mPicture, -40, 220);
        RewindObjAnim(mgr->mPicture);
        SetObjParked(mgr->mPicture, 0);
        SetObjPriority(mgr->mPicture, 1);
        SetObjReverseParts(mgr->mPicture, 1);
    }
    mgr->mPokemonPictureId = pokemonPictureId;
    mgr->mYakumonoPictureId = 0;
}

void ShowMenuPokemonPictureEntry(MenuMgr *mgr, s32 pokemonPictureId, const char *entryName, s32 reload) {
    DataFile data;
    CompressibleFile file;
    void *buffer;
    if (pokemonPictureId == 0) {
        if (mgr->mPicture->mLoaded != 0) {
            ReleaseSubTextureObj(mgr->mPicture);
        }
        SetObjParked(mgr->mPicture, 1);
    } else {
        if (mgr->mPokemonPictureId == pokemonPictureId && reload == 0) {
            if (mgr->mPicture->mLoaded != 0) {
                ReleaseSubTextureObj(mgr->mPicture);
            }
            SetSubTextureObjDesc(mgr->mPicture, 1);
        } else if (mgr->mPokemonPictureId != 0 && mgr->mPokemonPictureId == pokemonPictureId && reload == 0) {
        } else {
            if (mgr->mPicture->mLoaded != 0) {
                ReleaseSubTextureObj(mgr->mPicture);
            }
            ClearDataFile(&data);
            InitFile(&file);
            OpenCompressibleFile(&file, "menu/pokemon_filename.dat");
            buffer = AllocBlock(GetMenuPictureBufferSize(&file, 1));
            ReadFileData(&file, buffer, 0);
            DC_FlushRange(buffer, GetFileDataSize(&file));
            LoadDataFileData(&data, buffer, GetFileDataSize(&file));
            LoadSubTextureObjEntry(mgr->mPicture,
                                   ((char **) FindDataFileEntry(&data, "pokemon_filename"))[pokemonPictureId],
                                   entryName, 1);
            FreeBlock(buffer);
            if (IsMenuPictureFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        }
        SetObjPosition(mgr->mPicture, -40, 220);
        RewindObjAnim(mgr->mPicture);
        SetObjParked(mgr->mPicture, 0);
        SetObjPriority(mgr->mPicture, 1);
        SetObjReverseParts(mgr->mPicture, 1);
    }
    mgr->mPokemonPictureId = pokemonPictureId;
    mgr->mYakumonoPictureId = 0;
}

void ShowMenuDeoxysPicture(MenuMgr *mgr, s32 deoxysIndex) {
    DataFile data;
    CompressibleFile file;
    void *buffer;
    if (mgr->mPicture->mLoaded != 0) {
        ReleaseSubTextureObj(mgr->mPicture);
    }
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menu/pokemon_filename.dat");
    buffer = AllocBlock(GetMenuPictureBufferSize(&file, 1));
    ReadFileData(&file, buffer, 0);
    DC_FlushRange(buffer, GetFileDataSize(&file));
    LoadDataFileData(&data, buffer, GetFileDataSize(&file));
    LoadSubTextureObj(mgr->mPicture, ((char **) FindDataFileEntry(&data, "pokemon_deoxys_filename"))[deoxysIndex], 1);
    FreeBlock(buffer);
    if (IsMenuPictureFileOpen(&file)) {
        FS_CloseFile(&file);
    }
    SetObjPosition(mgr->mPicture, -40, 220);
    RewindObjAnim(mgr->mPicture);
    SetObjParked(mgr->mPicture, 0);
    SetObjPriority(mgr->mPicture, 1);
    SetObjReverseParts(mgr->mPicture, 1);
    mgr->mPokemonPictureId = 213;
    mgr->mYakumonoPictureId = 0;
}

void ShowMenuYakumonoPicture(MenuMgr *mgr, s32 yakumonoPictureId, s32 reload) {
    if (yakumonoPictureId == 0) {
        if (mgr->mPicture->mLoaded != 0) {
            ReleaseSubTextureObj(mgr->mPicture);
        }
        SetObjParked(mgr->mPicture, 1);
    } else {
        if (mgr->mYakumonoPictureId == yakumonoPictureId && reload == 0) {
            if (mgr->mPicture->mLoaded != 0) {
                ReleaseSubTextureObj(mgr->mPicture);
            }
            SetSubTextureObjDesc(mgr->mPicture, 3);
        } else if (mgr->mYakumonoPictureId != 0 && mgr->mYakumonoPictureId == yakumonoPictureId && reload == 0) {
        } else if (mgr->mParams.mNoInKind == 46) {
            LoadSubTextureObj(mgr->mPicture, "pz/haganeil_z.dat", 1);
        } else {
            const char *fileName = GetMenuYakumonoPictureFileName(gYakumonoCsv, yakumonoPictureId);
            LoadSubTextureObjEntry(mgr->mPicture, fileName, "standObjDesc", 3);
        }
        SetObjPosition(mgr->mPicture, -40, 220);
        RewindObjAnim(mgr->mPicture);
        SetObjParked(mgr->mPicture, 0);
        SetObjPriority(mgr->mPicture, 1);
        SetObjReverseParts(mgr->mPicture, 1);
    }
    mgr->mYakumonoPictureId = yakumonoPictureId;
    mgr->mPokemonPictureId = 0;
}

void ReleaseMenuPicture(MenuMgr *mgr) {
    if (mgr->mPicture != 0) {
        RewindObjAnim(mgr->mPicture);
        if (mgr->mPicture->mLoaded != 0) {
            ReleaseSubTextureObj(mgr->mPicture);
        }
    }
}

void SetMenuPicturePosition(MenuMgr *mgr, s32 x, s32 y) {
    if (mgr->mPicture != 0) {
        SetObjPosition(mgr->mPicture, x, y);
    }
}

s32 GetMenuPictureX(MenuMgr *mgr) {
    if (mgr->mPicture != 0) {
        return GetObjX(mgr->mPicture);
    }
    return 0;
}

s32 GetMenuPictureY(MenuMgr *mgr) {
    if (mgr->mPicture != 0) {
        return GetObjY(mgr->mPicture);
    }
    return 0;
}

void SetMenuPictureParked(MenuMgr *mgr, s32 parked) {
    if (mgr->mPicture != 0) {
        SetObjParked(mgr->mPicture, parked);
    }
}

s32 IsMenuPictureAnimDone(MenuMgr *mgr) {
    if (mgr->mPicture != 0) {
        return IsObjAnimFinished(mgr->mPicture);
    }
    return 1;
}
