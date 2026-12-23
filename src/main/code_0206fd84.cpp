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

static UnkStruct_020ea990 data_020ea990[37] = {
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
MenuMgr *data_020f4724;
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
static Unk0208eb20B data_020ea804[33] = {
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

static inline void ReopenPokemonMenuIcon(UnkStruct_0208eebc *group, s32 index, s32 startScale);

enum Unk0207f60cA { Unk0207f60cA_0 };

static inline MapParams *GetYakumonoMapMgrRecord(s32 mapIndex);

static inline void QueueYakumonoTextChars(s32 pixels, u16 size, s32 dest);

enum Unk0207e270E { Unk0207e270E_0 };

static inline YakumonoRow *GetMenuYakumonoRow(Unk0207e270E yakumonoIndex);

static inline void SetFileShadowOffset(TouchShadowObj *shadow, s16 offset);

static inline u32 GetClearCheckerBufferSize(CompressibleFile *file, s32 count);

static inline BOOL IsDictionaryPrintFileOpen(CompressibleFile *file);

UnkStruct_0208fbf8::~UnkStruct_0208fbf8() {
    if (mUnk_0c90 != 0) {
        delete mUnk_0c90;
    }
    if (mUnk_0c94 != 0) {
        delete mUnk_0c94;
    }
}

void func_0208fbcc(UnkStruct_0208fbf8 *p, s32 q, s32 r) {
    SetObjPosition(&p->mUnk_0c24, q, r);
    if (p->mUnk_0c90 != 0) {
        SetObjPosition(p->mUnk_0c90, q, r);
    }
}

void UnkStruct_0208fbf8::func_0208fb60() {
    if (mUnk_0c94 != 0) {
        delete mUnk_0c94;
        mUnk_0c94 = 0;
    }
    FreeObjCharsVram(&mUnk_0c24);
    FreeObjPaletteVram(&mUnk_0c24);
    if (mUnk_0c90 != 0) {
        FreeObjCharsVram(mUnk_0c90);
        FreeObjPaletteVram(mUnk_0c90);
        delete mUnk_0c90;
        mUnk_0c90 = 0;
    }
    mUnk_0cc1 = 0;
}

static inline BOOL IsMenuIconFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void UnkStruct_0208fbf8::func_0208f8c8(s32 a, signed char b, s32 c, u8 d, u8 e) {
    u8 k;
    DataFile g;
    CompressibleFile f;
    s32 i;
    ClearDataFile(&g);
    InitFile(&f);
    OpenCompressibleFile(&f, data_020ea990[a].mUnk_00);
    ReadFileData(&f, &mUnk_0004, 0);
    DC_FlushRange(&mUnk_0004, GetFileDataSize(&f));
    LoadDataFileData(&g, &mUnk_0004, GetFileDataSize(&f));
    mUnk_0000 = (Unk020295fcE *) FindDataFileEntry(&g, "standObjDesc");
    SetObjDesc(&mUnk_0c24, (u8 *) mUnk_0000, 1, 0);
    if ((mUnk_0cc4 & 0x20) != 0) {
        QueueSubObjChars(&mUnk_0c24, mUnk_0000->mChars->mData, mUnk_0000->mChars->mSize);
    } else {
        QueueMainObjChars(&mUnk_0c24, mUnk_0000->mChars->mData, mUnk_0000->mChars->mSize);
    }
    SetObjAnim(&mUnk_0c24, 0);
    FreeObjMatrix(&mUnk_0c24);
    RewindObjAnim(&mUnk_0c24);
    SetObjAnimPaused(&mUnk_0c24, 0);
    k = e;
    SetObjPriority(&mUnk_0c24, k);
    SetObjReverseParts(&mUnk_0c24, 1);
    MIi_CpuCopy16(mUnk_0000->mPalette->mData, &mUnk_0c04, 0x20);
    for (i = 0; i < 16; i++) {
        u16 w = mUnk_0c04[i];
        mUnk_0c04[i] = (((w & 0x7c00) >> 11) << 10) | (((w & 0x1f) >> 1) | (((w & 0x3e0) >> 6) << 5));
    }
    {
        HeapReuseFreedScope v;
        mUnk_0cc0 = data_020ea990[a].mUnk_15;
        if (mUnk_0c90 == 0) {
            mUnk_0c90 = new Obj(mUnk_0c24);
        }
        FreeObjMatrix(mUnk_0c90);
        RewindObjAnim(mUnk_0c90);
        SetObjPriority(mUnk_0c90, k);
        if (mUnk_0cc0 == 1) {
            SetObjAnimPaused(mUnk_0c90, 0);
            SetObjAnim(mUnk_0c90, 1);
        } else {
            SetObjAnim(mUnk_0c90, 0);
            SetObjAnimPaused(mUnk_0c90, 1);
            func_0208f848(this, 1);
        }
        if (c != 0) {
            if (mUnk_0c94 == 0) {
                mUnk_0c94 = new TouchShadowObj(mUnk_0c24);
            }
            SetObjAnim(mUnk_0c94, data_020ea990[a].mShadowAnimId);
            FreeObjMatrix(mUnk_0c94);
            RewindObjAnim(mUnk_0c94);
            SetObjPriority(mUnk_0c94, k);
            if (data_020ea990[a].mShadowAnimId == 0) {
                mUnk_0c94->mPaletteOffset = b - (signed char) (mUnk_0c94->mPaletteVram->mEntry->mBlock->mStart >> 5);
            }
        }
        mUnk_0cc1 = 1;
        func_0208f674(this, d);
    }
    if (IsMenuIconFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_0208f878(UnkStruct_0208fbf8 *a, s32 b) {
    if (a->mUnk_0c94 != 0) {
        SetObjParked(a->mUnk_0c94, b);
    }
    SetTouchObjParked(&a->mUnk_0c24, b);
    if (a->mUnk_0c90 != 0) {
        if (a->mUnk_0cc0 != 0) {
            SetObjParked(a->mUnk_0c90, b);
        } else {
            SetObjParked(a->mUnk_0c90, 1);
        }
    }
}

void func_0208f848(UnkStruct_0208fbf8 *a, s32 b) {
    Obj *p = a->mUnk_0c90;
    if (p != 0) {
        if (a->mUnk_0cc0 != 0) {
            SetObjParked(p, b);
        } else {
            SetObjParked(p, 1);
        }
    }
}

void func_0208f830(UnkStruct_0208fbf8 *a, s32 b) {
    if (a->mUnk_0c94 != 0) {
        SetObjParked(a->mUnk_0c94, b);
    }
}

void func_0208f7e8(UnkStruct_0208fbf8 *a, u8 b) {
    a->mKind = b;
    SetTouchObjArea(&a->mUnk_0c24, TOUCH_AREA_AT_OBJ, data_020ea990[b].mUnk_04, data_020ea990[b].mUnk_08,
                    data_020ea990[b].mUnk_0c, data_020ea990[b].mUnk_10);
}

void func_0208f7d4(UnkStruct_0208fbf8 *p, u16 q, u16 r) {
    p->mUnk_0ca8 = q;
    p->mUnk_0caa = r;
}

void func_0208f75c(UnkStruct_0208fbf8 *a, s32 b, s32 c, s32 d) {
    s32 e[4];
    if (a->mUnk_0cc1 != 0) {
        a->mUnk_0cac = b;
        __clear(e, 16);
        e[0] = a->mUnk_0cac;
        e[3] = a->mUnk_0cac;
        FreeObjMatrix(&a->mUnk_0c24);
        SetObjMatrix(&a->mUnk_0c24, e);
        if (a->mUnk_0c94 != 0) {
            FreeObjMatrix(a->mUnk_0c94);
            SetObjMatrix(a->mUnk_0c94, e);
        }
        a->mUnk_0cb4 = d;
        a->mUnk_0cb0 = c;
    }
}

void func_0208f724(UnkStruct_0208fbf8 *p, s32 q) {
    if (p->mUnk_0cc1 == 1) {
        SetObjAttrBits(&p->mUnk_0c24, q);
        if (p->mUnk_0c94 != 0) {
            SetObjAttrBits(p->mUnk_0c94, q);
        }
    }
}

void func_0208f6ec(UnkStruct_0208fbf8 *icon, s32 pressOffset, signed char paletteRow, s32 pushFrameCount,
                   signed char returnFrameCount) {
    StartTouchObjPress(
        &icon->mUnk_0c24, pressOffset, pressOffset, pushFrameCount, returnFrameCount,
        (signed char) (paletteRow - (signed char) (icon->mUnk_0c24.mPaletteVram->mEntry->mBlock->mStart >> 5)));
}

void func_0208f674(UnkStruct_0208fbf8 *a, u8 b) {
    if (a->mUnk_0cc1 == 1) {
        a->mUnk_0c24.mTouchEnabled = b;
        if ((a->mUnk_0cc4 & 0x20) != 0) {
            if (b == 0) {
                QueueSubObjPalette(&a->mUnk_0c24, a->mUnk_0c04, 0x20);
            } else {
                QueueSubObjPalette(&a->mUnk_0c24, a->mUnk_0000->mPalette->mData, 0x20);
            }
        } else {
            if (b == 0) {
                QueueMainObjPalette(&a->mUnk_0c24, a->mUnk_0c04, 0x20);
            } else {
                QueueMainObjPalette(&a->mUnk_0c24, a->mUnk_0000->mPalette->mData, 0x20);
            }
        }
    }
}

BOOL func_0208f614(UnkStruct_0208fbf8 *icon) {
    if (icon->mUnk_0cc1 == 0) {
        return 0;
    }
    if (icon->mUnk_0c90 != 0) {
        s16 y = GetObjY(&icon->mUnk_0c24);
        s16 x = GetObjX(&icon->mUnk_0c24);
        SetObjPosition(icon->mUnk_0c90, x, y);
    }
    if (icon->mUnk_0c24.mPressTimer != 0) {
        return 1;
    }
    return 0;
}

void func_0208f600(UnkStruct_0208fbf8 *p, u16 q, u16 r) {
    p->mUnk_0cbc = q;
    p->mUnk_0cbe = r;
}

void func_0208f5ec(UnkStruct_0208fbf8 *p, s16 q, s16 r) {
    p->mUnk_0cb8 = q;
    p->mUnk_0cba = r;
}

int func_0208f0e8(UnkStruct_0208fbf8 *icon) {
    s32 scalePerFrame = icon->mUnk_0cb4;
    s32 matrix[4];
    s32 targetScale;
    s32 scaleOrX;
    s32 y;
    if (scalePerFrame != 0) {
        targetScale = icon->mUnk_0cb0;
        scaleOrX = icon->mUnk_0cac;
        if ((scaleOrX > targetScale && scaleOrX + scalePerFrame <= targetScale) ||
            (scaleOrX < targetScale && scaleOrX + scalePerFrame >= targetScale)) {
            icon->mUnk_0cac = targetScale;
            icon->mUnk_0cb0 = icon->mUnk_0cb4 = 0;
        } else {
            icon->mUnk_0cac += scalePerFrame;
        }
        __clear(matrix, 16);
        matrix[0] = icon->mUnk_0cac;
        matrix[3] = icon->mUnk_0cac;
        FreeObjMatrix(&icon->mUnk_0c24);
        SetObjMatrix(&icon->mUnk_0c24, matrix);
        if (icon->mUnk_0c94 != 0) {
            FreeObjMatrix(icon->mUnk_0c94);
            SetObjMatrix(icon->mUnk_0c94, matrix);
        }
    }
    switch (icon->mUnk_0ca0) {
        case 1:
            if (&data_020ea804[icon->mUnk_0c98] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mUnk_0c24), icon->mUnk_0cbc, icon->mUnk_0ca8);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mUnk_0c24), icon->mUnk_0cbe, icon->mUnk_0ca8);
                func_0208fbcc(icon, scaleOrX, y);
                if (icon->mUnk_0ca8 == 0) {
                    if (icon->mUnk_0cc1 == 1) {
                        icon->mUnk_0ca0 = 2;
                    }
                    func_0208f724(icon, 0);
                    if (icon->mUnk_0c98 == 16 && IsObjParked(&icon->mUnk_0c24) == 1) {
                    } else if (IsObjParked(&icon->mUnk_0c24) == 0) {
                        func_0208f848(icon, 0);
                    }
                    return 1;
                }
                icon->mUnk_0ca8 -= 1;
            }
            break;
        case 3:
            scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mUnk_0c24), 24, icon->mUnk_0ca8);
            y = ComputeNextTowardTarget((s16) GetObjY(&icon->mUnk_0c24), -205, icon->mUnk_0ca8);
            if (icon->mUnk_0ca8 == 0) {
                func_0208fbcc(icon, scaleOrX, y);
                if (icon->mUnk_0cc1 == 1) {
                    icon->mUnk_0ca0 = 0;
                }
                icon->func_0208fb60();
                return 1;
            }
            if (icon->mUnk_0caa != 0) {
                icon->mUnk_0caa -= 1;
                break;
            }
            func_0208fbcc(icon, scaleOrX, y);
            icon->mUnk_0ca8 -= 1;
            if (y < -32) {
                if (icon->mUnk_0cc1 == 1) {
                    icon->mUnk_0ca0 = 0;
                }
                func_0208f878(icon, 1);
                icon->func_0208fb60();
                return 1;
            }
            break;
        case 4:
            if (&data_020ea804[icon->mUnk_0c98] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mUnk_0c24), icon->mUnk_0cb8, icon->mUnk_0ca8);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mUnk_0c24), icon->mUnk_0cba, icon->mUnk_0ca8);
                if (icon->mUnk_0ca8 == 0) {
                    func_0208fbcc(icon, scaleOrX, y);
                    if (icon->mUnk_0cc1 == 1) {
                        icon->mUnk_0ca0 = 0;
                    }
                    return 1;
                }
                if (icon->mUnk_0caa != 0) {
                    icon->mUnk_0caa -= 1;
                    if (icon->mUnk_0caa == 0) {
                        func_0208f848(icon, 1);
                        func_0208f724(icon, 0x100);
                        func_0208f75c(icon, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                func_0208fbcc(icon, scaleOrX, y);
                icon->mUnk_0ca8 -= 1;
                if (icon->mUnk_0ca8 == 0) {
                    func_0208f724(icon, 0);
                    func_0208f878(icon, 1);
                }
            }
            break;
        case 5:
            if (&data_020ea804[icon->mUnk_0c98] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mUnk_0c24), icon->mUnk_0cb8, icon->mUnk_0ca8);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mUnk_0c24), icon->mUnk_0cba, icon->mUnk_0ca8);
                if (icon->mUnk_0ca8 == 0) {
                    func_0208fbcc(icon, scaleOrX, y);
                    if (icon->mUnk_0cc1 == 1) {
                        icon->mUnk_0ca0 = 0;
                    }
                    return 1;
                }
                if (icon->mUnk_0caa != 0) {
                    icon->mUnk_0caa -= 1;
                    if (icon->mUnk_0caa == 0) {
                        func_0208f848(icon, 1);
                    }
                    break;
                }
                func_0208fbcc(icon, scaleOrX, y);
                icon->mUnk_0ca8 -= 1;
                if (icon->mUnk_0ca8 == 0) {
                    func_0208f878(icon, 1);
                }
            }
            break;
        case 6:
            if (&data_020ea804[icon->mUnk_0c98] != 0) {
                scaleOrX = ComputeNextTowardTarget((s16) GetObjX(&icon->mUnk_0c24), icon->mUnk_0cb8, icon->mUnk_0ca8);
                y = ComputeNextTowardTarget((s16) GetObjY(&icon->mUnk_0c24), icon->mUnk_0cba, icon->mUnk_0ca8);
                if (icon->mUnk_0ca8 == 0) {
                    func_0208fbcc(icon, scaleOrX, y);
                    if (icon->mUnk_0cc1 == 1) {
                        icon->mUnk_0ca0 = 0;
                    }
                    icon->mUnk_0c98 = 0;
                    func_0208f7e8(icon, 0);
                    icon->func_0208fb60();
                    return 1;
                }
                if (icon->mUnk_0caa != 0) {
                    icon->mUnk_0caa -= 1;
                    if (icon->mUnk_0caa == 0) {
                        func_0208f848(icon, 1);
                        func_0208f724(icon, 0x100);
                        func_0208f75c(icon, 0x1000, 0x5000, 0x800);
                    }
                    break;
                }
                func_0208fbcc(icon, scaleOrX, y);
                icon->mUnk_0ca8 -= 1;
                if (icon->mUnk_0ca8 == 0) {
                    func_0208f724(icon, 0);
                    func_0208f878(icon, 1);
                }
            }
            break;
        case 7:
            if (icon->mUnk_0ca8 == 0) {
                if (icon->mUnk_0cc1 == 1) {
                    icon->mUnk_0ca0 = 0;
                }
                icon->func_0208fb60();
                return 1;
            }
            if (icon->mUnk_0ca8 != 0) {
                icon->mUnk_0ca8 -= 1;
                if (icon->mUnk_0ca8 == 0) {
                    func_0208f848(icon, 1);
                    func_0208f830(icon, 1);
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0208eebc::UnkStruct_0208eebc(u16 a, s32 b) {
    s32 i;
    s32 j;
    mUnk_40 = 0;
    mUnk_44 = 0;
    mUnk_6c = 0;
    for (i = 0; i < 9; i++) {
        mUnk_48[i] = 0;
    }
    for (j = 0; j < b; j++) {
        UnkStruct_0208fbf8 *p = new UnkStruct_0208fbf8(a);
        mUnk_48[j] = p;
    }
    if (mUnk_40 == 0) {
        for (i = 0; i < 16; i++) {
            mUnk_00[i] = 0x2529;
        }
        if ((a & 0x20) != 0) {
            mUnk_40 = AllocPaletteVram(&gObjSubMgr->mPlttVramMgr, (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            QueueCallThreeArgs(gCallQueue, 0x68, (s32) this, mUnk_40->mEntry->mBlock->mStart, 32);
        } else {
            mUnk_40 = AllocPaletteVram(&gObjMainMgr->mPlttVramMgr, (signed char *) this, 16, 32);
            DC_FlushRange(this, 32);
            QueueCallThreeArgs(gCallQueue, 0x37, (s32) this, mUnk_40->mEntry->mBlock->mStart, 32);
        }
    }
    if (mUnk_44 == 0) {
        for (i = 0; i < 16; i++) {
            mUnk_20[i] = 0x7fff;
        }
        if ((a & 0x20) != 0) {
            mUnk_44 = AllocPaletteVram(&gObjSubMgr->mPlttVramMgr, (signed char *) mUnk_20, 16, 32);
            DC_FlushRange(mUnk_20, 32);
            QueueCallThreeArgs(gCallQueue, 0x68, (s32) mUnk_20, mUnk_44->mEntry->mBlock->mStart, 32);
        } else {
            mUnk_44 = AllocPaletteVram(&gObjMainMgr->mPlttVramMgr, (signed char *) mUnk_20, 16, 32);
            DC_FlushRange(mUnk_20, 32);
            QueueCallThreeArgs(gCallQueue, 0x37, (s32) mUnk_20, mUnk_44->mEntry->mBlock->mStart, 32);
        }
    }
    for (i = 0; i < 9; i++) {
        if (mUnk_48[i] != 0) {
            func_0208f878(mUnk_48[i], 1);
        }
    }
}

UnkStruct_0208eebc::~UnkStruct_0208eebc() {
    s32 i;
    if (mUnk_40 != 0) {
        if (mUnk_40 != 0) {
            FreePaletteVramRef(mUnk_40);
        }
    }
    if (mUnk_44 != 0) {
        if (mUnk_44 != 0) {
            FreePaletteVramRef(mUnk_44);
        }
    }
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *p = mUnk_48[i];
        if (p != 0) {
            if (p != 0) {
                p->~UnkStruct_0208fbf8();
                ::operator delete(p);
            }
        }
    }
}

enum Unk0208eb20A { Unk0208eb20A_0 };

static inline Unk0208eb20B *GetMenuIconSet(s32 setIndex) {
    return &data_020ea804[setIndex];
}

void func_0208ee58(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, u8 f) {
    a->mUnk_6c = e;
    func_0208ec74(a, b, c, d, 1, f);
}

void func_0208ee40(UnkStruct_0208eebc *a, s32 b, s32 c) {
    a->mUnk_6c = c;
    func_0208ec74(a, b, 0, 0, 0, 0);
}

void func_0208edf8(UnkStruct_0208eebc *a, s32 b, s32 c, u8 d, u8 priority) {
    s32 paletteRow;
    UnkStruct_0208fbf8 *icon = a->mUnk_48[b];
    if (icon != 0) {
        if (a->mUnk_40 != 0) {
            paletteRow = a->mUnk_40->mEntry->mBlock->mStart / (a->mUnk_40->mEntry->mColorCount * 2);
        } else {
            paletteRow = 0;
        }
        icon->func_0208f8c8(c, paletteRow, 1, d, priority);
    }
}

void func_0208ec74(UnkStruct_0208eebc *a, s32 b, s16 c, s16 d, s32 e, s32 f) {
    s32 iconIndex;
    s32 delayTimer;
    u8 defaultEnabled;
    s32 parked;
    s32 copyParked;
    s32 zero;
    s32 slot;
    u8 enabled;
    s32 pairOffset;
    Unk0208eb20B *iconSet;
    iconSet = &data_020ea804[b];
    if (iconSet != 0) {
        delayTimer = 0;
        defaultEnabled = 0;
        parked = 0;
        copyParked = 0;
        zero = 0;
        for (iconIndex = 0; iconIndex < iconSet->mUnk_08; iconIndex++) {
            slot = func_0208eaf4(a);
            if (slot != ~zero) {
                if (f == iconSet->mUnk_04[iconIndex] || f == 0) {
                    enabled = 1;
                } else {
                    enabled = defaultEnabled;
                }
                func_0208edf8(a, slot, iconSet->mUnk_04[iconIndex], enabled, iconSet->mPriority);
                if (a->mUnk_48[slot] != 0) {
                    func_0208f5ec(a->mUnk_48[slot], c, d);
                }
                if (a->mUnk_48[slot] != 0) {
                    func_0208f878(a->mUnk_48[slot], parked);
                }
                if (a->mUnk_48[slot] != 0) {
                    a->mUnk_48[slot]->mUnk_0c98 = b;
                }
                u8 kind = iconSet->mUnk_04[iconIndex];
                if (a->mUnk_48[slot] != 0) {
                    func_0208f7e8(a->mUnk_48[slot], kind);
                }
                if (e != 0) {
                    if (a->mUnk_48[slot] != 0) {
                        func_0208fbcc(a->mUnk_48[slot], c, d);
                    }
                    u8 targetY = *(iconSet->mUnk_00 + iconIndex * 2 + 1);
                    u8 targetX = iconSet->mUnk_00[iconIndex * 2];
                    if (a->mUnk_48[slot] != 0) {
                        func_0208f600(a->mUnk_48[slot], targetX, targetY);
                    }
                    if (a->mUnk_48[slot] != 0) {
                        func_0208f848(a->mUnk_48[slot], 1);
                    }
                    if (a->mUnk_48[slot] != 0 && a->mUnk_48[slot]->mUnk_0cc1 == 1) {
                        a->mUnk_48[slot]->mUnk_0ca0 = 1;
                    }
                    if (a->mUnk_48[slot] != 0) {
                        func_0208f7d4(a->mUnk_48[slot], 8, delayTimer);
                    }
                    if (a->mUnk_48[slot] != 0) {
                        func_0208f724(a->mUnk_48[slot], 0x100);
                    }
                    if (a->mUnk_48[slot] != 0) {
                        func_0208f75c(a->mUnk_48[slot], 0x5000, 0x1000, -0x800);
                    }
                } else {
                    pairOffset = iconIndex * 2;
                    u8 posY = *(iconSet->mUnk_00 + pairOffset + 1);
                    u8 posX = iconSet->mUnk_00[pairOffset];
                    if (a->mUnk_48[slot] != 0) {
                        func_0208fbcc(a->mUnk_48[slot], posX, posY);
                    }
                    u8 targetY = *(iconSet->mUnk_00 + pairOffset + 1);
                    u8 targetX = iconSet->mUnk_00[pairOffset];
                    if (a->mUnk_48[slot] != 0) {
                        func_0208f600(a->mUnk_48[slot], targetX, targetY);
                    }
                    if (a->mUnk_48[slot] != 0) {
                        func_0208f848(a->mUnk_48[slot], copyParked);
                    }
                    if (a->mUnk_48[slot] != 0 && a->mUnk_48[slot]->mUnk_0cc1 == 1) {
                        a->mUnk_48[slot]->mUnk_0ca0 = 2;
                    }
                }
            }
        }
    }
}

void func_0208eb20(UnkStruct_0208eebc *group, s32 townStatIndex) {
    u8 townKinds[3];
    u8 townCount = 0;
    s32 i;
    s32 parked;
    s32 delayTimer;
    s32 zero;
    u8 kind;
    Unk0208eb20B *iconSet;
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

    Unk0208eb20A setIndex = (Unk0208eb20A) 32;
    iconSet = GetMenuIconSet(setIndex);
    if (iconSet != 0) {
        parked = 0;
        delayTimer = 0;
        zero = 0;
        for (iconIndex = 0; iconIndex < iconSet->mUnk_08; iconIndex++) {
            {
                slot = func_0208eaf4(group);
                if (slot != ~zero) {
                    if (iconSet->mUnk_04[iconIndex] == 32) {
                        kind = 32;
                    } else {
                        kind = townKinds[iconIndex];
                    }
                    func_0208edf8(group, slot, kind, 1, iconSet->mPriority);
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f5ec(group->mUnk_48[slot], 128, 96);
                    }
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f878(group->mUnk_48[slot], parked);
                    }
                    if (group->mUnk_48[slot] != 0) {
                        group->mUnk_48[slot]->mUnk_0c98 = 32;
                    }
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f7e8(group->mUnk_48[slot], kind);
                    }
                    if (group->mUnk_48[slot] != 0) {
                        func_0208fbcc(group->mUnk_48[slot], 128, 96);
                    }
                    targetY = *(iconSet->mUnk_00 + iconIndex * 2 + 1);
                    targetX = iconSet->mUnk_00[iconIndex * 2];
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f600(group->mUnk_48[slot], targetX, targetY);
                    }
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f848(group->mUnk_48[slot], 1);
                    }
                    if (group->mUnk_48[slot] != 0 && group->mUnk_48[slot]->mUnk_0cc1 == 1) {
                        group->mUnk_48[slot]->mUnk_0ca0 = 1;
                    }
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f7d4(group->mUnk_48[slot], 8, delayTimer);
                    }
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f724(group->mUnk_48[slot], 0x100);
                    }
                    if (group->mUnk_48[slot] != 0) {
                        func_0208f75c(group->mUnk_48[slot], 0x5000, 0x1000, -0x800);
                    }
                }
            }
        }
    }
}

s32 func_0208eaf4(UnkStruct_0208eebc *p) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *icon = p->mUnk_48[i];
        if (icon != 0 && icon->mUnk_0ca0 == 0) {
            return i;
        }
    }
    return -1;
}

s32 func_0208eac8(UnkStruct_0208eebc *p, s32 q) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *icon = p->mUnk_48[i];
        if (icon != 0 && q == icon->mKind) {
            return i;
        }
    }
    return -1;
}

u8 func_0208ea70(UnkStruct_0208eebc *a, s32 b, s32 c) {
    u8 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *icon = a->mUnk_48[i];
        if (icon && icon->mUnk_0ca0 == 2 && IsPointInTouchArea(&icon->mUnk_0c24, b, c)) {
            return a->mUnk_48[i]->mKind;
        }
    }
    return 0;
}

s32 func_0208ea0c(UnkStruct_0208eebc *group) {
    s32 finishedState = 0;
    s32 i;
    s32 firstIndex = 0;
    s32 prevState;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208eebc *shiftedGroup = (UnkStruct_0208eebc *) ((u8 *) group + i * 4);
        if (shiftedGroup->mUnk_48[0] != 0 && func_0208f614(shiftedGroup->mUnk_48[0]) == 0) {
            prevState = shiftedGroup->mUnk_48[0]->mUnk_0ca0;
            if (func_0208f0e8(shiftedGroup->mUnk_48[0]) != 0) {
                s32 k;
                for (k = firstIndex; k < 9; k++) {
                    if (prevState == shiftedGroup->mUnk_48[0]->mUnk_0ca0) {
                        break;
                    }
                }
                if (k == 9) {
                    finishedState = prevState;
                }
            }
        }
    }
    if (group->mUnk_6c != 0) {
        group->mUnk_6c--;
    }
    return finishedState;
}

void func_0208e938(UnkStruct_0208eebc *a, signed char b, s32 c, s32 d, signed char e, signed char f, signed char g) {
    s32 chosenIndex;
    s32 i;
    s32 defaultRow;
    s32 delayTimer;
    s32 paletteRow;
    UnkStruct_0208fbf8 *icon;
    if (b != 0) {
        chosenIndex = func_0208eac8(a, b);
    } else {
        chosenIndex = -1;
    }
    defaultRow = 0;
    delayTimer = 0;
    for (i = 0; i < 9; i++) {
        icon = a->mUnk_48[i];
        if (icon != 0) {
            if (i == chosenIndex) {
                if (a->mUnk_44 != 0) {
                    paletteRow = a->mUnk_44->mEntry->mBlock->mStart / (a->mUnk_44->mEntry->mColorCount * 2);
                } else {
                    paletteRow = defaultRow;
                }
                func_0208f6ec(icon, *OFFSET_PTR(s8, &e, 0), paletteRow, *OFFSET_PTR(s8, &f, 0), *OFFSET_PTR(s8, &g, 0));
                if (a->mUnk_48[i]->mUnk_0cc1 == 1) {
                    a->mUnk_48[i]->mUnk_0ca0 = c;
                }
                if (c == 3) {
                    func_0208f7d4(a->mUnk_48[i], 30, 8);
                } else if (c == 7) {
                    func_0208f7d4(a->mUnk_48[i], 9, delayTimer);
                } else {
                    func_0208f7d4(a->mUnk_48[i], 8, 8);
                }
            } else {
                if (icon->mUnk_0cc1 == 1) {
                    icon->mUnk_0ca0 = d;
                }
                func_0208f7d4(a->mUnk_48[i], 8, 1);
            }
        }
    }
}

s32 func_0208e910(UnkStruct_0208eebc *group) {
    s32 i;
    UnkStruct_0208fbf8 *icon;
    for (i = 0; i < 9; i++) {
        icon = group->mUnk_48[i];
        if (icon != 0 && icon->mUnk_0c24.mPressTimer != 0) {
            return 1;
        }
    }
    return 0;
}

BOOL func_0208e8e8(UnkStruct_0208eebc *group) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *icon = group->mUnk_48[i];
        if (icon != 0 && icon->mUnk_0ca0 != 0) {
            return 1;
        }
    }
    return 0;
}

BOOL func_0208e8bc(UnkStruct_0208eebc *group) {
    u8 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208fbf8 *icon = group->mUnk_48[i];
        if (icon != 0 && icon->mUnk_0ca0 == 2) {
            return 1;
        }
    }
    return 0;
}

static inline BOOL IsMenuTitleIconFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void func_0208e818(UnkStruct_0208e818 *icon, const char *path) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, path);
    ReadFileData(&file, icon, 0);
    DC_FlushRange(icon, GetFileDataSize(&file));
    LoadDataFileData(&data, icon, GetFileDataSize(&file));
    SetObjDesc(&icon->mUnk_0e00, FindDataFileEntry(&data, "standObjDesc"), 1, 1);
    SetObjAnim(&icon->mUnk_0e00, 0);
    FreeObjMatrix(&icon->mUnk_0e00);
    RewindObjAnim(&icon->mUnk_0e00);
    SetObjAnimPaused(&icon->mUnk_0e00, 0);
    if (IsMenuTitleIconFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void func_0208e6f4(UnkStruct_0208e818 *icon) {
    s32 x;
    s32 y;

    if (icon->mUnk_0e52 != 0) {
        icon->mUnk_0e52 = icon->mUnk_0e52 - 1;
        return;
    }
    switch (icon->mUnk_0e4c) {
        case 3:
            if (icon->mUnk_0e50 == 0) {
                SetObjPosition(&icon->mUnk_0e00, icon->mUnk_0e54, icon->mUnk_0e56);
                SetObjPriority(&icon->mUnk_0e00, 1);
                icon->mUnk_0e4c = 2;
                return;
            }
            x = ComputeNextTowardTarget((s16) GetObjX(&icon->mUnk_0e00), icon->mUnk_0e54,
                                        *OFFSET_PTR(u16, icon, 0xe50));
            y = ComputeNextTowardTarget((s16) GetObjY(&icon->mUnk_0e00), icon->mUnk_0e56,
                                        *OFFSET_PTR(u16, icon, 0xe50));
            SetObjPosition(&icon->mUnk_0e00, x, y);
            if (y < 192) {
                SetObjParked(&icon->mUnk_0e00, 0);
            }
            icon->mUnk_0e50 = icon->mUnk_0e50 - 1;
            break;
        case 4:
            if (icon->mUnk_0e50 == 0) {
                SetObjPosition(&icon->mUnk_0e00, 24, -32);
                icon->mUnk_0e4c = 0;
                return;
            }
            x = ComputeNextTowardTarget((s16) GetObjX(&icon->mUnk_0e00), 24, *OFFSET_PTR(u16, icon, 0xe50));
            y = ComputeNextTowardTarget((s16) GetObjY(&icon->mUnk_0e00), -32, icon->mUnk_0e50);
            SetObjPosition(&icon->mUnk_0e00, x, y);
            icon->mUnk_0e50 = icon->mUnk_0e50 - 1;
            break;
    }
}

void func_0208e6e0(UnkStruct_0208e818 *icon, s16 targetX, s16 targetY) {
    icon->mUnk_0e54 = targetX;
    icon->mUnk_0e56 = targetY;
}

CursorObjBase::CursorObjBase(u32 a) : TouchObj(a) {
    mUnk_6c = 0;
    mUnk_70 = 0;
    mUnk_72 = 0;
    mUnk_74 = 0;
    mUnk_76 = 0;
    mUnk_78 = 0;
    mUnk_7a = 0;
    mUnk_7b = 0;
    mUnk_7c = 0;
}

CursorObjBase::CursorObjBase(u8 a, s32 b, s32 c, s32 d, s32 e, u32 g) : TouchObj(a, b, c, d, e, g) {
    mUnk_6c = 0;
    mUnk_70 = 0;
    mUnk_72 = 0;
    mUnk_74 = 0;
    mUnk_76 = 0;
    mUnk_78 = 0;
    mUnk_7a = 0;
    mUnk_7b = 0;
    mUnk_7c = 0;
}

CursorObjBase::CursorObjBase(CursorObjBase &a) : TouchObj(a) {
    mUnk_6c = a.mUnk_6c;
    mUnk_70 = a.mUnk_70;
    mUnk_72 = a.mUnk_72;
    mUnk_74 = a.mUnk_74;
    mUnk_76 = a.mUnk_76;
    mUnk_78 = a.mUnk_78;
    mUnk_7a = a.mUnk_7a;
    mUnk_7b = a.mUnk_7b;
    mUnk_7c = a.mUnk_7c;
}

void CursorObjBase::UpdateObj() {
    s16 b;
    s16 c;
    s32 d;
    s32 e;
    TouchObj::UpdateObj();
    if (mUnk_7c == 1) {
        if (mUnk_7a != 0) {
            mUnk_7a--;
            if (mUnk_7a == 0) {
                mUnk_7c = 0;
            }
        } else {
            mUnk_7c = 0;
        }
    } else if (mUnk_7b == 1) {
        b = GetObjX(this);
        c = GetObjY(this);
        if (mUnk_74 != b || mUnk_76 != c) {
            if (mUnk_74 > b) {
                b = b + mUnk_78;
                if (mUnk_74 < b) {
                    b = mUnk_74;
                }
            } else if (mUnk_74 < b) {
                b = b - mUnk_78;
                if (mUnk_74 > b) {
                    b = mUnk_74;
                }
            }
            if (mUnk_76 > c) {
                c = c + mUnk_78;
                if (mUnk_76 < c) {
                    c = mUnk_76;
                }
            } else if (mUnk_76 < c) {
                c = c - mUnk_78;
                if (mUnk_76 > c) {
                    c = mUnk_76;
                }
            }
            SetObjPosition(this, b, c);
            if (mUnk_74 == b && mUnk_76 == c) {
                mUnk_7b = 0;
            }
        } else {
            mUnk_7b = 0;
        }
    }
    if (mUnk_6c != 0) {
        d = GetObjX(this);
        e = GetObjY(this);
        SetObjPosition(mUnk_6c, mUnk_70 + d, mUnk_72 + e);
    }
}

void func_0208e468(CursorObjBase *a, s16 b, s16 c, u8 d, s16 e) {
    a->mUnk_74 = b;
    a->mUnk_76 = c;
    a->mUnk_78 = e;
    a->mUnk_7b = 1;
    if (d != 0) {
        a->mUnk_7a = d;
        a->mUnk_7c = 1;
    } else {
        a->mUnk_7c = 0;
    }
}

void func_0208e458(CursorObjBase *cursor) {
    cursor->mUnk_7b = 0;
    cursor->mUnk_7c = 0;
}

void func_0208e448(CursorObjBase *a, Obj *b, s32 c, s32 d) {
    a->mUnk_6c = b;
    a->mUnk_70 = c;
    a->mUnk_72 = d;
}

ZukanIcon::~ZukanIcon() {
    TouchShadowObj *p = mUnk_04.mUnk_80;
    if (p != 0) {
        delete p;
        mUnk_04.mUnk_80 = 0;
    }
}

void SetZukanIconAnim(ZukanIcon *icon, s32 animId) {
    s32 paletteOffset;
    TouchShadowObj *shadow;
    SetObjAnim(&icon->mUnk_04, animId);
    SetObjAnim(icon->mUnk_04.mUnk_80, animId);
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
    icon->mUnk_04.mUnk_80->mPaletteOffset = paletteOffset;
    shadow = icon->mUnk_04.mUnk_80;
    shadow->mOffsetX = 2;
    shadow->mOffsetY = 2;
}

void func_0208e334(ZukanIcon *icon, s32 parked) {
    SetTouchObjParked(&icon->mUnk_04, parked);
    SetObjParked(icon->mUnk_04.mUnk_80, parked);
}

void func_0208e2fc(ZukanIcon *icon, s32 x, s32 y) {
    TouchShadowObj *shadow;
    SetObjPosition(&icon->mUnk_04, x, y);
    GetObjAnim(icon->mUnk_04.mUnk_80);
    SetObjPosition(icon->mUnk_04.mUnk_80, x + 2, y + 2);
    shadow = icon->mUnk_04.mUnk_80;
    shadow->mOffsetX = 2;
    shadow->mOffsetY = 2;
}

void SetZukanIconPriority(ZukanIcon *icon, u8 priority) {
    SetObjPriority(&icon->mUnk_04, priority);
    if (icon->mUnk_04.mUnk_6c != 0) {
        SetObjPriority(icon->mUnk_04.mUnk_6c, priority);
    }
    if (icon->mUnk_04.mUnk_80 != 0) {
        if (priority == 3) {
            SetObjPriority(icon->mUnk_04.mUnk_80, priority);
        } else {
            SetObjPriority(icon->mUnk_04.mUnk_80, priority + 1);
        }
    }
}

void func_0208e2a8(ZukanIcon *icon, u8 *desc, s32 paletteCount) {
    SetObjDesc(&icon->mUnk_04, desc, paletteCount, 1);
    func_0208e238(icon);
    SetZukanIconPriority(icon, 1);
}

void func_0208e238(ZukanIcon *icon) {
    s32 y;
    s32 x;
    TouchShadowObj *shadow;
    if (icon->mUnk_04.mUnk_80 == 0) {
        shadow = new TouchShadowObj(icon->mUnk_04);
        icon->mUnk_04.mUnk_80 = shadow;
        y = GetObjY(&icon->mUnk_04);
        x = GetObjX(&icon->mUnk_04);
        SetObjPosition(icon->mUnk_04.mUnk_80, x + 2, y + 2);
        SetObjPriority(icon->mUnk_04.mUnk_80, 2);
    }
}

void func_0208e1d4(ZukanIcon *icon, s32 targetOffsetX, s32 targetOffsetY, s32 pushFrameCount,
                   signed char returnFrameCount) {
    signed char paletteOffset;
    switch (GetObjAnim(&icon->mUnk_04)) {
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
    StartTouchObjPress(&icon->mUnk_04, targetOffsetX, targetOffsetY, pushFrameCount, returnFrameCount, paletteOffset);
}

inline CursorObjBase::~CursorObjBase() {}

WhitePaletteCursorObj::~WhitePaletteCursorObj() {
    TouchShadowObj *shadow = mCursorObj.mUnk_80;
    if (shadow != 0) {
        delete shadow;
        mCursorObj.mUnk_80 = 0;
    }
}

void SetCursorObjAnim(CursorObjBase *cursor, s32 animId) {
    SetObjAnim(cursor, animId);
    if (cursor->mUnk_80 != 0) {
        SetObjAnim(cursor->mUnk_80, animId + 1);
    }
}

void func_0208e140(CursorObjBase *p, s32 q, s32 r) {
    SetObjPosition(p, q, r);
    if (p->mUnk_80 != 0) {
        SetObjPosition(p->mUnk_80, q + 2, r + 2);
    }
}

static inline BOOL IsSubTextureObjFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void SetCursorObjPriority(CursorObjBase *cursor, u32 priority, s32 offsetShadowPriority) {
    SetObjPriority(cursor, priority);
    if (cursor->mUnk_80 != 0) {
        if (offsetShadowPriority == 0 || priority == 3) {
            SetObjPriority(cursor->mUnk_80, priority);
        } else {
            SetObjPriority(cursor->mUnk_80, priority + 1);
        }
    }
}

void func_0208e074(CursorObjBase *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY, s32 paletteCount, u8 upload,
                   u8 hasShadow) {
    s32 i;
    func_0208e040(cursor, desc, shadowOffsetX, shadowOffsetY, paletteCount, upload, hasShadow);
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

void func_0208e040(CursorObjBase *cursor, u8 *desc, s32 shadowOffsetX, s32 shadowOffsetY, s32 paletteCount, u8 upload,
                   u8 hasShadow) {
    SetObjDesc(cursor, desc, paletteCount, upload);
    SetObjReverseParts(cursor, 1);
    if (hasShadow != 0) {
        func_0208df64(cursor, shadowOffsetX, shadowOffsetY, -1);
    }
}

void func_0208e020(CursorObjBase *a, s32 b) {
    SetTouchObjParked(a, b);
    if (a->mUnk_80 != 0) {
        SetObjParked(a->mUnk_80, b);
    }
}

void func_0208df64(CursorObjBase *cursor, s32 shadowOffsetX, s32 shadowOffsetY, s32 animId) {
    s32 y;
    s32 x;
    TouchShadowObj *newShadow;
    TouchShadowObj *shadow;
    if (cursor->mUnk_80 == 0) {
        newShadow = new TouchShadowObj(*cursor);
        cursor->mUnk_80 = newShadow;
        y = GetObjY(cursor);
        x = GetObjX(cursor);
        SetObjPosition(cursor->mUnk_80, x + 2, y + 2);
        SetObjPriority(cursor->mUnk_80, 1);
        if (animId == -1) {
            SetObjAnim(cursor->mUnk_80, GetObjAnim(cursor) + 1);
        } else {
            SetObjAnim(cursor->mUnk_80, animId);
        }
        shadow = cursor->mUnk_80;
        shadow->mOffsetX = shadowOffsetX;
        shadow->mOffsetY = shadowOffsetY;
        cursor->mUnk_80->mPaletteOffset = 0;
    }
}

void func_0208df44(CursorObjBase *cursor, s32 targetOffsetX, s32 targetOffsetY, signed char paletteOffset,
                   signed char restorePaletteOffset, u8 holdsPress) {
    StartTouchObjPressEx(cursor, targetOffsetX, targetOffsetY, 10, 5, paletteOffset, restorePaletteOffset, holdsPress);
}

void func_0208df3c(CursorObjBase *cursor, u8 holdsPress) {
    SetTouchObjPressHold(cursor, holdsPress);
}

void func_0208df34(CursorObjBase *cursor, s32 paletteOffset) {
    cursor->mPaletteOffset = paletteOffset;
}

void ClearCursorObjRestorePaletteOffset(CursorObjBase *cursor) {
    ClearTouchObjRestorePaletteOffset(cursor);
}

void func_0208dea0(SubTextureObj *obj, const char *path, const char *entryName, s32 paletteCount) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    obj->mUnk_54 = 1;
    InitAndOpenFile(&file, path);
    if (GetFileDataSize(&file) <= obj->mUnk_58) {
        ReadFileData(&file, obj->mUnk_4c, 0);
        DC_FlushRange(obj->mUnk_4c, GetFileDataSize(&file));
        LoadDataFileData(&data, obj->mUnk_4c, GetFileDataSize(&file));
        obj->mUnk_50 = FindDataFileEntry(&data, entryName);
    }
    SetObjDesc(obj, obj->mUnk_50, paletteCount, 1);
    if (IsSubTextureObjFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void func_0208de18(SubTextureObj *obj, const char *path, s32 paletteCount) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    obj->mUnk_54 = 1;
    InitAndOpenFile(&file, path);
    if (GetFileDataSize(&file) <= obj->mUnk_58) {
        ReadFileData(&file, obj->mUnk_4c, 0);
        DC_FlushRange(obj->mUnk_4c, GetFileDataSize(&file));
        LoadDataFileData(&data, obj->mUnk_4c, GetFileDataSize(&file));
        obj->mUnk_50 = GetDataFileEntry(&data, 0);
    }
    SetObjDesc(obj, obj->mUnk_50, paletteCount, 1);
    if (IsSubTextureObjFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

void func_0208de00(SubTextureObj *obj, s32 paletteCount) {
    obj->mUnk_54 = 1;
    SetObjDesc(obj, obj->mUnk_50, paletteCount, 1);
}

void SubTextureObj::AnimateObj() {
    if (IsObjParked(this) == 0) {
        AdvanceObjAnim(this);
    }
}

void func_0208ddd4(SubTextureObj *obj) {
    FreeObjCharsVram(obj);
    FreeObjPaletteVram(obj);
    obj->mUnk_54 = 0;
}

static inline u32 GetScrollBarBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsScrollBarFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void func_0208dc20(ScrollBarBase *scrollBar, s32 touchX, s32 touchY) {
    s32 input;
    s32 draggedScroll;
    if (scrollBar->mUnk_19 != 0) {
        if (scrollBar->mUnk_18 != 0) {
            if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
                scrollBar->mUnk_18 = 0;
            }
            scrollBar->func_v2(0, touchY);
        } else {
            input = scrollBar->func_v4(touchX, touchY);
            switch (input) {
                case 0:
                    scrollBar->mUnk_18 = 1;
                    scrollBar->func_v2(input, touchY);
                    break;
                case 1:
                    if (func_0208dba8(scrollBar, 1) != 0) {
                        scrollBar->func_v2(input, touchY);
                        scrollBar->mUnk_04.Play(34);
                    }
                    break;
                case 2:
                    if (func_0208dbd4(scrollBar, 1) != 0) {
                        scrollBar->func_v2(input, touchY);
                        scrollBar->mUnk_04.Play(34);
                    }
                    break;
                case 3:
                    if (func_0208dba8(scrollBar, scrollBar->mUnk_16) != 0) {
                        scrollBar->func_v2(input, touchY);
                        scrollBar->mUnk_04.Play(34);
                    }
                    break;
                case 4:
                    if (func_0208dbd4(scrollBar, scrollBar->mUnk_16) != 0) {
                        scrollBar->func_v2(input, touchY);
                        scrollBar->mUnk_04.Play(34);
                    }
                    break;
            }
            draggedScroll = scrollBar->func_v5(touchX, touchY);
            if (draggedScroll != -1) {
                if (scrollBar->mUnk_17 == 0) {
                    if (draggedScroll > scrollBar->mUnk_15) {
                        func_0208dbd4(scrollBar, 1);
                        scrollBar->mUnk_04.Play(37);
                        scrollBar->mUnk_17 = 2;
                    } else if (draggedScroll < scrollBar->mUnk_15) {
                        func_0208dba8(scrollBar, 1);
                        scrollBar->mUnk_04.Play(37);
                        scrollBar->mUnk_17 = 1;
                    }
                } else if (scrollBar->mUnk_17 == 2) {
                    if (draggedScroll > scrollBar->mUnk_15) {
                        func_0208dbd4(scrollBar, 1);
                        scrollBar->mUnk_04.Play(37);
                    }
                } else if (scrollBar->mUnk_17 == 1) {
                    if (draggedScroll < scrollBar->mUnk_15) {
                        func_0208dba8(scrollBar, 1);
                        scrollBar->mUnk_04.Play(37);
                    }
                }
            }
        }
        if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
            scrollBar->mUnk_17 = 0;
        }
    }
}

void func_0208dc04(ScrollBarBase *scrollBar, u8 scrollMax, u8 scroll) {
    scrollBar->mUnk_14 = scrollMax;
    scrollBar->mUnk_15 = scroll;
    scrollBar->func_v3();
    scrollBar->func_v1(0);
}

s32 func_0208dbd4(ScrollBarBase *scrollBar, s32 rows) {
    if (scrollBar->mUnk_15 < scrollBar->mUnk_14) {
        scrollBar->mUnk_15 = scrollBar->mUnk_15 + rows;
        if (scrollBar->mUnk_15 > scrollBar->mUnk_14) {
            scrollBar->mUnk_15 = scrollBar->mUnk_14;
        }
        scrollBar->func_v3();
        return 1;
    }
    return 0;
}

s32 func_0208dba8(ScrollBarBase *scrollBar, s32 rows) {
    if (scrollBar->mUnk_15 > 0) {
        scrollBar->mUnk_15 = scrollBar->mUnk_15 - rows;
        if (scrollBar->mUnk_15 < 0) {
            scrollBar->mUnk_15 = 0;
        }
        scrollBar->func_v3();
        return 1;
    }
    return 0;
}

u8 func_0208db44(ScrollBarBase *scrollBar, u32 touchY, s32 top, s32 bottom) {
    s32 scrollMax;
    s32 scroll;
    if (touchY <= top) {
        return 0;
    }
    if (touchY >= bottom) {
        return scrollBar->mUnk_14;
    }
    scrollMax = scrollBar->mUnk_14;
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

void func_0208daf4(ScrollBarBase::ArrowObj *arrow, s32 animId, s32 targetOffsetX, s32 targetOffsetY) {
    SetObjAnim(arrow, animId);
    StartTouchObjPress(arrow, targetOffsetX, targetOffsetY, 10, 5, 0);
}

ScrollBarCtrl::ScrollBarCtrl(s32 a) : ScrollBarBase(a) {
    s32 i;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_30 = 236;
    for (i = 0; i < 3; i++) {
        mUnk_24[i] = 0;
    }
}

ScrollBarCtrl::~ScrollBarCtrl() {
    s32 i;
    for (i = 2; i >= 0; i--) {
        if (mUnk_24[i] != 0) {
            delete mUnk_24[i];
        }
    }
    if (mUnk_1c != 0) {
        FreeBlock(mUnk_1c);
    }
}

void ScrollBarCtrl::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
                SetScrollArrowRestAnim(mUnk_24[0], 4);
            } else {
                mUnk_15 = func_0208db44(this, b, 73, 150);
                if (mUnk_14 != 0) {
                    if ((u32) b < 73) {
                        SetObjPosition(mUnk_24[0], mUnk_30, 73);
                    } else if ((u32) b > 150) {
                        SetObjPosition(mUnk_24[0], mUnk_30, 150);
                    } else {
                        SetObjPosition(mUnk_24[0], mUnk_30, b);
                    }
                }
                SetScrollArrowRestAnim(mUnk_24[0], 5);
            }
            break;
        case 1:
            func_0208daf4(mUnk_24[1], 1, 0, 0);
            break;
        case 2:
            func_0208daf4(mUnk_24[2], 3, 0, 0);
            break;
    }
}

void ScrollBarCtrl::func_v0() {
    DataFile c;
    CompressibleFile d;
    ScrollBarBase::ArrowObj *p;
    ClearDataFile(&c);
    InitFile(&d);
    if (mUnk_1c == 0) {
        OpenCompressibleFile(&d, "menu/icon_record3.dat");
        mUnk_1c = AllocBlock(GetScrollBarBufferSize(&d, 1));
        ReadFileData(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, GetFileDataSize(&d));
        LoadDataFileData(&c, mUnk_1c, GetFileDataSize(&d));
        mUnk_20 = FindDataFileEntry(&c, "standObjDesc");
    }
    if (mUnk_24[0] == 0) {
        p = new ScrollBarBase::ArrowObj(0);
        mUnk_24[0] = p;
        SetObjDesc(mUnk_24[0], mUnk_20, 3, 1);
        SetScrollArrowRestAnim(mUnk_24[0], 4);
        SetObjPosition(mUnk_24[0], mUnk_30, 73);
        SetTouchObjArea(mUnk_24[0], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
        mUnk_24[0]->mTouchEnabled = 1;
        SetTouchObjParked(mUnk_24[0], 1);
        SetObjPriority(mUnk_24[0], 0);
    }
    if (mUnk_24[1] == 0) {
        p = new ScrollBarBase::ArrowObj(*mUnk_24[0]);
        mUnk_24[1] = p;
        SetScrollArrowRestAnim(mUnk_24[1], 0);
        SetObjPosition(mUnk_24[1], mUnk_30, 53);
        SetTouchObjArea(mUnk_24[1], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (mUnk_24[2] == 0) {
        p = new ScrollBarBase::ArrowObj(*mUnk_24[0]);
        mUnk_24[2] = p;
        SetScrollArrowRestAnim(mUnk_24[2], 2);
        SetObjPosition(mUnk_24[2], mUnk_30, 171);
        SetTouchObjArea(mUnk_24[2], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (IsScrollBarFileOpen(&d)) {
        FS_CloseFile(&d);
    }
}

void ScrollBarCtrl::func_v1(s32 a) {
    SetTouchObjParked(mUnk_24[0], a);
    SetTouchObjParked(mUnk_24[1], a);
    SetTouchObjParked(mUnk_24[2], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void ScrollBarCtrl::func_v3() {
    SetObjPosition(mUnk_24[0], mUnk_30, mUnk_15 * 77 / mUnk_14 + 73);
}

s32 ScrollBarCtrl::func_v4(s32 a, s32 b) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        if (IsPointInTouchArea(mUnk_24[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (IsPointInTouchArea(mUnk_24[i], a, b) != 0) {
                mUnk_1a = 1;
                return i;
            }
        }
        mUnk_1a = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mUnk_1a = 0;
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

s32 ScrollBarCtrl::func_v5(u32 b, u32 c) {
    if ((mUnk_1b == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        if (c >= 65 && c <= 158 && b >= mUnk_30 - 12 && b <= mUnk_30 + 12) {
            mUnk_1b = 1;
            return func_0208db44(this, c, 65, 158);
        }
        mUnk_1b = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

DictionaryScrollBarCtrl::DictionaryScrollBarCtrl(s32 a) : ScrollBarBase(a) {
    s32 i;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_30 = 236;
    for (i = 0; i < 3; i++) {
        mUnk_24[i] = 0;
    }
}

DictionaryScrollBarCtrl::~DictionaryScrollBarCtrl() {
    s32 i;
    for (i = 2; i >= 0; i--) {
        if (mUnk_24[i] != 0) {
            delete mUnk_24[i];
        }
    }
    if (mUnk_1c != 0) {
        FreeBlock(mUnk_1c);
    }
}

void DictionaryScrollBarCtrl::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            mUnk_15 = func_0208db44(this, b, 65, 152);
            if (mUnk_14 != 0) {
                if ((u32) b < 65) {
                    SetObjPosition(mUnk_24[0], mUnk_30, 65);
                } else if ((u32) b > 152) {
                    SetObjPosition(mUnk_24[0], mUnk_30, 152);
                } else {
                    SetObjPosition(mUnk_24[0], mUnk_30, b);
                }
            }
            break;
        case 1:
            func_0208daf4(mUnk_24[1], 3, 0, -2);
            break;
        case 2:
            func_0208daf4(mUnk_24[2], 4, 0, 2);
            break;
    }
}

void DictionaryScrollBarCtrl::func_v0() {
    DataFile c;
    CompressibleFile d;
    ScrollBarBase::ArrowObj *p;
    ClearDataFile(&c);
    InitFile(&d);
    if (mUnk_1c == 0) {
        OpenCompressibleFile(&d, "mainmenu/icon_rangerdict3.dat");
        mUnk_1c = AllocBlock(GetDictionaryScrollBarBufferSize(&d, 1));
        ReadFileData(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, GetFileDataSize(&d));
        LoadDataFileData(&c, mUnk_1c, GetFileDataSize(&d));
        mUnk_20 = FindDataFileEntry(&c, "standObjDesc");
    }
    if (mUnk_24[0] == 0) {
        p = new ScrollBarBase::ArrowObj(0);
        mUnk_24[0] = p;
        SetObjDesc(mUnk_24[0], mUnk_20, 2, 1);
        SetScrollArrowRestAnim(mUnk_24[0], 0);
        SetObjPosition(mUnk_24[0], mUnk_30, 65);
        SetTouchObjArea(mUnk_24[0], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
        mUnk_24[0]->mTouchEnabled = 1;
        SetTouchObjParked(mUnk_24[0], 1);
        SetObjPriority(mUnk_24[0], 0);
    }
    if (mUnk_24[1] == 0) {
        p = new ScrollBarBase::ArrowObj(*mUnk_24[0]);
        mUnk_24[1] = p;
        SetScrollArrowRestAnim(mUnk_24[1], 1);
        SetObjPosition(mUnk_24[1], mUnk_30, 46);
        SetTouchObjArea(mUnk_24[1], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (mUnk_24[2] == 0) {
        p = new ScrollBarBase::ArrowObj(*mUnk_24[0]);
        mUnk_24[2] = p;
        SetScrollArrowRestAnim(mUnk_24[2], 2);
        SetObjPosition(mUnk_24[2], mUnk_30, 171);
        SetTouchObjArea(mUnk_24[2], TOUCH_AREA_AT_OBJ, -12, -8, 12, 8);
    }
    if (IsDictionaryScrollBarFileOpen(&d)) {
        FS_CloseFile(&d);
    }
}

void DictionaryScrollBarCtrl::func_v1(s32 a) {
    SetTouchObjParked(mUnk_24[0], a);
    SetTouchObjParked(mUnk_24[1], a);
    SetTouchObjParked(mUnk_24[2], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void DictionaryScrollBarCtrl::func_v3() {
    SetObjPosition(mUnk_24[0], mUnk_30, mUnk_15 * 87 / mUnk_14 + 65);
}

s32 DictionaryScrollBarCtrl::func_v4(s32 a, s32 b) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        if (IsPointInTouchArea(mUnk_24[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (IsPointInTouchArea(mUnk_24[i], a, b) != 0) {
                mUnk_1a = 1;
                return i;
            }
        }
        mUnk_1a = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mUnk_1a = 0;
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

s32 DictionaryScrollBarCtrl::func_v5(u32 a, u32 b) {
    if ((mUnk_1b == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        if (b >= 57 && b <= 160 && a >= mUnk_30 - 12 && a <= mUnk_30 + 12) {
            mUnk_1b = 1;
            return func_0208db44(this, b, 57, 160);
        }
        mUnk_1b = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

MenuCompeTimer::MenuCompeTimer() : mUnk_04(0xf80) {
    s32 i;
    mUnk_3c = 0;
    mShowMode = -1;
    mUnk_61 = 0;
    mUnk_62 = 0;
    mUnk_64 = 0;
    for (i = 0; i < 7; i++) {
        mUnk_44[i] = 0;
    }
}

MenuCompeTimer::~MenuCompeTimer() {
    func_0208cd44(this);
    if (mUnk_3c != 0) {
        FreeBlock(mUnk_3c);
    }
}

void func_0208cf98(MenuCompeTimer *a, s32 b) {
    s32 c;
    s32 d;
    s32 e;
    Obj *p = a->mUnk_44[0];
    if (p != 0) {
        c = b % 60;
        d = c * 100 / 60;
        b = b - c;
        e = b % 3600 / 60;
        SetObjAnim(p, b / 3600);
        SetObjAnim(a->mUnk_44[1], 11);
        SetObjAnim(a->mUnk_44[2], e / 10);
        SetObjAnim(a->mUnk_44[3], e % 10);
        SetObjAnim(a->mUnk_44[4], 10);
        SetObjAnim(a->mUnk_44[5], d / 10);
        SetObjAnim(a->mUnk_44[6], d % 10);
    }
}

void MenuCompeTimer::func_v2() {
    if (mUnk_44[0] != 0) {
        func_0208cf98(this, gModeMgr->GetCompeTimer(0));
        switch (mUnk_61) {
            case 0:
                mUnk_64 = 0;
                mUnk_62 = mUnk_64;
                break;
            case 1:
                if (mUnk_64 > 0) {
                    mUnk_64 = mUnk_64 - 3;
                    mUnk_62 = mUnk_62 - 3;
                } else {
                    mUnk_64 = 0;
                    mUnk_62 = 0;
                    mUnk_61 = 0;
                }
                break;
            case 2:
                break;
            case 3:
                if (mUnk_64 < 30) {
                    mUnk_64 = mUnk_64 + 3;
                    mUnk_62 = mUnk_62 + 3;
                } else {
                    mUnk_64 = 30;
                    mUnk_62 = 30;
                    mUnk_61 = 2;
                }
                break;
        }
        func_0208cd18(this);
    }
}

void func_0208ce24(MenuCompeTimer *timer) {
    HSN::HeapExpBase *heaps[3];
    DataFile data;
    CompressibleFile file;
    heaps[1] = &timer->mUnk_04;
    heaps[0] = ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[1]);
    if (timer->mUnk_3c == 0) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "menu/icon_capcompe.dat");
        timer->mUnk_3c = AllocBlock(GetDictionaryScrollBarBufferSize(&file, 1));
        ReadFileData(&file, timer->mUnk_3c, 0);
        DC_FlushRange(timer->mUnk_3c, GetFileDataSize(&file));
        LoadDataFileData(&data, timer->mUnk_3c, GetFileDataSize(&file));
        timer->mUnk_40 = FindDataFileEntry(&data, "standObjDesc");
        if (IsDictionaryScrollBarFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
    heaps[2] = heaps[0];
    ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[2]);
}

void func_0208cd80(MenuCompeTimer *timer, s32 showMode) {
    HSN::HeapExpBase *heaps[3];
    s32 i;
    timer->mShowMode = showMode;
    heaps[1] = &timer->mUnk_04;
    heaps[0] = ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[1]);
    if (timer->mUnk_44[0] == 0) {
        timer->mUnk_44[0] = new Obj(0);
        SetObjDesc(timer->mUnk_44[0], timer->mUnk_40, 1, 1);
        SetObjPriority(timer->mUnk_44[0], 2);
        SetObjParked(timer->mUnk_44[0], 0);
        for (i = 1; i < 7; i++) {
            timer->mUnk_44[i] = new Obj(*timer->mUnk_44[0]);
        }
    }
    func_0208cf98(timer, gModeMgr->GetCompeTimer(0));
    func_0208cd18(timer);
    heaps[2] = heaps[0];
    ExchangeWord(&gHeapMgr->mCurrentHeap, &heaps[2]);
}

void func_0208cd44(MenuCompeTimer *timer) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (timer->mUnk_44[i] != 0) {
            SetObjParked(timer->mUnk_44[i], 1);
            delete timer->mUnk_44[i];
            timer->mUnk_44[i] = 0;
        }
    }
    timer->mShowMode = -1;
}

void func_0208cd18(MenuCompeTimer *timer) {
    s32 i;
    for (i = 0; i < 7; i++) {
        SetObjPosition(timer->mUnk_44[i], timer->mUnk_62 + (i * 16 + 140), timer->mUnk_64 + 164);
    }
}

void ClearMenuParams(Unk020737c8D *params) {
    params->mMapId = 0;
    params->mUnk_04 = 0;
    params->mUnk_06 = 0;
    params->mUnk_08 = 0;
    params->mUnk_0a = 0;
    params->mEntryNo = 0;
    params->mSpecies = 0;
    params->mCaptureSpeciesNo = 0;
    params->mCaptureCharacterId = 0;
    params->mTrialIndex = 0;
    params->mUnk_1e = 0;
    params->mUnk_1f = 0;
    params->mDetailsHidden = 0;
    params->mPokeIconOnly = 0;
    params->mCloseRequested = 0;
}

void FadeOutMenuScreens(MenuBase *menu, int fadeMain, int fadeSub, int frames, int skipsFadeOut) {
    menu->mUnk_0014.mUnk_1e = fadeMain;
    menu->mUnk_0014.mUnk_1f = fadeSub;
    menu->mSkipsFadeOut = skipsFadeOut;
    menu->mFadeFrameCount = frames;
    if (menu->mSkipsFadeOut == 0) {
        if (menu->mUnk_0014.mUnk_1e != 0) {
            StartMainFadeToBlack(menu, frames);
        }
        if (menu->mUnk_0014.mUnk_1f != 0) {
            StartSubFadeToBlack(menu, frames);
        }
    }
}

void func_0208cc78(MenuBase *menu, int frames) {
    if (menu->mUnk_0014.mUnk_1e != 0) {
        FadeInMainScreen(menu, frames);
    }
    if (menu->mUnk_0014.mUnk_1f != 0) {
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

void func_0208c9d4(MenuBase *menu, s32 moveKind) {
    s32 memberCount = gGameData->mParties[0].mMemberCount;
    s32 i;
    u16 prevIndex;
    Party *party;
    switch (moveKind) {
        case 0:
            menu->mUnk_0040 = 0;
            for (i = 0; i < memberCount; i++) {
                if (gGameData->mParties[0].mMembers[menu->mUnk_0040].mKind == 1) {
                    return;
                }
                prevIndex = *(const u16 *) &menu->mUnk_0040;
                menu->mUnk_0040 = prevIndex + 1;
                if (menu->mUnk_0040 > memberCount) {
                    menu->mUnk_0040 = 0;
                }
            }

            break;

        case 1:
            menu->mUnk_0040 = menu->mUnk_0040 + 1;
            if (menu->mUnk_0040 >= memberCount) {
                menu->mUnk_0040 = 0;
            }
            for (i = 0; i < memberCount; i++) {
                party = &gGameData->mParties[0];
                if (party->mMembers[menu->mUnk_0040].mKind == 1) {
                    return;
                }
                ++menu->mUnk_0040;
                if (menu->mUnk_0040 >= memberCount) {
                    menu->mUnk_0040 = 0;
                }
            }

            break;

        case 2:
            switch (*(const u16 *) &menu->mUnk_0040) {
                default:
                    menu->mUnk_0040 = menu->mUnk_0040 - 1;
                    break;

                case 0:
                    menu->mUnk_0040 = (u8) (memberCount - 1);
                    break;
            }

            for (i = 0; i < memberCount; i++) {
                u16 memberIndex = menu->mUnk_0040;
                if (gGameData->mParties[0].mMembers[memberIndex].mKind == 1) {
                    return;
                }
                if (memberIndex != 0) {
                    menu->mUnk_0040 -= 1;
                } else {
                    menu->mUnk_0040 = (u8) (memberCount - 1);
                }
            }

            break;
    }
}

MenuMiniMapFirst::MenuMiniMapFirst(const Unk020737c8D &a)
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
    func_0208ea0c(&mMenuIcons);
    if (mCloseRequested == 0) {
        r = GetMiniMapFirstIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        switch (r) {
            case 14:
                mChoice = 0;
                mUnk_0004.Play(36);
                func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mChoice = 1;
                mUnk_0004.Play(37);
                func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    }
    return 1;
}

void MenuMiniMapFirst::StartMenuClose() {
    mUnk_0014.mUnk_1f = 1;
    mCloseRequested = 1;
}

s32 MenuMiniMapFirst::IsMenuCloseDone() {
    return mCloseRequested;
}

s32 MenuMiniMapFirst::GetMenuPick(s32 a, s32 b) {
    u8 r = func_0208ea70(&mMenuIcons, a, b);
    if (r == 0) {
        return -1;
    }
    return r;
}

s32 GetMiniMapFirstIconInput(MenuMiniMapFirst *menu, s32 x, s32 y) {
    if (func_0208e8bc(&menu->mMenuIcons) != 0) {
        u8 icon;
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = func_0208ea70(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (menu->mMenuIcons.mUnk_6c == 0) {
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

void MenuMiniMapFirst::OpenMenuIconSet(s32 a) {
    if (a == 15) {
        func_0208ee58(&mMenuIcons, a, 128, 96, 30, 0);
    } else {
        func_0208ee58(&mMenuIcons, a, 128, 96, 0, 0);
    }
    mChoice = -1;
}

MenuMiniMapBase::MenuMiniMapBase(const Unk020737c8D &a)
    : MenuBase(a), mUnk_57a8(0), mRadarMesFile(0), mRadarFile(0), mRadarGridFile(0), mUnk_57b8(0), mRadarMesBg(0),
      mRadarBg(0), mRadarGridBg(0), mMenuIcons(0, 4), mChoice(-1), mPendingChoice(-1), mShownPokemonCount(0),
      mShownPokemonLimit(0), mState(0), mFirstDrawPending(1) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_radarmes.dat");
    mRadarMesFile = AllocBlock(GetMiniMapBaseBufferSize(&d, 1));
    ReadFileData(&d, mRadarMesFile, 0);
    DC_FlushRange(mRadarMesFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mRadarMesFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_radarmesDesc");
    SetBgScreenEntryCount(&mRadarMesBg, 0x400);
    SetBgScreenMap(&mRadarMesBg, mRadarMesScreenMap);
    InitBg(&mRadarMesBg, 4, 0x4000, 32, 0x400);
    SetupBg(&mRadarMesBg, e, 4, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_radar.dat");
    mRadarFile = AllocBlock(GetMiniMapBaseBufferSize(&d, 1));
    ReadFileData(&d, mRadarFile, 0);
    DC_FlushRange(mRadarFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mRadarFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_radarDesc");
    SetBgScreenEntryCount(&mRadarBg, 0x800);
    SetBgScreenMap(&mRadarBg, mRadarScreenMap);
    InitBg(&mRadarBg, 5, 0x3000, 0x60, 0x800);
    SetupBg(&mRadarBg, e, 5, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_radar1x1.dat");
    u32 f = GetFileDataSize(&d);
    OpenCompressibleFile(&d, "menubg/menu_radar2x2.dat");
    if (f < GetFileDataSize(&d)) {
        f = GetFileDataSize(&d);
    }
    mRadarGridFile = AllocBlock(((f >> 2) + 1) << 2);
    ReadFileData(&d, mRadarGridFile, 0);
    DC_FlushRange(mRadarGridFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mRadarGridFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_radar2x2Desc");
    SetBgScreenEntryCount(&mRadarGridBg, 0x400);
    SetBgScreenMap(&mRadarGridBg, mRadarGridScreenMap);
    InitBg(&mRadarGridBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mRadarGridBg, e, 6, 0, 0);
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
    if (mUnk_0014.mReturnMenuId == 29) {
        mState = 1;
    }
    UpdateMiniMap(this);
    CloseLineScrollSplit(gLineScrollMgr, 16);
    func_0208cc78(this, 10);
    if (IsMiniMapBaseFileOpen(&d)) {
        FS_CloseFile(&d);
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
        MessageWindow *p = mMessageWindow;
        if (p != 0) {
            p->~MessageWindow();
            ::operator delete(p);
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
    s32 r;
    func_0208ea0c(&mMenuIcons);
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
                r = GetMiniMapIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (r) {
                    case 14:
                        mChoice = 0;
                        mUnk_0004.Play(36);
                        func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mChoice = 1;
                        mUnk_0004.Play(37);
                        func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                }
                break;
            case 1:
                if (func_0208e8e8(&mMenuIcons) == 0) {
                    mState = 2;
                    OpenMenuIconSet(29);
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                        MessageWindow *p = mMessageWindow;
                        if (p != 0) {
                            p->~MessageWindow();
                            ::operator delete(p);
                        }
                    }
                }
                break;
            case 2:
                if (IsMenuChoiceOpen() != 0) {
                    r = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    if (r != -1) {
                        if (r == 32) {
                            mChoice = 1;
                            mUnk_0004.Play(30);
                            func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                            mPendingChoice = 1;
                            mState = 5;
                        } else {
                            switch (r) {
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
                            mUnk_0004.Play(36);
                            func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                            mState = 5;
                        }
                    }
                }
                break;
            case 5:
                if (func_0208e8e8(&mMenuIcons) == 0) {
                    if (IsHpGaugeParked(&data_020f4724->mUnk_0b4) != 0) {
                        func_020707e8(data_020f4724);
                    }
                    mChoice = mPendingChoice;
                    mState = 0;
                }
                break;
            case 6:
                if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                    MessageWindow *p = mMessageWindow;
                    if (p != 0) {
                        p->~MessageWindow();
                        ::operator delete(p);
                    }
                }
                if (func_0208e8e8(&mMenuIcons) == 0) {
                    if (IsHpGaugeParked(&data_020f4724->mUnk_0b4) != 0) {
                        func_020707e8(data_020f4724);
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
    mUnk_0014.mUnk_08 = 24;
    mUnk_0014.mUnk_0a = -32;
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

s32 MenuMiniMapBase::GetMenuPick(s32 a, s32 b) {
    u8 r;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        r = func_0208ea70(&mMenuIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (gMenuKeysEnabled == 1 && mMenuIcons.mUnk_6c == 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
            return 32;
        }
    }
    return -1;
}

s32 GetMiniMapIconInput(MenuMiniMapBase *menu, s32 x, s32 y) {
    if (func_0208e8bc(&menu->mMenuIcons) != 0) {
        s32 icon;
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = menu->GetMenuPick(x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mMenuIcons.mUnk_6c == 0) {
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

void MenuMiniMapBase::OpenMenuIconSet(s32 a) {
    if (a == 29) {
        func_020707c8(data_020f4724);
        func_0208eb20(&mMenuIcons, gMapMgr->mMapParams[mUnk_0014.mMapId].mStatIndex);
        mState = 2;
        mChoice = -1;
    } else if (a == 15) {
        func_0208ee58(&mMenuIcons, a, 128, 96, 30, 0);
        mState = 0;
        mChoice = -1;
    } else {
        func_0208ee58(&mMenuIcons, a, 128, 96, 0, 0);
        mState = 0;
        mChoice = -1;
    }
}

MenuMiniMapNormal::MenuMiniMapNormal(const Unk020737c8D &a)
    : MenuMiniMapBase(a), mRadarIconFile(0), mRadarIconObj(0), mRadarAnimPlaying(0) {
    mShownPokemonCount = CountMenuPartyExceptPartner(this);
    mShownPokemonLimit = GetMenuLimitExceptPartner(this);
    func_02070798(data_020f4724, 1);
    func_020707e8(data_020f4724);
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
    const char *v;
    const char *v2;
    MapParams *rec;
    u16 *w;
    u16 *x;
    FontHolder *g2;
    FontHolder *g;
    u32 z;
    u32 q2;
    s32 j;
    u32 n;
    u32 *p;
    FontTableRow *e;
    FontTableRow *h;
    FontData *q;
    const char *u;
    FontTableRow *e1;
    FontTableRow *h1;
    FontData *q1;
    const char *u1;
    s32 j1;
    u32 n1;
    s32 y;
    CompressibleFile f;
    CompressibleFile f2;

    buf = (u16 *) AllocBlock(200);
    rec = &gMapMgr->mMapParams[mUnk_0014.mMapId];
    w = GetKindText(gMessageTextMgr, 5, rec->mNameTextIndex);
    p = mTextPixels;
    SetTextBuffer(&mTextPrinter, 14, 2, p);
    g = gFontHolder;
    if (g->mFont == 0) {
        e = gMenuFontTable;
        for (j = 0; j < 1; j++) {
            h = &gMenuFontTable[j];
            if (h->mId == 0) {
                e = h;
                break;
            }
        }
        q = new FontData;
        if (q != 0) {
            u8 d = e->mGlyphHeight;
            v = e->mWidthFileName;
            u = e->mGlyphFileName;
            q->mCellWidth = e->mCellWidth;
            q->mGlyphHeight = d;
            InitAndOpenFile(&f, u);
            n = GetFileDataSize(&f);
            q->mGlyphs = (u8 *) AllocBlock(n);
            ReadFileData(&f, q->mGlyphs, 0);
            DC_FlushRange(q->mGlyphs, n);
            OpenCompressibleFile(&f, v);
            n = GetFileDataSize(&f);
            q->mWidths = (u8 *) AllocBlock(n);
            ReadFileData(&f, q->mWidths, 0);
            DC_FlushRange(q->mWidths, n);
            if (IsMiniMapFileOpen(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mFont = q;
    }
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, w);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    z = mTextPrinter.mPixelsSize;
    q2 = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x180;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q2, z);
    SetTextBuffer(&mTextPrinter, 14, 2, (u32 *) ((u8 *) mTextPixels + 0x380));
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    w = GetKindText(gMessageTextMgr, 22, 0xd40014);
    PrintText(&mTextPrinter, w);
    AppendMenuMessageAt(AppendNumberAt(AppendMenuMessageAt(AppendPokemonLimitCount(this, 0, buf), buf, 0xd40015, 0),
                                       buf, GetMenuLimitExceptPartner(this), 1, 0, 0),
                        buf, 0xd40016, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, buf);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    z = mTextPrinter.mPixelsSize;
    q2 = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x500;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q2, z);
    p = mTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 4, p + 0x1c0);
    g2 = gFontHolder;
    if (g2->mFont == 0) {
        e1 = gMenuFontTable;
        for (j1 = 0; j1 < 1; j1++) {
            h1 = &gMenuFontTable[j1];
            if (h1->mId == 0) {
                e1 = h1;
                break;
            }
        }
        q1 = new FontData;
        if (q1 != 0) {
            u8 d = e1->mGlyphHeight;
            v2 = e1->mWidthFileName;
            u1 = e1->mGlyphFileName;
            q1->mCellWidth = e1->mCellWidth;
            q1->mGlyphHeight = d;
            InitAndOpenFile(&f2, u1);
            n1 = GetFileDataSize(&f2);
            q1->mGlyphs = (u8 *) AllocBlock(n1);
            ReadFileData(&f2, q1->mGlyphs, 0);
            DC_FlushRange(q1->mGlyphs, n1);
            OpenCompressibleFile(&f2, v2);
            n1 = GetFileDataSize(&f2);
            q1->mWidths = (u8 *) AllocBlock(n1);
            ReadFileData(&f2, q1->mWidths, 0);
            DC_FlushRange(q1->mWidths, n1);
            if (IsMiniMapFileOpen(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mFont = q1;
    }
    SetTextFont(&mTextPrinter, g2->mFont);
    y = rec->mSecondTextIndex;
    if ((y & 0xffff) == 13 && GetVariable(gMissionState, 0x100001) == 1) {
        y = 14;
    }
    x = GetKindText(gMessageTextMgr, 6, y);
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, x);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    z = mTextPrinter.mPixelsSize;
    q2 = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x880;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q2, z);
    FreeBlock(buf);
}

s32 MenuMiniMapNormal::PrintList(s32 b) {
    s32 r = 1;
    u16 s;
    u16 t;
    s32 i;
    s32 a0;
    s32 a1;
    u16 *buf;
    u16 *w;
    u16 *x;
    FontHolder *g;
    FontTableRow *e;
    FontTableRow *h;
    FontData *q;
    const char *u;
    const char *v;
    u32 n;
    u32 k;
    u32 z;
    u32 q2;
    s32 j;
    s32 p;
    s32 m;
    CompressibleFile f;

    a0 = mShownPokemonCount;
    a1 = mShownPokemonLimit;
    s = 71;
    t = 0;
    mShownPokemonCount = CountMenuPartyExceptPartner(this);
    mShownPokemonLimit = GetMenuLimitExceptPartner(this);
    if (mShownPokemonLimit != a1) {
        StartRadarAnim(mShownPokemonLimit - 1);
    }
    if (mShownPokemonCount == a0 && mShownPokemonLimit == a1 && b == 0) {
        return 0;
    }
    func_0208c9d4(this, 0);
    if (CountPokemonMembers(gGameData->mParties) != 0) {
        a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mUnk_0040 * 0x68), 0x6134);
    } else {
        a1 = 0;
    }
    if (a1 == GetPartnerSpecies(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0])) {
        func_0208c9d4(this, 1);
    }
    for (i = 0; i < mShownPokemonLimit; i++) {
        k = t << 5;
        k &= ~3;
        SetTextBuffer(&mTextPrinter, 15, 2, (u32 *) ((u8 *) this + 0x1544 + k));
        g = gFontHolder;
        if (g->mFont == 0) {
            e = gMenuFontTable;
            for (j = 0; j < 1; j++) {
                h = &gMenuFontTable[j];
                if (h->mId == 0) {
                    e = h;
                    break;
                }
            }
            q = new FontData;
            if (q != 0) {
                u8 d = e->mGlyphHeight;
                v = e->mWidthFileName;
                u = e->mGlyphFileName;
                q->mCellWidth = e->mCellWidth;
                q->mGlyphHeight = d;
                InitAndOpenFile(&f, u);
                n = GetFileDataSize(&f);
                q->mGlyphs = (u8 *) AllocBlock(n);
                ReadFileData(&f, q->mGlyphs, 0);
                DC_FlushRange(q->mGlyphs, n);
                OpenCompressibleFile(&f, v);
                n = GetFileDataSize(&f);
                q->mWidths = (u8 *) AllocBlock(n);
                ReadFileData(&f, q->mWidths, 0);
                DC_FlushRange(q->mWidths, n);
                if (IsMiniMapFileOpen(&f) != 0) {
                    FS_CloseFile(&f);
                }
            }
            g->mFont = q;
        }
        SetTextFont(&mTextPrinter, g->mFont);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 2, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        if (i < mShownPokemonCount) {
            m = mUnk_0040;
            if (m == FindExtraPokemonIndex(gGameData->mParties)) {
                func_0208c9d4(this, 1);
            }
            if (CountPokemonMembers(gGameData->mParties) != 0) {
                a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mUnk_0040 * 0x68), 0x6134);
            } else {
                a1 = 0;
            }
            p = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[a1].mRecord->mFieldParams->mWazaKind);
            if (p != ~0) {
                for (j = 0; j < 3; j++) {
                    if (CountPokemonMembers(gGameData->mParties) != 0) {
                        a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mUnk_0040 * 0x68), 0x6134);
                    } else {
                        a1 = 0;
                    }
                    if (j < (s32) GetWazaIconCount(gPokemonDataTable, a1)) {
                        SetObjAnim(mWazaIconObjs[j + i * 3], p);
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
                a1 = *OFFSET_PTR(s32, OFFSET_PTR(u8, gGameData, mUnk_0040 * 0x68), 0x6134);
            } else {
                a1 = 0;
            }
            w = GetPokemonName(gMessageTextMgr, gPokemonDataTable->mEntries[a1].mRecord->mSpeciesNo, 0);
            func_0208c9d4(this, 1);
        } else {
            for (j = 0; j < 3; j++) {
                SetObjParked(mWazaIconObjs[j + i * 3], 1);
            }
            w = data_020e8548;
        }
        if ((i & 1) != 0) {
            SetTextColors(&mTextPrinter, 1, 9, 7);
        } else {
            SetTextColors(&mTextPrinter, 1, 10, 8);
        }
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, w);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        z = mTextPrinter.mPixelsSize;
        q2 = GetBlockOffset(GetBgCharsBlock(&mRadarBg)) + (s << 5);
        QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, q2, z);
        s += 30;
        t += 30;
    }
    return r;
}

enum Unk02089abcA { Unk02089abcA_0 };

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

MenuMiniMapCapture::MenuMiniMapCapture(const Unk020737c8D &a) : MenuMiniMapBase(a) {
    func_02070798(data_020f4724, 1);
    func_020707e8(data_020f4724);
}

MenuMiniMapCapture::~MenuMiniMapCapture() {}

void MenuMiniMapCapture::UpdateRadarAnim() {}

void MenuMiniMapCapture::NopMiniMapClose() {}

void MenuMiniMapCapture::PrintSummary() {
    const char *v;
    const char *v2;
    u16 *w;
    u16 *x;
    FontHolder *g2;
    FontHolder *g;
    u32 z;
    u32 q2;
    u16 *buf;
    s32 j;
    u32 n;
    u32 *p;
    FontTableRow *e;
    FontTableRow *h;
    FontData *q;
    const char *u;
    FontTableRow *e1;
    FontTableRow *h1;
    FontData *q1;
    const char *u1;
    s32 j1;
    u32 n1;
    CompressibleFile f;
    CompressibleFile f2;
    u32 *a;
    buf = (u16 *) AllocBlock(200);
    w = GetKindText(gMessageTextMgr, 5, (&gMapMgr->mMapParams[mUnk_0014.mMapId])->mNameTextIndex);
    a = mTextPixels;
    p = a;
    SetTextBuffer(&mTextPrinter, 14, 2, p);
    g = gFontHolder;
    if (g->mFont == 0) {
        e = gMenuFontTable;
        for (j = 0; j < 1; j++) {
            h = &gMenuFontTable[j];
            if (h->mId == 0) {
                e = h;
                break;
            }
        }

        q = new FontData;
        if (q != 0) {
            u8 d = e->mGlyphHeight;
            v = e->mWidthFileName;
            u = e->mGlyphFileName;
            q->mCellWidth = e->mCellWidth;
            q->mGlyphHeight = d;
            InitAndOpenFile(&f, u);
            n = GetFileDataSize(&f);
            q->mGlyphs = (u8 *) AllocBlock(n);
            ReadFileData(&f, q->mGlyphs, 0);
            DC_FlushRange(q->mGlyphs, n);
            OpenCompressibleFile(&f, v);
            n = GetFileDataSize(&f);
            q->mWidths = (u8 *) AllocBlock(n);
            ReadFileData(&f, q->mWidths, 0);
            DC_FlushRange(q->mWidths, n);
            if (IsPlayerSubFileOpen(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mFont = q;
    }
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, w);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    z = mTextPrinter.mPixelsSize;
    q2 = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x180;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q2, z);
    AppendMenuMessageAt(AppendNumberAt(0, buf, data_020f4724->mUnk_2a8, 3, 0, 0), buf, 0xd40016, 1);
    p = mTextPixels;
    SetTextBuffer(&mTextPrinter, 14, 2, p + 0xe0);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    w = GetKindText(gMessageTextMgr, 22, 0xd4008c);
    PrintText(&mTextPrinter, w);
    mTextPrinter.mPenX = 92;
    PrintText(&mTextPrinter, buf);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    z = mTextPrinter.mPixelsSize;
    q2 = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x500;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q2, z);
    x = GetKindText(gMessageTextMgr, 22, 0xd40017);
    p = mTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 4, p + 0x1c0);
    g2 = gFontHolder;
    if (g2->mFont == 0) {
        e1 = gMenuFontTable;
        for (j1 = 0; j1 < 1; j1++) {
            h1 = &gMenuFontTable[j1];
            if (h1->mId == 0) {
                e1 = h1;
                break;
            }
        }

        q1 = new FontData;
        if (q1 != 0) {
            u8 d = e1->mGlyphHeight;
            v2 = e1->mWidthFileName;
            u1 = e1->mGlyphFileName;
            q1->mCellWidth = e1->mCellWidth;
            q1->mGlyphHeight = d;
            InitAndOpenFile(&f2, u1);
            n1 = GetFileDataSize(&f2);
            q1->mGlyphs = (u8 *) AllocBlock(n1);
            ReadFileData(&f2, q1->mGlyphs, 0);
            DC_FlushRange(q1->mGlyphs, n1);
            OpenCompressibleFile(&f2, v2);
            n1 = GetFileDataSize(&f2);
            q1->mWidths = (u8 *) AllocBlock(n1);
            ReadFileData(&f2, q1->mWidths, 0);
            DC_FlushRange(q1->mWidths, n1);
            if (IsPlayerSubFileOpen(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mFont = q1;
    }
    SetTextFont(&mTextPrinter, g2->mFont);
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, x);
    PrintTextNewline(&mTextPrinter);
    AppendMenuMessageAt(AppendNumberAt(0, buf, gModeMgr->GetCompeScore(0), 6, 0, 0), buf, 0xd40018, 1);
    mTextPrinter.mPenX = 162;
    PrintText(&mTextPrinter, buf);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    z = mTextPrinter.mPixelsSize;
    q2 = GetBlockOffset(GetBgCharsBlock(&mRadarMesBg)) + 0x880;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q2, z);
    FreeBlock(buf);
}

s32 MenuMiniMapCapture::PrintList(s32 b) {
    s32 r = 1;
    u16 s;
    u16 t;
    u32 z;
    u32 q2;
    u16 *w;
    u16 *buf;
    u16 *x;
    s32 i;
    s32 j;
    u32 k;
    FontHolder *g;
    FontTableRow *e;
    FontTableRow *h;
    FontData *q;
    const char *u;
    const char *v;
    u32 n;
    CompressibleFile f;

    if (data_020f4724->mUnk_2aa == 0 && b == 0) {
        r = 0;
    } else {
        s = 71;
        t = 0;
        buf = (u16 *) AllocBlock(200);
        i = 0;
        data_020f4724->mUnk_2aa = i;
        for (i = 0; i < 7; i++) {
            k = t << 5;
            k &= ~3;
            SetTextBuffer(&mTextPrinter, 15, 2, (u32 *) ((u8 *) this + 0x1544 + k));
            g = gFontHolder;
            if (g->mFont == 0) {
                e = gMenuFontTable;
                for (j = 0; j < 1; j++) {
                    h = &gMenuFontTable[j];
                    if (h->mId == 0) {
                        e = h;
                        break;
                    }
                }
                q = new FontData;
                if (q != 0) {
                    u8 d = e->mGlyphHeight;
                    v = e->mWidthFileName;
                    u = e->mGlyphFileName;
                    q->mCellWidth = e->mCellWidth;
                    q->mGlyphHeight = d;
                    InitAndOpenFile(&f, u);
                    n = GetFileDataSize(&f);
                    q->mGlyphs = (u8 *) AllocBlock(n);
                    ReadFileData(&f, q->mGlyphs, 0);
                    DC_FlushRange(q->mGlyphs, n);
                    OpenCompressibleFile(&f, v);
                    n = GetFileDataSize(&f);
                    q->mWidths = (u8 *) AllocBlock(n);
                    ReadFileData(&f, q->mWidths, 0);
                    DC_FlushRange(q->mWidths, n);
                    if (IsPlayerSubFileOpen(&f) != 0) {
                        FS_CloseFile(&f);
                    }
                }
                g->mFont = q;
            }
            SetTextFont(&mTextPrinter, g->mFont);
            mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
            SetTextStart(&mTextPrinter, 2, 0);
            SetTextSpacing(&mTextPrinter, 0, 3);
            if (data_020f4724->mUnk_270[i] != 0) {
                w = GetPokemonName(gMessageTextMgr, data_020f4724->mUnk_270[i], 0);
                AppendTwoSpacePaddedNumberAt(0, buf, data_020f4724->mUnk_28c[i], 4, 0, 1);
                x = buf;
            } else {
                w = data_020e8548;
                x = w;
            }
            if ((i & 1) != 0) {
                SetTextColors(&mTextPrinter, 1, 9, 7);
            } else {
                SetTextColors(&mTextPrinter, 1, 10, 8);
            }
            ClearTextBuffer(&mTextPrinter);
            PrintText(&mTextPrinter, w);
            mTextPrinter.mPenX = 82;
            PrintText(&mTextPrinter, x);
            DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
            z = mTextPrinter.mPixelsSize;
            q2 = GetBlockOffset(GetBgCharsBlock(&mRadarBg)) + (s << 5);
            QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, q2, z);
            s += 30;
            t += 30;
        }
        FreeBlock(buf);
    }
    return r;
}

MenuPlayerSub::MenuPlayerSub(const Unk020737c8D &a)
    : MenuBase(a), mPlayerMenuFile(0), mBackFile(0), mPlayerMenuBg(0), mBackBg(0), mRankIconFile(0), mPlayerIconFile(0),
      mCompleteIconFile(0), mPlayerIconObj(0), mCompleteIconObj(0) {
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
    Obj *p;
    for (i = 0; i < 10; i++) {
        p = mRankIconObjs[i];
        if (p != 0) {
            delete p;
            mRankIconObjs[i] = 0;
        }
    }
    p = mPlayerIconObj;
    if (p != 0) {
        delete p;
    }
    p = mCompleteIconObj;
    if (p != 0) {
        delete p;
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
        func_0208e6f4(&menu->mTitleIcon);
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
    Unk02089abcA storedRank = (Unk02089abcA) gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mRank;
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
    if (menu->func_v6() == 3 || menu->func_v6() == 4) {
        func_0208e818(&menu->mTitleIcon, data_020ea990[25].mUnk_00);
    } else {
        func_0208e818(&menu->mTitleIcon, data_020ea990[4].mUnk_00);
    }
    SetObjPosition(&menu->mTitleIcon.mUnk_0e00, x, y);
    func_0208e6e0(&menu->mTitleIcon, 25, 19);
    SetObjParked(&menu->mTitleIcon.mUnk_0e00, 0);
    menu->mTitleIcon.mUnk_0e4c = 3;
    menu->mTitleIcon.mUnk_0e50 = frames;
    menu->mTitleIcon.mUnk_0e52 = 0;
}

void ClosePlayerTitleIcon(MenuPlayerSub *menu) {
    menu->mTitleIcon.mUnk_0e4c = 4;
    menu->mTitleIcon.mUnk_0e50 = 8;
    menu->mTitleIcon.mUnk_0e52 = 0;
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

MenuPlayer::MenuPlayer(const Unk020737c8D &a)
    : MenuPlayerSub(a), mToumeiFile(0), mToumeiBg(0), mSaveTask(0), mMessageWindow(0), mMenuIcons(0, 9) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    mState = 0;
    mPickedIcon = 0;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_toumei.dat");
    mToumeiFile = AllocBlock(GetPlayerBufferSize(&d, 1));
    ReadFileData(&d, mToumeiFile, 0);
    DC_FlushRange(mToumeiFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mToumeiFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_toumeiDesc");
    SetBgScreenEntryCount(&mToumeiBg, 0x400);
    SetBgScreenMap(&mToumeiBg, mToumeiScreenMap);
    InitBg(&mToumeiBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mToumeiBg, e, 1, 0, 0);
    LoadPlayerSub(this);
    OpenPlayerTitleIcon(this, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a, 8);
    OpenPlayerMenuIcons(this);
    if (IsPlayerFileOpen(&d)) {
        FS_CloseFile(&d);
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
        MessageWindow *p = mMessageWindow;
        if (p != 0) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
}

s32 MenuPlayer::UpdateMenu() {
    if (mState == 0) {
        PrintPlayerDataIfLoaded(this);
        func_0208cc78(this, 10);
        mState = 3;
    } else {
        UpdatePlayerSub(this);
        func_0208ea0c(&mMenuIcons);
        switch (mState) {
            case 3:
                if (IsMainScreenFadeDone(this) != 0) {
                    if (IsSubScreenFadeDone(this) != 0) {
                        if (func_0208e8bc(&mMenuIcons) != 0) {
                            mState = 4;
                            mPickedIcon = 0;
                        }
                    }
                }
                break;
            case 4:
                if (mUnk_0014.mCloseRequested != 0) {
                    mPickedIcon = 6;
                    mUnk_0014.mCloseRequested = 0;
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                    mPickedIcon = func_0208ea70(&mMenuIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0 ||
                           (GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                    mPickedIcon = 6;
                }
                if (mPickedIcon != 0) {
                    func_0208eac8(&mMenuIcons, (signed char) mPickedIcon);
                    switch (mPickedIcon) {
                        case 5:
                            mUnk_0004.Play(31);
                            func_0208e938(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                            mState = 6;
                            break;
                        case 2:
                        case 4:
                        case 8:
                        case 9:
                        case 20:
                            mUnk_0004.Play(31);
                            ClosePlayerTitleIcon(this);
                            mUnk_0014.mUnk_08 = 24;
                            mUnk_0014.mUnk_0a = -32;
                            func_0208e938(&mMenuIcons, (signed char) mPickedIcon, 7, 6, 2, 10, 5);
                            mState = 5;
                            break;
                        case 1:
                        case 7:
                            mUnk_0004.Play(31);
                            ClosePlayerTitleIcon(this);
                            mUnk_0014.mUnk_08 = 24;
                            mUnk_0014.mUnk_0a = -32;
                            func_0208e938(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                            mState = 5;
                            break;
                        case 6:
                            if (gModeMgr->StopMenuTint(0) != 0) {
                                mUnk_0004.Play(30);
                                FadeOutMenuScreens(this, 0, 1, 10, 0);
                                ClosePlayerTitleIcon(this);
                                func_0208e938(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                            }
                            mState = 6;
                            break;
                    }
                }
                break;
            case 5:
                if (func_0208e910(&mMenuIcons) == 0) {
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
                    func_0208ee58(&mMenuIcons, 15, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 30, 0);
                }
                break;
            case 8: {
                s32 r5 = GetPlayerIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                if (r5 == 0) {
                    if (func_0208e8bc(&mMenuIcons) != 0) {
                        if (mMenuIcons.mUnk_6c == 0) {
                            if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                                mUnk_0014.mCloseRequested = 1;
                                r5 = 15;
                            }
                        }
                    }
                }
                switch (r5) {
                    case 14:
                        mUnk_0004.Play(36);
                        func_0208e938(&mMenuIcons, (signed char) (u8) r5, 6, 6, 2, 10, 5);
                        mState = 9;
                        CloseMessageWindow(6);
                        break;
                    case 15:
                        mUnk_0004.Play(37);
                        func_0208e938(&mMenuIcons, (signed char) (u8) r5, 6, 6, 2, 10, 5);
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
                if (func_0208e8e8(&mMenuIcons) == 0) {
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
                if (func_0208e8e8(&mMenuIcons) == 0) {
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
    func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
}

s32 MenuPlayer::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            if (func_0208e8e8(&mMenuIcons) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

void OpenPlayerMenuIcons(MenuPlayer *menu) {
    GameData *gameData;
    u8 enabledKind = 0;
    if (menu->mUnk_0014.mPokeIconOnly != 0) {
        enabledKind = 20;
    }
    if (GetVariable(gMissionState, 0x10006a) != 2) {
        if (gModeMgr->IsMenuSaveEnabled() == 0) {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                func_0208ee58(&menu->mMenuIcons, 1, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            } else {
                func_0208ee58(&menu->mMenuIcons, 2, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            }
        } else {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                func_0208ee58(&menu->mMenuIcons, 3, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            } else {
                func_0208ee58(&menu->mMenuIcons, 4, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            }
        }
    } else {
        if (gModeMgr->IsMenuSaveEnabled() == 0) {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                func_0208ee58(&menu->mMenuIcons, 5, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            } else {
                func_0208ee58(&menu->mMenuIcons, 6, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            }
        } else {
            gameData = gGameData;
            if (FindFlaggedMissionByStatus(gameData->mPlayerRecords + gameData->mPlayerRecordIndices[0]) == 0x1000) {
                func_0208ee58(&menu->mMenuIcons, 7, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            } else {
                func_0208ee58(&menu->mMenuIcons, 8, menu->mUnk_0014.mUnk_04, menu->mUnk_0014.mUnk_06, 0, enabledKind);
            }
        }
    }
}

u8 GetPlayerIconInput(MenuPlayer *menu, s32 x, s32 y) {
    u8 icon;
    if (func_0208e8bc(&menu->mMenuIcons) != 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = func_0208ea70(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (menu->mMenuIcons.mUnk_6c == 0) {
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

MenuPlayerNoMenu::MenuPlayerNoMenu(const Unk020737c8D &a)
    : MenuPlayerSub(a), mToumeiFile(0), mToumeiBg(0), mStarted(0) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_toumei.dat");
    mToumeiFile = AllocBlock(GetNoteBaseBufferSize(&d, 1));
    ReadFileData(&d, mToumeiFile, 0);
    DC_FlushRange(mToumeiFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mToumeiFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_toumeiDesc");
    SetBgScreenEntryCount(&mToumeiBg, 0x400);
    SetBgScreenMap(&mToumeiBg, mToumeiScreenMap);
    InitBg(&mToumeiBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mToumeiBg, e, 1, 0, 0);
    LoadPlayerSub(this);
    OpenPlayerTitleIcon(this, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a, 8);
    if (IsNoteBaseFileOpen(&d)) {
        FS_CloseFile(&d);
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
        func_0208cc78(this, 10);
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

MenuNoteBase::MenuNoteBase(const Unk020737c8D &a) : MenuBase(a), mTextPrinter(), mWorldMapBg(0), mWorldMap2Bg(0) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    u8 *q;
    s32 i;
    mToumeiScreenMap[0] = 0;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_worldmap2.dat");
    mWorldMap2File = AllocBlock(GetNoteBaseBufferSize(&d, 1));
    ReadFileData(&d, mWorldMap2File, 0);
    DC_FlushRange(mWorldMap2File, GetFileDataSize(&d));
    LoadDataFileData(&c, mWorldMap2File, GetFileDataSize(&d));
    mWorldMap2BgDesc = (BgDesc *) FindDataFileEntry(&c, "menu_worldmap2Desc");
    SetBgScreenEntryCount(&mWorldMap2Bg, 0x400);
    SetBgScreenMap(&mWorldMap2Bg, &mScreenMaps[0x1000]);
    InitBg(&mWorldMap2Bg, 6, 0x4c00, 0x100, 0x400);
    SetupBg(&mWorldMap2Bg, mWorldMap2BgDesc, 6, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_worldmap.dat");
    mWorldMapFile = AllocBlock(GetNoteBaseBufferSize(&d, 1));
    ReadFileData(&d, mWorldMapFile, 0);
    DC_FlushRange(mWorldMapFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mWorldMapFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_worldmapDesc");
    e->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mWorldMapBg, 0x800);
    SetBgScreenMap(&mWorldMapBg, mScreenMaps);
    InitBg(&mWorldMapBg, 5, 0x1400, 0x40, 0x800);
    SetupBg(&mWorldMapBg, e, 5, 0, 0);
    PrintPlaceName();
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    OpenCompressibleFile(&d, "menu/icon_worldmap.dat");
    mMapIconFile = AllocBlock(GetNoteBaseBufferSize(&d, 1));
    ReadFileData(&d, mMapIconFile, 0);
    DC_FlushRange(mMapIconFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mMapIconFile, GetFileDataSize(&d));
    q = GetDataFileEntry(&c, 0);
    mMapIconObjs[0] = new Obj(OBJ_FLAG_LINK_AT_TAIL | OBJ_FLAG_SUB_SCREEN);
    SetObjDesc(mMapIconObjs[0], q, 5, 1);
    SetObjPosition(mMapIconObjs[0], gMapIconPositions[0].mX, gMapIconPositions[0].mY);
    SetObjAnim(mMapIconObjs[0], 0);
    SetObjPriority(mMapIconObjs[0], 1);
    SetObjParked(mMapIconObjs[0], 1);
    for (i = 1; i < 22; i++) {
        mMapIconObjs[i] = new Obj(*mMapIconObjs[0]);
        if (i == 21) {
            GameData *g = gGameData;
            if (g->mPlayerRecords[g->mPlayerRecordIndices[0]].mPlayerKind == 0) {
                SetObjAnim(mMapIconObjs[i], 21);
            } else {
                SetObjAnim(mMapIconObjs[i], 22);
            }
            s32 k = gMapStatIconIndices[gMapMgr->mMapParams[mUnk_0014.mMapId].mStatIndex];
            SetObjPosition(mMapIconObjs[i], gMapIconPositions[k].mX, gMapIconPositions[k].mY);
            SetObjParked(mMapIconObjs[i], 0);
        } else {
            SetObjAnim(mMapIconObjs[i], i);
            SetObjPosition(mMapIconObjs[i], gMapIconPositions[i].mX, gMapIconPositions[i].mY);
        }
    }
    for (i = 0; i < 29; i++) {
        s32 k = gMapStatIconIndices[i];
        if (IsObjParked(mMapIconObjs[k]) == 1) {
            if (GetStatEntry(gPlayStats, 0x41000000, i) != 0) {
                SetObjParked(mMapIconObjs[k], 0);
            }
        }
    }
    SetSubVisiblePlanes(this, 30);
    func_0208cc78(this, 10);
    if (IsNoteBaseFileOpen(&d)) {
        FS_CloseFile(&d);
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
    const char *s;
    MapParams *p = &gMapMgr->mMapParams[mUnk_0014.mMapId];
    CompressibleFile f;
    u32 n;
    const char *u;
    FontHolder *g;
    FontTableRow *e;
    FontTableRow *h;
    s32 i;
    FontData *r;
    SetTextBuffer(&mTextPrinter, 14, 2, mTextPixels);
    g = gFontHolder;
    if (g->mFont == 0) {
        e = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            h = &gMenuFontTable[i];
            if (h->mId == 0) {
                e = h;
                break;
            }
        }
        r = new FontData;
        if (r != 0) {
            u8 a = e->mGlyphHeight;
            s = e->mWidthFileName;
            u = e->mGlyphFileName;
            r->mCellWidth = e->mCellWidth;
            r->mGlyphHeight = a;
            InitAndOpenFile(&f, u);
            n = GetFileDataSize(&f);
            r->mGlyphs = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mGlyphs, 0);
            DC_FlushRange(r->mGlyphs, n);
            OpenCompressibleFile(&f, s);
            n = GetFileDataSize(&f);
            r->mWidths = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mWidths, 0);
            DC_FlushRange(r->mWidths, n);
            if (IsNoteFileOpen(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mFont = r;
    }
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 3, 2, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    u16 *t = GetKindText(gMessageTextMgr, 5, p->mNameTextIndex);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    void *w = mTextPrinter.mPixels;
    u16 z = mTextPrinter.mPixelsSize;
    u32 q = GetBlockOffset(GetBgCharsBlock(&mWorldMapBg)) + 0xfa0;
    QueueCallThreeArgs(gCallQueue, 0x70, (s32) w, q, z);
}

static inline u32 GetNoteBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

MenuNote::MenuNote(const Unk020737c8D &param_1)
    : MenuNoteBase(param_1), mToumeiFile(0), mToumeiBg(0), mMenuIcons(0, 3) {
    DataFile a;
    CompressibleFile f;
    BgDesc *b;
    mPickedIcon = 0;
    mState = 0;
    ClearDataFile(&a);
    InitFile(&f);
    OpenCompressibleFile(&f, "menubg/menu_toumei.dat");
    mToumeiFile = AllocBlock(GetNoteBufferSize(&f, 1));
    ReadFileData(&f, mToumeiFile, 0);
    DC_FlushRange(mToumeiFile, GetFileDataSize(&f));
    LoadDataFileData(&a, mToumeiFile, GetFileDataSize(&f));
    b = (BgDesc *) FindDataFileEntry(&a, "menu_toumeiDesc");
    SetBgScreenEntryCount(&mToumeiBg, 0x400);
    SetBgScreenMap(&mToumeiBg, &mToumeiScreenMap[2]);
    InitBg(&mToumeiBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mToumeiBg, b, 1, 0, 0);
    if (IsNoteFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
    func_0208e818(&mTitleIcon, data_020ea990[1].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 8;
    mTitleIcon.mUnk_0e52 = 0;
    func_0208e6e0(&mTitleIcon, 22, 21);
    func_0208ee58(&mMenuIcons, 9, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 0, 0);
}

MenuNote::~MenuNote() {
    if (mToumeiFile != 0) {
        FreeBlock(mToumeiFile);
    }
}

s32 MenuNote::UpdateMenu() {
    s32 r5;
    UnkStruct_0208fbf8 **r6;
    s16 t;
    func_0208e6f4(&mTitleIcon);
    func_0208ea0c(&mMenuIcons);
    switch (mState) {
        case 0:
            if (IsSubScreenFadeDone(this) != 0) {
                if (func_0208e8bc(&mMenuIcons) != 0) {
                    mState = 2;
                    mPickedIcon = 0;
                }
            }
            break;
        case 2:
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                mPickedIcon = func_0208ea70(&mMenuIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                mUnk_0014.mCloseRequested = 1;
                mPickedIcon = 6;
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                mPickedIcon = 6;
            }
            if (mPickedIcon != 0) {
                r5 = func_0208eac8(&mMenuIcons, (signed char) mPickedIcon);
                mState = 3;
                switch (mPickedIcon) {
                    case 8:
                        mUnk_0004.Play(31);
                        FadeOutMenuScreens(this, 1, 1, 10, 0);
                        r6 = &mMenuIcons.mUnk_48[r5];
                        if (*r6 != 0) {
                            r5 = (s16) GetObjY(&(*r6)->mUnk_0c24);
                        } else {
                            r5 = 0;
                        }
                        if (*r6 != 0) {
                            t = (s16) GetObjX(&(*r6)->mUnk_0c24);
                        } else {
                            t = 0;
                        }
                        mUnk_0014.mUnk_08 = t;
                        mUnk_0014.mUnk_0a = r5;
                        func_0208e938(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
                        break;
                    case 7:
                        FadeOutMenuScreens(this, 0, 1, 10, 0);
                    case 9:
                        mUnk_0004.Play(31);
                        r6 = &mMenuIcons.mUnk_48[r5];
                        if (*r6 != 0) {
                            r5 = (s16) GetObjY(&(*r6)->mUnk_0c24);
                        } else {
                            r5 = 0;
                        }
                        if (*r6 != 0) {
                            t = (s16) GetObjX(&(*r6)->mUnk_0c24);
                        } else {
                            t = 0;
                        }
                        mUnk_0014.mUnk_08 = t;
                        mUnk_0014.mUnk_0a = r5;
                        func_0208e938(&mMenuIcons, (signed char) mPickedIcon, 7, 6, 2, 10, 5);
                        mTitleIcon.mUnk_0e4c = 4;
                        mTitleIcon.mUnk_0e50 = 8;
                        mTitleIcon.mUnk_0e52 = 0;
                        break;
                    case 6:
                        mUnk_0004.Play(30);
                        FadeOutMenuScreens(this, 0, 1, 10, 0);
                        mUnk_0014.mUnk_08 = 24;
                        mUnk_0014.mUnk_0a = -32;
                        func_0208e938(&mMenuIcons, (signed char) mPickedIcon, 6, 6, 2, 10, 5);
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
            if (func_0208e8e8(&mMenuIcons) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

MenuNoteTap::MenuNoteTap(const Unk020737c8D &a) : MenuNoteBase(a), mUnk_24e4(0), mUnk_24e8(0) {
    func_0208e818(&mTitleIcon, data_020ea990[1].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 8;
    mTitleIcon.mUnk_0e52 = 0;
}

MenuNoteTap::~MenuNoteTap() {
    if (mUnk_24e4 != 0) {
        FreeBlock(mUnk_24e4);
    }
}

s32 MenuNoteTap::UpdateMenu() {
    func_0208e6f4(&mTitleIcon);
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

MenuMissionQuestBase::MenuMissionQuestBase(const Unk020737c8D &a)
    : MenuBase(a), mTextPrinter(), mBgFile(0), mBackBgFile(0), mBg(0), mBackBg(0), mTitleIcon(), mMenuIcons(0, 4),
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
        func_0208cc78(this, 10);
    }
    UpdatePageScroll();
    UpdateClientPicturePosition();
    func_0208e6f4(&mTitleIcon);
    func_0208ea0c(&mMenuIcons);
    return UpdateScreen();
}

void MenuMissionQuestBase::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
}

s32 MenuMissionQuestBase::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            if (func_0208e8e8(&mMenuIcons) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 MenuMissionQuestBase::GetMenuPick(s32 a, s32 b) {
    s32 r = func_0208ea70(&mMenuIcons, a, b);
    if (r == 0) {
        r = -1;
    }
    return r;
}

void MenuMissionQuestBase::OpenMenuIconSet(s32 a) {
    func_0208ee58(&mMenuIcons, 15, 128, 96, 30, 0);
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
    u16 *a;
    u16 *f;
    u16 *b;
    u16 *c;
    u16 *d;
    u16 *e;
    MissionData *w;
    FontHolder *g;
    FontTableRow *h;
    FontTableRow *j;
    s32 i;
    s32 k;
    s32 m;
    u32 *q;
    FontData *r;
    CompressibleFile s;
    u32 n;
    s32 l;
    if (mMissionId == 0x1000) {
        return;
    }
    a = (u16 *) AllocBlock(200);
    b = (u16 *) AllocBlock(0x40);
    c = (u16 *) AllocBlock(0x28);
    d = (u16 *) AllocBlock(0x28);
    e = (u16 *) AllocBlock(0x200);
    if (mMissionId >= DELIVERY_MISSION_FIRST_ID && mMissionId < 0x1040) {
        CopyDetailText(b, GetDeliveryMissionTitle(gGameData, mMissionId));
        CopyDetailText(c, GetKindText(gMessageTextMgr, 5, GetDeliveryMissionPlaceId(gGameData, mMissionId)));
        CopyDetailText(d, GetDeliveryMissionClient(gGameData, mMissionId));
        CopyDetailText(e, GetDeliveryMissionText(gGameData, mMissionId));
        AppendMenuMessageAt(0, a, 0xd40003, 1);
        f = a;
    } else {
        w = gMissionData;
        k = mMissionId - 0x1000;
        if (k < 0) {
            k = 0;
        }
        CopyDetailText(
            b, GetKindText(gMessageTextMgr, 7, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mScenarioList, k * 100), 0x50)));
        w = gMissionData;
        k = mMissionId - 0x1000;
        if (k < 0) {
            k = 0;
        }
        CopyDetailText(
            c, GetKindText(gMessageTextMgr, 5, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mScenarioList, k * 100), 0x58)));
        w = gMissionData;
        i = mMissionId;
        l = i - 0x1000;
        k = l;
        m = k;
        if (k < 0) {
            m = 0;
        }
        if (*OFFSET_PTR(u32, OFFSET_PTR(u8, w->mScenarioList, m * 100), 0x60) != 0) {
            if (k < 0) {
                k = 0;
            }
            CopyDetailText(
                d, GetKindText(gMessageTextMgr, 9, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mScenarioList, k * 100), 0x60)));
            AppendMenuMessageAt(0, a, 0xd40003, 1);
            f = a;
        } else {
            CopyDetailText(d, data_020e8548);
            f = d;
        }
        w = gMissionData;
        k = mMissionId - 0x1000;
        if (k < 0) {
            k = 0;
        }
        CopyDetailText(
            e, GetKindText(gMessageTextMgr, 8, *OFFSET_PTR(u32, OFFSET_PTR(u8, w->mScenarioList, k * 100), 0x54)));
    }
    SetTextBuffer(&mTextPrinter, 23, 2, mTextPixels);
    g = gFontHolder;
    if (g->mFont == 0) {
        h = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            j = &gMenuFontTable[i];
            if (j->mId == 0) {
                h = j;
                break;
            }
        }
        r = new FontData;
        if (r != 0) {
            u8 t = h->mGlyphHeight;
            const char *u = h->mWidthFileName;
            const char *v = h->mGlyphFileName;
            r->mCellWidth = h->mCellWidth;
            r->mGlyphHeight = t;
            InitAndOpenFile(&s, v);
            n = GetFileDataSize(&s);
            r->mGlyphs = (u8 *) AllocBlock(n);
            ReadFileData(&s, r->mGlyphs, 0);
            DC_FlushRange(r->mGlyphs, n);
            OpenCompressibleFile(&s, u);
            n = GetFileDataSize(&s);
            r->mWidths = (u8 *) AllocBlock(n);
            ReadFileData(&s, r->mWidths, 0);
            DC_FlushRange(r->mWidths, n);
            if (IsMissionDetailFontFileOpen(&s) != 0) {
                FS_CloseFile(&s);
            }
        }
        g->mFont = r;
    }
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, b);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    q = mTextPrinter.mPixels;
    LoadBG1CharSub(q, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0x20, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    SetTextColors(&mTextPrinter, 2, 4, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, c);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    q = mTextPrinter.mPixels;
    LoadBG1CharSub(q, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0x5e0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    SetTextColors(&mTextPrinter, 2, 4, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, f);
    mTextPrinter.mPenX = 40;
    PrintText(&mTextPrinter, d);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    q = mTextPrinter.mPixels;
    LoadBG1CharSub(q, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0x9a0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 26, 10, mTextPixels);
    SetTextColors(&mTextPrinter, 1, 5, 0);
    SetTextSpacing(&mTextPrinter, 0, 2);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, e);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    q = mTextPrinter.mPixels;
    LoadBG1CharSub(q, GetBlockOffset(GetBgCharsBlock(&mBg)) + 0xd60, mTextPrinter.mPixelsSize);
    FreeBlock(b);
    FreeBlock(c);
    FreeBlock(d);
    FreeBlock(e);
    FreeBlock(a);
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
                mTitleIcon.mUnk_0e4c = 3;
                mTitleIcon.mUnk_0e50 = 8;
                mTitleIcon.mUnk_0e52 = 0;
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
                mTitleIcon.mUnk_0e4c = 3;
                mTitleIcon.mUnk_0e50 = 8;
                mTitleIcon.mUnk_0e52 = 0;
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

enum Unk02085f24A { Unk02085f24A_0 };

void MenuMissionQuestBase::LoadClientPicture() {
    s32 v;
    u16 h;
    if (mClientPicture == 0) {
        mClientPicture = new SubTextureObj();
    }
    if (mClientPicture->mUnk_54 != 0) {
        func_0208ddd4(mClientPicture);
    }
    v = mMissionId;
    if (v != 0x1000) {
        if (v >= DELIVERY_MISSION_FIRST_ID && v < 0x1040) {
            h = *OFFSET_PTR(u16, OFFSET_PTR(u8, gGameData, (v - DELIVERY_MISSION_FIRST_ID) * 0x56c), 0x74);
        } else {
            MissionData *g = gMissionData;
            s32 k = v - 0x1000;
            if (k < 0) {
                k = 0;
            }
            h = *OFFSET_PTR(u16, OFFSET_PTR(u8, g->mScenarioList, k * 100), 0x5c);
        }
        if (h != 0) {
            func_0208dea0(mClientPicture, (const char *) *OFFSET_PTR(u32, gPlayerData->mCharacterTable, h * 20),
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

void MenuMissionQuestBase::SetMissionBaseObjsParked(s32 a) {
    for (s32 i = 0; i < 2; i++) {
        if (mUnk_54e4[i] != 0) {
            SetObjParked(mUnk_54e4[i], a);
        }
    }
}

s32 MenuMissionQuestBase::GetMissionBaseIconInput(u16 x, u16 y) {
    if (func_0208e8bc(&mMenuIcons) != 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            s32 icon = GetMenuPick(x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (mMenuIcons.mUnk_6c == 0) {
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

MenuMission::MenuMission(const Unk020737c8D &param_1) : MenuMissionQuestBase(param_1) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    s32 z;
    mMessageWindow = 0;
    mState = 0;
    SetMissionId(0);
    mHasMission = HasMission();
    ClearDataFile(&c);
    InitFile(&d);
    if (mBgFile == 0) {
        OpenCompressibleFile(&d, "menubg/menu_mission.dat");
        mBgFile = AllocBlock(GetMissionBaseBufferSize(&d, 1));
        ReadFileData(&d, mBgFile, 0);
        DC_FlushRange(mBgFile, GetFileDataSize(&d));
        LoadDataFileData(&c, mBgFile, GetFileDataSize(&d));
        e = (BgDesc *) FindDataFileEntry(&c, "menu_missionDesc");
        SetBgScreenEntryCount(&mBg, 0x800);
        SetBgScreenMap(&mBg, &mScreenMap);
        InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
        SetupBg(&mBg, e, 5, 0, 0);
    }
    if (mBackBgFile == 0) {
        OpenCompressibleFile(&d, "menubg/menu_mission_b.dat");
        mBackBgFile = AllocBlock(GetMissionBaseBufferSize(&d, 1));
        ReadFileData(&d, mBackBgFile, 0);
        DC_FlushRange(mBackBgFile, GetFileDataSize(&d));
        LoadDataFileData(&c, mBackBgFile, GetFileDataSize(&d));
        e = (BgDesc *) FindDataFileEntry(&c, "menu_mission_bDesc");
        SetBgScreenEntryCount(&mBackBg, 0x400);
        SetBgScreenMap(&mBackBg, &mBackScreenMap);
        InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
        SetupBg(&mBackBg, e, 6, 0, 0);
    }
    SetSubVisiblePlanes(this, 22);
    func_0208e818(&mTitleIcon, data_020ea990[7].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    func_0208e6e0(&mTitleIcon, 22, 21);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 8;
    z = 0;
    mTitleIcon.mUnk_0e52 = z;
    if (IsMissionBaseFileOpen(&d, z)) {
        FS_CloseFile(&d);
    }
}

MenuMission::~MenuMission() {
    MessageWindow *p;
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
        p = mMessageWindow;
        if (p != 0) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
}

s32 MenuMission::UpdateScreen() {
    s32 r;
    UnkStruct_0208fbf8 **q;
    MessageWindow *p;
    switch (mState) {
        case 0:
            if (func_0208e8e8(&mMenuIcons) == 0) {
                if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                    p = mMessageWindow;
                    if (p != 0) {
                        p->MessageWindow::~MessageWindow();
                        ::operator delete(p);
                    }
                }
                func_0208ee58(&mMenuIcons, 10, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 0, 0);
                if (mMissionId == 0x1000 || gMissionState->mRestartScriptId <= 0) {
                    q = &mMenuIcons.mUnk_48[func_0208eac8(&mMenuIcons, 33)];
                    if (*q != 0) {
                        func_0208f674(*q, 0);
                    }
                    if (*q != 0) {
                        func_0208f878(*q, 1);
                    }
                }
            }
            if (IsSubScreenFadeDone(this) != 0) {
                if (func_0208e8bc(&mMenuIcons) != 0) {
                    mState = 2;
                }
            }
            break;
        case 2:
            r = -1;
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                r = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                r = 6;
                mUnk_0014.mCloseRequested = 1;
            } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                r = 6;
            }
            switch (r) {
                case 6:
                    mState = 7;
                    FadeOutMenuScreens(this, 0, 1, 10, 0);
                    mUnk_0014.mUnk_08 = 24;
                    mUnk_0014.mUnk_0a = -32;
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_0004.Play(32);
                    break;
                case 33:
                    mState = 3;
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_0004.Play(31);
                    break;
            }
            break;
        case 3:
            if (func_0208e8e8(&mMenuIcons) == 0) {
                mState = 4;
                mMessageWindow = ShowMessageWithArgs(6, 0x12e0008, 0, 0, 0, 0);
            }
            break;
        case 4:
            if (IsMessageWindowBusy(6) == 0) {
                func_0208ee58(&mMenuIcons, 15, 128, 96, 30, 0);
                mState = 5;
            }
            break;
        case 5:
            r = GetMissionBaseIconInput(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            switch (r) {
                case 14:
                    mState = 6;
                    mUnk_0004.Play(36);
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    gModeMgr->SetRestartScript(0);
                    CloseMessageWindow(6);
                    break;
                case 15:
                    mState = 0;
                    mUnk_0004.Play(37);
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    CloseMessageWindow(6);
                    break;
            }
            break;
        case 6:
            if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != 0) {
                p = mMessageWindow;
                if (p != 0) {
                    p->MessageWindow::~MessageWindow();
                    ::operator delete(p);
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

void MenuMission::SetMissionId(s32 a) {
    mMissionId = GetVariable(gMissionState, 0x1000d1);
    if (mMissionId == 0) {
        mMissionId = 0x1000;
    }
}

s32 MenuMission::HasMission() {
    return FindFlaggedMissionByStatus(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0]) != 0x1000;
}

MenuRangerTest::MenuRangerTest(const Unk020737c8D &param_1) : MenuMissionQuestBase(param_1) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    s32 z;
    SetMissionId(0);
    mHasMission = HasMission();
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_rangertest.dat");
    mBgFile = AllocBlock(GetMissionBaseBufferSize(&d, 1));
    ReadFileData(&d, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_rangertestDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, e, 5, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_rangertest_b.dat");
    mBackBgFile = AllocBlock(GetMissionBaseBufferSize(&d, 1));
    ReadFileData(&d, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBackBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_rangertest_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, e, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    func_0208e818(&mTitleIcon, data_020ea990[26].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 30;
    z = 0;
    mTitleIcon.mUnk_0e52 = z;
    if (IsMissionBaseFileOpen(&d, z)) {
        FS_CloseFile(&d);
    }
}

s32 MenuRangerTest::UpdateScreen() {
    s32 r;
    if (mInputDisabled == 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                r = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (r) {
                    case 14:
                        mChoice = 0;
                        mUnk_0004.Play(36);
                        func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mChoice = 1;
                        mUnk_0004.Play(37);
                        func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                        break;
                }
            }
        }
    }
    return 22;
}

void MenuRangerTest::SetMissionId(s32 a) {
    mMissionId = 0x1000;
}

s32 MenuRangerTest::HasMission() {
    return 1;
}

void MenuRangerTest::PrintDetail() {
    FontHolder *g;
    FontTableRow *e;
    FontTableRow *h;
    s32 i;
    FontData *r;
    CompressibleFile f;
    u32 n;
    u16 *p;
    SetTextBuffer(&mTextPrinter, 23, 2, mTextPixels);
    g = gFontHolder;
    if (g->mFont == 0) {
        e = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            h = &gMenuFontTable[i];
            if (h->mId == 0) {
                e = h;
                break;
            }
        }
        r = new FontData;
        if (r != 0) {
            u8 a = e->mGlyphHeight;
            const char *s = e->mWidthFileName;
            const char *u = e->mGlyphFileName;
            r->mCellWidth = e->mCellWidth;
            r->mGlyphHeight = a;
            InitAndOpenFile(&f, u);
            n = GetFileDataSize(&f);
            r->mGlyphs = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mGlyphs, 0);
            DC_FlushRange(r->mGlyphs, n);
            OpenCompressibleFile(&f, s);
            n = GetFileDataSize(&f);
            r->mWidths = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mWidths, 0);
            DC_FlushRange(r->mWidths, n);
            if (IsRangerTestFontFileOpen(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mFont = r;
    }
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 1, 3, 2);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    Unk02085f24A i12 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = GetKindText(gMessageTextMgr, 12, gTrialData->mTable[i12].mUnk_18 != 0);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, p);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    Unk02085f24A l1 = (Unk02085f24A) mTextPrinter.mPixelsSize;
    LoadBG1CharSub(mTextPrinter.mPixels, 0x20, l1);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    Unk02085f24A i13 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = GetKindText(gMessageTextMgr, 13, gTrialData->mTable[i13].mUnk_1c != 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, p);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    Unk02085f24A l2 = (Unk02085f24A) mTextPrinter.mPixelsSize;
    LoadBG1CharSub(mTextPrinter.mPixels, 0x5e0, l2);
    SetTextBuffer(&mTextPrinter, 15, 2, mTextPixels);
    Unk02085f24A i14 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = GetKindText(gMessageTextMgr, 14, gTrialData->mTable[i14].mUnk_20 != 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, p);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0x9a0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 26, 10, mTextPixels);
    Unk02085f24A i15 = (Unk02085f24A) *OFFSET_PTR(u8, this, 0x30);
    p = GetKindText(gMessageTextMgr, 15, gTrialData->mTable[i15].mUnk_24 != 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, p);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0xd60, mTextPrinter.mPixelsSize);
}

MenuCaptureCompe::MenuCaptureCompe(const Unk020737c8D &param_1) : MenuMissionQuestBase(param_1) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    s32 z;
    SetMissionId(0);
    mHasMission = HasMission();
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_capturecompe.dat");
    mBgFile = AllocBlock(GetMissionBaseBufferSize(&d, 1));
    ReadFileData(&d, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_capturecompeDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, e, 5, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_capturecompe_b.dat");
    mBackBgFile = AllocBlock(GetMissionBaseBufferSize(&d, 1));
    ReadFileData(&d, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBackBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_capturecompe_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, e, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    func_0208e818(&mTitleIcon, data_020ea990[27].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 30;
    z = 0;
    mTitleIcon.mUnk_0e52 = z;
    if (IsMissionBaseFileOpen(&d, z)) {
        FS_CloseFile(&d);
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
    s32 r;
    if (mInputDisabled == 0) {
        if (IsSubScreenFadeDone(this) != 0) {
            r = GetMissionBaseIconInput(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            switch (r) {
                case 14:
                    mChoice = 0;
                    mUnk_0004.Play(36);
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    mChoice = 1;
                    mUnk_0004.Play(37);
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    return 23;
}

void MenuCaptureCompe::SetMissionId(s32 a) {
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
    func_0208e6f4(&mTitleIcon);
    func_0208ea0c(&mMenuIcons);
    if (mTouchDisabled == 0) {
        if (::IsSubScreenFadeDone(this) != 0) {
            r = GetRankingIconInput(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            switch (r) {
                case 14:
                    mChoice = 0;
                    mUnk_0004.Play(36);
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
                case 15:
                    mChoice = 1;
                    mUnk_0004.Play(37);
                    func_0208e938(&mMenuIcons, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    break;
            }
        }
    }
    return func_v6();
}

void MenuRankingBase::StartMenuClose() {
    FadeOutMenuScreens(this, 0, 1, 10, 0);
    if (func_0208e8e8(&mMenuIcons) == 0) {
        func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuRankingBase::IsMenuCloseDone() {
    if (::IsMainScreenFadeDone(this) != 0 && ::IsSubScreenFadeDone(this) != 0 && func_0208e8e8(&mMenuIcons) == 0) {
        return 1;
    }
    return 0;
}

s32 MenuRankingBase::GetMenuPick(s32 a, s32 b) {
    if (func_0208ea70(&mMenuIcons, a, b) == 0) {
        return -1;
    }
}

void MenuRankingBase::OpenMenuIconSet(s32 a) {
    func_0208ee58(&mMenuIcons, 15, 128, 96, 30, 0);
    mChoice = -1;
}

s32 MenuRankingBase::GetRankingIconInput(u16 x, u16 y) {
    if (func_0208e8bc(&mMenuIcons) != 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            s32 icon = GetMenuPick(x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (mMenuIcons.mUnk_6c == 0) {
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

MenuRangerTestRanking::MenuRangerTestRanking(const Unk020737c8D &a) : MenuRankingBase(a) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_rangertest.dat");
    mBgFile = AllocBlock(GetRankingBufferSize(&d, 1));
    ReadFileData(&d, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_rangertestDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, e, 5, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_rangertest_b.dat");
    mBackBgFile = AllocBlock(GetRankingBufferSize(&d, 1));
    ReadFileData(&d, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBackBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_rangertest_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, e, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    func_0208e818(&mTitleIcon, data_020ea990[7].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 30;
    mTitleIcon.mUnk_0e52 = 0;
    func_0208cc78(this, 10);
    if (IsRankingFileOpen(&d)) {
        FS_CloseFile(&d);
    }
}

void MenuRangerTestRanking::NopRankingFirstUpdate() {}

MenuCaptureCompeRanking::MenuCaptureCompeRanking(const Unk020737c8D &a) : MenuRankingBase(a) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_capturecompe.dat");
    mBgFile = AllocBlock(GetRankingBufferSize(&d, 1));
    ReadFileData(&d, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_capturecompeDesc");
    SetBgScreenEntryCount(&mBg, 0x800);
    SetBgScreenMap(&mBg, &mScreenMap);
    InitBg(&mBg, 5, 0x4000, 0x60, 0x800);
    SetupBg(&mBg, e, 5, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_capturecompe_b.dat");
    mBackBgFile = AllocBlock(GetRankingBufferSize(&d, 1));
    ReadFileData(&d, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBackBgFile, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_captureCompe_bDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, &mBackScreenMap);
    InitBg(&mBackBg, 6, 0x1000, 0x80, 0x400);
    SetupBg(&mBackBg, e, 6, 0, 0);
    SetSubVisiblePlanes(this, 22);
    func_0208e818(&mTitleIcon, data_020ea990[7].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 30;
    mTitleIcon.mUnk_0e52 = 0;
    func_0208cc78(this, 10);
    if (IsRankingFileOpen(&d)) {
        FS_CloseFile(&d);
    }
}

void MenuCaptureCompeRanking::NopRankingFirstUpdate() {}

MenuSetUpBase::MenuSetUpBase(const Unk020737c8D &a)
    : MenuPlayerSub(a), mSampleBgFile(0), mBgFile(0), mSampleBg(0), mCreateBg(0), mBgDesc(0), mButtonFile(0),
      mSampleBgIndex(1), mBgIndex(2), mObjFlags(0), mState(0), mInputStep(0), mReturnMenuId(3) {}

MenuSetUpBase::~MenuSetUpBase() {
    s32 i;
    WhitePaletteCursorObj *p;
    Obj *q;
    for (i = 0; i < 5; i++) {
        p = mButtonObjs[i];
        if (p != 0) {
            delete p;
            mButtonObjs[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        q = mMarkObjs[i];
        if (q != 0) {
            delete q;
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
    u8 b;
    u8 a;
    s32 c;
    switch (mInputStep) {
        case 0:
            if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadeDone(this) != 0) {
                a = gGameData->mTextSpeed;
                b = gGameData->mMessageWindowStyle;
                c = 5;
                if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                    c = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
                    c = 4;
                    mUnk_0014.mCloseRequested = 1;
                } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0) {
                    c = 4;
                }
                switch (c) {
                    case 0:
                    case 1:
                    case 2:
                        if (a != c) {
                            gGameData->mTextSpeed = c;
                            mUnk_0004.Play(33);
                            SetSetUpButtonPressed(this, a, 0);
                            SetSetUpButtonPressed(this, c, 1);
                        }
                        break;
                    case 3:
                        mUnk_0004.Play(33);
                        b++;
                        if (b == 11) {
                            b = 1;
                        }
                        SetMessageWindowStyleSetting(b);
                        PrintButtonLabels();
                        func_0208df44(&mButtonObjs[3]->mCursorObj, 2, 2, 3, 0, 0);
                        break;
                    case 4:
                        mUnk_0004.Play(30);
                        mInputStep = 1;
                        mUnk_0014.mUnk_08 = 24;
                        mUnk_0014.mUnk_0a = -32;
                        func_0208df44(&mButtonObjs[4]->mCursorObj, 2, 2, 1, 0, 0);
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
    s32 n = *OFFSET_PTR(u8, gGameData, 2) - 1;
    QueueBgCharsWrapper(&mSampleBg, mSampleBgIndex, mSampleBgDesc->mChars->mData + (n << 8), 0x100, 0);
    QueueBgPaletteWrapper(&mSampleBg, mSampleBgIndex, mSampleBgDesc->mPalette->mData + (n << 5), 0x20);
}

void MenuSetUpBase::SetMessageWindowStyleSetting(u8 style) {
    gGameData->mMessageWindowStyle = style;
    QueueMessageWindowStyleSample();
}

void MenuSetUpBase::PrintBgLabels() {
    FontHolder *g;
    u32 n;
    u32 *a;
    SetTextBuffer(&mTextPrinter, 14, 2, mTextPixels);
    g = LoadSetUpHeadingFont();
    SetTextFont(&mTextPrinter, g->mFont);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 5, 4);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40006));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    a = mTextPrinter.mPixels;
    n = mTextPrinter.mPixelsSize;
    if (mBgIndex == 2) {
        LoadBG2Char(a, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0x7e0, n);
    } else if (mBgIndex == 7) {
        LoadBG3CharSub(a, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0x7e0, n);
    }
    SetTextBuffer(&mTextPrinter, 28, 2, mTextPixels);
    g = LoadSetUpHeadingFont();
    SetTextFont(&mTextPrinter, g->mFont);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 5, 4);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40011));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    a = mTextPrinter.mPixels;
    n = mTextPrinter.mPixelsSize;
    if (mBgIndex == 2) {
        LoadBG2Char(a, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0xb60, n);
    } else if (mBgIndex == 7) {
        LoadBG3CharSub(a, GetBlockOffset(GetBgCharsBlock(&mCreateBg)) + 0xb60, n);
    }
}

void MenuSetUpBase::PrintButtonLabels() {
    u16 k = 0;
    u16 j = 0;
    u16 *e = (u16 *) AllocBlock(200);
    s8 v = gGameData->mMessageWindowStyle;
    s32 i = 0;
    s32 m = 0;
    s32 n = 0;
    s32 o = 0;
    s32 z = 0;
    s32 q = 0;
    s32 r = 0;
    s32 s = 0;
    s32 t = 0;
    for (i = 0; i < 10; i++) {
        SetUpLabel *v1 = &gSetUpLabels[i];
        u32 x = j << 5;
        x &= ~3;
        FontHolder *g;
        s32 w;
        s32 y;
        SetTextBuffer(&mTextPrinter, v1->mWidth, v1->mHeight, (u32 *) (mLabelPixels + x));
        g = LoadSetUpLabelFont(m, n, o, z);
        SetTextFont(&mTextPrinter, g->mFont);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextColors(&mTextPrinter, v1->mTextColor, v1->mSecondColor, v1->mBackColor);
        if (i == 8) {
            AppendNumberAt(AppendMenuMessageAt(r, e, v1->mTextId, r), e, v, 2, 1, 1);
        } else {
            AppendMenuMessageAt(q, e, v1->mTextId, 1);
        }
        SetTextStart(&mTextPrinter, s, s);
        SetTextSpacing(&mTextPrinter, t, 3);
        ClearTextBuffer(&mTextPrinter);
        PrintTextCentered(&mTextPrinter, e);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        w = ((k + 20) << 5) + mButtonObjs[0]->mCursorObj.mCharsVram->mBlock->mStart;
        if (mBgIndex == 2) {
            QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mTextPrinter.mPixels, w,
                              mTextPrinter.mPixelsSize);
        } else if (mBgIndex == 7) {
            QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) mTextPrinter.mPixels, w,
                              mTextPrinter.mPixelsSize);
        }
        y = v1->mWidth * v1->mHeight;
        k = k + y;
        j = j + y;
        if (i == 2) {
            k += 18;
        }
        if (i == 5 || i == 8) {
            k += 24;
        }
    }
    FreeBlock(e);
}

static inline BOOL IsSetUpFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetSetUpBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void MenuSetUpBase::CreateButtons() {
    DataFile c;
    CompressibleFile d;
    s32 i;
    u8 e = 1;
    s32 f = TOUCH_AREA_AT_OBJ;
    s32 g = -2;
    s32 h = TOUCH_AREA_AT_OBJ;
    s32 j = TOUCH_AREA_AT_OBJ;
    s32 k = 0;
    WhitePaletteCursorObj **q;
    WhitePaletteCursorObj *p;
    u8 *r;
    u8 v;
    if (mButtonFile == 0) {
        ClearDataFile(&c);
        InitFile(&d);
        OpenCompressibleFile(&d, "menu/icon_create.dat");
        mButtonFile = AllocBlock(GetSetUpBufferSize(&d, 1));
        ReadFileData(&d, mButtonFile, 0);
        DC_FlushRange(mButtonFile, GetFileDataSize(&d));
        LoadDataFileData(&c, mButtonFile, GetFileDataSize(&d));
        r = GetDataFileEntry(&c, 0);
        p = new WhitePaletteCursorObj(mObjFlags | 0x800);
        q = &mButtonObjs[0];
        *q = p;
        func_0208e074(&(*q)->mCursorObj, r, 2, 2, 4, 1, 0);
        func_0208e020(&(*q)->mCursorObj, 0);
        SetCursorObjAnim(&(*q)->mCursorObj, 3);
        func_0208e140(&(*q)->mCursorObj, 102, 56);
        func_0208df64(&(*q)->mCursorObj, 2, 2, 10);
        SetTouchObjArea(&(*q)->mCursorObj, 1, -2, -2, 34, 18);
        i = 1;
        (*q)->mCursorObj.mTouchEnabled = i;
        for (; i < 5; i++) {
            p = new WhitePaletteCursorObj(mButtonObjs[0]->mCursorObj);
            mButtonObjs[i] = p;
            q = &mButtonObjs[i];
            func_0208e020(&(*q)->mCursorObj, 0);
            if (i < 3) {
                SetCursorObjAnim(&(*q)->mCursorObj, i + 3);
            } else {
                SetCursorObjAnim(&(*q)->mCursorObj, i + 5);
            }
            (*q)->mCursorObj.mTouchEnabled = e;
            if (i < 3) {
                func_0208df64(&(*q)->mCursorObj, 2, 2, 10);
                func_0208e140(&(*q)->mCursorObj, i * 45 + 102, 56);
                SetTouchObjArea(&(*q)->mCursorObj, f, g, g, 34, 18);
            } else {
                func_0208df64(&(*q)->mCursorObj, 2, 2, 11);
                if (i == 3) {
                    func_0208e140(&(*q)->mCursorObj, 102, 90);
                    SetTouchObjArea(&(*q)->mCursorObj, h, g, g, 66, 18);
                } else if (i == 4) {
                    func_0208e140(&(*q)->mCursorObj, 170, 120);
                    SetTouchObjArea(&(*q)->mCursorObj, j, g, g, 66, 18);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            mMarkObjs[i] = new (::operator new(0x4c)) Obj(mButtonObjs[0]->mCursorObj);
            SetObjParked(mMarkObjs[i], k);
            SetObjAnim(mMarkObjs[i], i * 2);
            SetObjPosition(mMarkObjs[i], 21, i * 34 + 59);
        }
        PrintButtonLabels();
        if (IsSetUpFileOpen(&d) != 0) {
            FS_CloseFile(&d);
        }
    }
    v = gGameData->mTextSpeed;
    for (i = 0; i < 5; i++) {
        if (i == v) {
            SetSetUpButtonPressed(this, i, 1);
        } else {
            SetSetUpButtonPressed(this, i, 0);
        }
    }
}

void SetSetUpButtonPressed(MenuSetUpBase *menu, s32 button, s32 pressed) {
    if (pressed != 0) {
        func_0208df44(&menu->mButtonObjs[button]->mCursorObj, 2, 2, 3, 1, 1);
    } else {
        func_0208df3c(&menu->mButtonObjs[button]->mCursorObj, 0);
        ClearCursorObjRestorePaletteOffset(&menu->mButtonObjs[button]->mCursorObj);
        func_0208df34(&menu->mButtonObjs[button]->mCursorObj, 0);
    }
}

s32 MenuSetUpBase::GetMenuPick(s32 a, s32 b) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        for (i = 0; i < 5; i++) {
            if (IsPointInTouchArea(&mButtonObjs[i]->mCursorObj, a, b) != 0) {
                return i;
            }
        }
    }
    return -1;
}

MenuSetUp::MenuSetUp(const Unk020737c8D &a) : MenuSetUpBase(a) {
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
    DataFile c;
    CompressibleFile d;
    ClearDataFile(&c);
    InitFile(&d);
    QueueCallThreeArgs(gCallQueue, 39, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 74, 1, 0, 1, 4);
    OpenCompressibleFile(&d, "menubg/menu_create.dat");
    mBgFile = AllocBlock(GetSetUpBufferSize(&d, 1));
    ReadFileData(&d, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBgFile, GetFileDataSize(&d));
    mBgDesc = (BgDesc *) FindDataFileEntry(&c, "menu_createDesc");
    SetBgScreenEntryCount(&mCreateBg, 0x800);
    SetBgScreenMap(&mCreateBg, mScreenMap);
    InitBg(&mCreateBg, mBgIndex, 0x2200, 64, 0x800);
    SetupBg(&mCreateBg, mBgDesc, mBgIndex, 0, 0);
    if (IsSetUpFileOpen(&d) != 0) {
        FS_CloseFile(&d);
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
            func_0208cc78(this, 10);
            mState = 4;
            break;
        case 4:
            return UpdateSetUpButtons();
    }
    return 21;
}

void MenuSetUp::LoadSetUpBgs() {
    DataFile c;
    CompressibleFile d;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_create2.dat");
    mSampleBgFile = AllocBlock(GetSetUpBufferSize(&d, 1));
    ReadFileData(&d, mSampleBgFile, 0);
    DC_FlushRange(mSampleBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mSampleBgFile, GetFileDataSize(&d));
    mSampleBgDesc = (BgDesc *) FindDataFileEntry(&c, "menu_create2Desc");
    mSampleBgDesc->mPalette->mSize = 32;
    SetBgScreenEntryCount(&mSampleBg, 0x400);
    SetBgScreenMap(&mSampleBg, mSampleScreenMap);
    InitBg(&mSampleBg, mSampleBgIndex, 0x1000, 32, 0x400);
    SetupBg(&mSampleBg, mSampleBgDesc, mSampleBgIndex, 0, 0);
    ActivateBgHandle(*this);
    QueueMessageWindowStyleSample();
    CreateButtons();
    if (IsSetUpFileOpen(&d) != 0) {
        FS_CloseFile(&d);
    }
}

MenuSetUpSub::MenuSetUpSub(const Unk020737c8D &a) : MenuSetUpBase(a) {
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
            func_0208cc78(this, 10);
            mState = 4;
            break;
        case 4:
            return UpdateSetUpButtons();
    }
    return 21;
}

void MenuSetUpSub::LoadSetUpSubBgs() {
    DataFile c;
    CompressibleFile d;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "menubg/menu_create2.dat");
    mSampleBgFile = AllocBlock(GetSetUpBufferSize(&d, 1));
    ReadFileData(&d, mSampleBgFile, 0);
    DC_FlushRange(mSampleBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mSampleBgFile, GetFileDataSize(&d));
    mSampleBgDesc = (BgDesc *) FindDataFileEntry(&c, "menu_create2Desc");
    mSampleBgDesc->mPalette->mSize = 32;
    SetBgScreenEntryCount(&mSampleBg, 0x400);
    SetBgScreenMap(&mSampleBg, mSampleScreenMap);
    InitBg(&mSampleBg, mSampleBgIndex, 0x1000, 32, 0x400);
    SetupBg(&mSampleBg, mSampleBgDesc, mSampleBgIndex, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_create.dat");
    mBgFile = AllocBlock(GetSetUpBufferSize(&d, 1));
    ReadFileData(&d, mBgFile, 0);
    DC_FlushRange(mBgFile, GetFileDataSize(&d));
    LoadDataFileData(&c, mBgFile, GetFileDataSize(&d));
    mBgDesc = (BgDesc *) FindDataFileEntry(&c, "menu_createDesc");
    SetBgScreenEntryCount(&mCreateBg, 0x800);
    SetBgScreenMap(&mCreateBg, mScreenMap);
    InitBg(&mCreateBg, mBgIndex, 0x2200, 64, 0x800);
    SetupBg(&mCreateBg, mBgDesc, mBgIndex, 0, 0);
    QueueMessageWindowStyleSample();
    CreateButtons();
    if (IsSetUpFileOpen(&d) != 0) {
        FS_CloseFile(&d);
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
            return 1;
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
            return 1;
        }
    }
    if (IsSetUpFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
    return 0;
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

MenuPokemonBase::MenuPokemonBase(const Unk020737c8D &a)
    : MenuBase(a), mUnk_5028(0), mMesBgFile(0), mListBgFile(0), mBackBgFile(0), mUnk_5038(0), mMesBg(0), mListBg(0),
      mBackBg(0), mMenuIcons(0, 6), mChoice(-1), mFirstDrawPending(1), mChoiceOpen(0) {
    SetSubVisiblePlanes(this, 23);
    func_0208cc78(this, 10);
}

MenuPokemonBase::~MenuPokemonBase() {
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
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
    func_0208ea0c(&mMenuIcons);
    func_0208e6f4(&mTitleIcon);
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

s32 MenuPokemonBase::GetMenuPick(s32 a, s32 b) {
    s32 r = func_0208ea70(&mMenuIcons, a, b);
    if (r == 0) {
        r = -1;
    }
    return r;
}

void MenuPokemonBase::OpenMenuIconSet(s32 a) {
    if (a == 15) {
        func_0208ee58(&mMenuIcons, a, 128, 96, 30, 0);
    } else {
        func_0208ee58(&mMenuIcons, a, 128, 96, 0, 0);
    }
    mChoice = -1;
    mChoiceOpen = 1;
}

void MenuPokemonBase::CloseMenuIconSet(s32 a) {
    func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
}

MenuPokemon::MenuPokemon(const Unk020737c8D &a, s32 b, s32 c)
    : MenuPokemonBase(a), mReleaseIconFile(0), mWazaIconFile(0), mMenuId(b), mReturnMenuId(c), mYesNoIcons(0, 2),
      mActionIcons(0, 1), mShownCount(-1), mShownLimit(-1), mSpeciesNo(0), mSpecies(0), mNextSpeciesNo(214),
      mNextSpecies(236), mScrollX(0x100), mScrollState(1), mState(0) {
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
    func_0208e818(&mTitleIcon, data_020ea990[3].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    if (mMenuId == 13) {
        gModeMgr->RequestRemoveMember(0, 0);
    }
    if (mMenuId == 16) {
        OpenMenuIconSet(12);
    }
    OpenLineScrollSplit(gLineScrollMgr, 16);
    func_0208cc78(this, 10);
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
    if (func_0208e8e8(&mMenuIcons)) {
        func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuPokemon::IsMenuCloseDone() {
    return IsSubScreenFadedOut(this);
}

void MenuPokemon::OpenMenuIconSet(s32 a) {
    s32 i;
    switch (a) {
        case 12:
            i = func_0208eac8(&mMenuIcons, 24);
            if (i == -1) {
                func_0208ee58(&mMenuIcons, 12, 0x116, -24, 0, 0);
            } else {
                ReopenPokemonMenuIcon(&mMenuIcons, i, 0x2000);
            }
            mChoice = -1;
            break;
        case 15:
            func_0208ee58(&mYesNoIcons, 15, 128, 96, 30, 0);
            mChoice = -1;
            break;
        case 13:
            i = func_0208eac8(&mActionIcons, 13);
            if (i == -1) {
                func_0208ee58(&mActionIcons, 13, 128, 96, 0, 0);
            } else {
                ReopenPokemonMenuIcon(&mActionIcons, i, 0x5000);
            }
            mChoice = -1;
            break;
        case 18:
            i = func_0208eac8(&mActionIcons, 34);
            if (i == -1) {
                func_0208ee58(&mActionIcons, 18, 128, 96, 0, 0);
            } else {
                ReopenPokemonMenuIcon(&mActionIcons, i, 0x5000);
            }
            mChoice = -1;
            break;
    }
}

enum Unk0208339cA { Unk0208339cA_0 };
enum Unk0208339cB { Unk0208339cB_0 };

void MenuPokemon::CloseMenuIconSet(s32 a) {
    switch (a) {
        case 12:
            func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            func_0208e938(&mYesNoIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 13:
        case 18:
            func_0208e938(&mActionIcons, 0, 6, 6, 2, 10, 5);
            break;
    }
}

s32 MenuPokemon::GetMenuPick(s32 a, s32 b) {
    if (func_0208e8e8(&mMenuIcons)) {
        s32 r = func_0208ea70(&mMenuIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mYesNoIcons)) {
        s32 r = func_0208ea70(&mYesNoIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mActionIcons)) {
        s32 r = func_0208ea70(&mActionIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

s32 MenuPokemon::UpdateScreen() {
    s32 i;
    func_0208ea0c(&mYesNoIcons);
    func_0208ea0c(&mActionIcons);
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
                    mTitleIcon.mUnk_0e4c = 3;
                    mTitleIcon.mUnk_0e50 = 8;
                    mTitleIcon.mUnk_0e52 = 0;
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
            i = -1;
            if (func_0208e8e8(&mYesNoIcons)) {
                i = GetPokemonIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (i) {
                    case 14:
                        mChoice = 0;
                        mUnk_0004.Play(36);
                        func_0208e938(&mYesNoIcons, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mChoice = 1;
                        mUnk_0004.Play(37);
                        func_0208e938(&mYesNoIcons, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        break;
                }
            } else {
                if (func_0208e8bc(&mMenuIcons)) {
                    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                        i = func_0208ea70(&mMenuIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    } else if (GetPressedKeys(&gInputMgr->mInput) & 8) {
                        i = 24;
                        mUnk_0014.mCloseRequested = 1;
                    } else if (GetPressedKeys(&gInputMgr->mInput) & 2) {
                        i = 24;
                    }
                    if (i != -1 && i == 24) {
                        mChoice = 8;
                        mUnk_0004.Play(32);
                        func_0208e938(&mMenuIcons, (signed char) (u8) i, 6, 6, 2, 10, 5);
                        if (mMenuId == 16) {
                            mState = 4;
                            StartMenuClose();
                        }
                    }
                }
                if (func_0208e8bc(&mActionIcons)) {
                    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                        i = func_0208ea70(&mActionIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                        switch (i) {
                            case 13:
                                mChoice = 6;
                                mUnk_0004.Play(35);
                                func_0208e938(&mActionIcons, (signed char) (u8) i, 6, 6, 2, 10, 5);
                                break;
                            case 34:
                                mChoice = 0;
                                mUnk_0004.Play(35);
                                func_0208e938(&mActionIcons, (signed char) (u8) i, 6, 6, 2, 10, 5);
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
                mUnk_0014.mUnk_08 = 24;
                mUnk_0014.mUnk_0a = -32;
                return mReturnMenuId;
            }
            break;
    }
    return mMenuId;
}

void MenuPokemon::LoadBgs() {
    DataFile u;
    CompressibleFile f;
    BgDesc *b;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock(GetPokemonMenuBufferSize(&f, 1));
    ReadFileData(&f, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mMesBgFile, GetFileDataSize(&f));
    b = (BgDesc *) FindDataFileEntry(&u, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 32, 0x400);
    SetupBg(&mMesBg, b, 4, 0, 0);
    OpenCompressibleFile(&f, "menubg/poke_menu.dat");
    mListBgFile = AllocBlock(GetPokemonMenuBufferSize(&f, 1));
    ReadFileData(&f, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mListBgFile, GetFileDataSize(&f));
    b = (BgDesc *) FindDataFileEntry(&u, "poke_menuDesc");
    b->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 64, 0x800);
    SetupBg(&mListBg, b, 5, 0, 0);
    OpenCompressibleFile(&f, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock(GetPokemonMenuBufferSize(&f, 1));
    ReadFileData(&f, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mBackBgFile, GetFileDataSize(&f));
    b = (BgDesc *) FindDataFileEntry(&u, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 128, 0x400);
    SetupBg(&mBackBg, b, 6, 0, 0);
    if (IsPokemonMenuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemon::PrintProfile() {
    u16 *b = (u16 *) AllocBlock(200);
    s32 i = FindZukanPokemonEntry(&mZukanList, mSpeciesNo);
    u32 *p;
    u16 *t;
    s32 r;
    FontHolder *g;
    SetTextBuffer(&mTextPrinter, 16, 2, &mTextPixels);
    g = gFontHolder;
    LoadPokemonMenuFontHolder(g);
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    AppendNumberAt(AppendMenuMessageAt(AppendMenuMessageAt(0, b, 0xd40073, 0), b, 0xd4007e, 0), b, i, 3, 1, 1);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, b);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
    p = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, p + 0x100);
    ClearTextBuffer(&mTextPrinter);
    t = GetKindText(gMessageTextMgr, 22, 0xd40079);
    PrintText(&mTextPrinter, t);
    mTextPrinter.mPenX = 75;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mUnk_0014.mDetailsHidden == 0) {
        Unk0208339cA k1 = (Unk0208339cA) mSpecies;
        t = GetKindText(gMessageTextMgr, 22,
                        gTypeNameTextIds[gPokemonDataTable->mEntries[(s32) k1].mRecord->mTypeIndex]);
        PrintText(&mTextPrinter, t);
    } else {
        t = GetKindText(gMessageTextMgr, 22, 0xd40070);
        PrintText(&mTextPrinter, t);
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
    p = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, p + 0x200);
    ClearTextBuffer(&mTextPrinter);
    t = GetKindText(gMessageTextMgr, 22, 0xd40075);
    PrintText(&mTextPrinter, t);
    if (IsZukanEntrySeenOnly(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 ||
        mUnk_0014.mDetailsHidden == 1) {
        mTextPrinter.mPenX = 75;
        t = GetKindText(gMessageTextMgr, 22, 0xd40070);
        PrintText(&mTextPrinter, t);
    } else if (mSpecies != 0 && gPokemonDataTable->mEntries[mSpecies].mRecord->mFieldParams->mWazaKind == 0) {
        mTextPrinter.mPenX = 75;
        t = GetKindText(gMessageTextMgr, 22, 0xd40056);
        PrintText(&mTextPrinter, t);
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
    p = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, p + 0x300);
    ClearTextBuffer(&mTextPrinter);
    t = GetKindText(gMessageTextMgr, 22, 0xd40076);
    PrintText(&mTextPrinter, t);
    mTextPrinter.mPenX = 75;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mUnk_0014.mDetailsHidden == 0) {
        Unk0208339cB k2 = (Unk0208339cB) mSpecies;
        AppendMenuMessageAt(
            0, b, gLineTypeTextIds[gPokemonDataTable->mEntries[(s32) k2].mRecord->mCaptureParams->mLineType], 1);
        PrintText(&mTextPrinter, b);
    } else {
        t = GetKindText(gMessageTextMgr, 22, 0xd40070);
        PrintText(&mTextPrinter, t);
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
    p = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 10, 2, p + 0x400);
    if (mUnk_0014.mDetailsHidden == 0) {
        t = GetPokemonName(gMessageTextMgr, (u16) mSpeciesNo, 0);
    } else {
        t = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1fa0, mTextPrinter.mPixelsSize);
    FreeBlock(b);
}

static inline void ReopenPokemonMenuIcon(UnkStruct_0208eebc *group, s32 index, s32 startScale) {
    UnkStruct_0208fbf8 **slot = &group->mUnk_48[index];
    UnkStruct_0208fbf8 *icon = group->mUnk_48[index];
    if (icon != 0 && icon->mUnk_0cc1 == 1) {
        icon->mUnk_0ca0 = 1;
    }
    if (*slot != 0) {
        func_0208f7d4(*slot, 8, 0);
    }
    if (*slot != 0) {
        func_0208f878(*slot, 0);
    }
    if (*slot != 0) {
        func_0208f848(*slot, 1);
    }
    if (*slot != 0) {
        func_0208f724(*slot, 0x100);
    }
    if (*slot != 0) {
        func_0208f75c(*slot, startScale, 0x1000, -0x800);
    }
}

void MenuPokemon::PrintDescription() {
    u16 *b = (u16 *) AllocBlock(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    FontHolder *g;
    SetTextBuffer(&mTextPrinter, 15, 2, &mUnk_11d0 + 0x3d);
    g = gFontHolder;
    LoadPokemonMenuFontHolder(g);
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    t = GetKindText(gMessageTextMgr, 22, 0xd40014);
    PrintText(&mTextPrinter, t);
    r = AppendPokemonLimitCount(this, 0, b);
    r = AppendMenuMessageAt(r, b, 0xd40015, 0);
    AppendMenuMessageAt(AppendNumberAt(r, b, GetMenuLimitExceptPartner(this), 1, 0, 0), b, 0xd40016, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, b);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    r = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 32;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q, r);
    p = &mUnk_11d0 + 0x3d;
    SetTextBuffer(&mTextPrinter, 28, 5, p + 0xf0);
    g = gFontHolder;
    LoadPokemonMenuFontHolder(g);
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mUnk_0014.mDetailsHidden == 0) {
        t = GetKindText(gMessageTextMgr, 20, mSpeciesNo);
    } else {
        t = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    r = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q, r);
    FreeBlock(b);
}

void MenuPokemon::UpdateObjPositions() {
    Unk02082178A s;
    s32 i;
    u8 j;
    for (j = 0; j < 3; j++) {
        if (mWazaIconObjs[j] != 0) {
            SetObjPosition(mWazaIconObjs[j], (j * 16 + 194) - mScrollX, 88);
        }
    }
    if (mSpeciesNo != 0) {
        i = FindZukanPokemonEntry(&mZukanList, mSpeciesNo);
        if (i != -1) {
            s = ((Unk02082178A *) mZukanList.mPokemonEntries)[i];
            func_020701d0(data_020f4724, (s.mUnk_00[5] + 67 - mScrollX) & 0x1ff, s.mUnk_00[6] + 114);
        } else {
            func_020701d0(data_020f4724, (67 - mScrollX) & 0x1ff, 114);
        }
    }
}

void MenuPokemon::ShowPicture() {
    if (mState != 4) {
        func_02070578(data_020f4724, mSpeciesNo, 0);
    }
}

void MenuPokemon::SetupWazaIcons() {
    DataFile u;
    CompressibleFile f;
    u8 *t;
    u8 i;
    s32 j;
    s32 r;
    s32 n;
    s32 k;
    ClearDataFile(&u);
    InitFile(&f);
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&f, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock(GetPokemonMenuBufferSize(&f, 1));
        ReadFileData(&f, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&f));
        LoadDataFileData(&u, mWazaIconFile, GetFileDataSize(&f));
        t = GetDataFileEntry(&u, 0);
        mWazaIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], t, 4, 1);
        for (i = 1; i < 3; i++) {
            mWazaIconObjs[i] = new Obj(*mWazaIconObjs[0]);
        }
    }
    r = -1;
    if (mSpecies != 0) {
        r = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[mSpecies].mRecord->mFieldParams->mWazaKind);
    }
    if (r != -1 && mUnk_0014.mDetailsHidden == 0 &&
        IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1) {
        n = GetWazaIconCount(gPokemonDataTable, mSpecies);
        k = 0;
        for (j = 0; j < 3; j++) {
            if (j < n) {
                SetObjPosition(mWazaIconObjs[j], (j * 16 + 194) - mScrollX, 88);
                SetObjAnim(mWazaIconObjs[j], r);
                RewindObjAnim(mWazaIconObjs[j]);
                SetObjParked(mWazaIconObjs[j], k);
            } else {
                SetObjParked(mWazaIconObjs[j], 1);
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            SetObjParked(mWazaIconObjs[j], 1);
        }
    }
    if (IsPokemonMenuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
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

enum Unk02081964A { Unk02081964A_0 };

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

void MenuPokemon::RequestMenuPokemonChange(s32 a, s32 b) {
    mNextSpecies = a;
    mNextSpeciesNo = b;
}

enum Unk02081964B { Unk02081964B_0 };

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
                menu->mTitleIcon.mUnk_0e4c = 3;
                menu->mTitleIcon.mUnk_0e50 = 8;
                menu->mTitleIcon.mUnk_0e52 = 0;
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
    menu->mTitleIcon.mUnk_0e4c = 4;
    menu->mTitleIcon.mUnk_0e50 = 8;
    menu->mTitleIcon.mUnk_0e52 = 0;
    OpenLineScrollSplit(gLineScrollMgr, 16);
}

s32 GetPokemonIconInput(MenuPokemon *menu, s32 x, s32 y) {
    s32 icon;
    if (func_0208e8bc(&menu->mYesNoIcons)) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            icon = func_0208ea70(&menu->mYesNoIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mYesNoIcons.mUnk_6c == 0) {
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

MenuPokemonTap::MenuPokemonTap(const Unk020737c8D &a, s32 b) : MenuPokemonBase(a) {
    s32 i;
    mNoPictureIconFile = 0;
    mWazaIconFile = 0;
    mNoPictureIconObj = 0;
    mMenuId = b;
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
    func_0208e818(&mTitleIcon, data_020ea990[3].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 8;
    mTitleIcon.mUnk_0e52 = 0;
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
    if (func_0208e8e8(&mMenuIcons)) {
        func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
}

s32 MenuPokemonTap::IsMenuCloseDone() {
    if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadedOut(this) != 0 && func_0208e8e8(&mMenuIcons) == 0) {
        return 1;
    }
    return 0;
}

void MenuPokemonTap::OpenMenuIconSet(s32 a) {
    if (func_0208e8e8(&mMenuIcons)) {
        func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    }
    mChoice = -1;
    mChoiceOpen = 1;
    mState = 1;
}

void MenuPokemonTap::CloseMenuIconSet(s32 a) {
    func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
    mState = 0;
}

s32 MenuPokemonTap::UpdateScreen() {
    s32 r;
    switch (mState) {
        case 0:
            if (func_0208e8e8(&mMenuIcons) == 0) {
                mChoiceOpen = 0;
            }
            break;
        case 1:
            if (IsSubScreenFadeDone(this) != 0) {
                if (func_0208e8e8(&mMenuIcons) == 0) {
                    func_0208ee58(&mMenuIcons, 15, mUnk_0014.mUnk_04, mUnk_0014.mUnk_06, 30, 0);
                } else {
                    r = GetPokemonTapIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    switch (r) {
                        case 14:
                            mChoice = 0;
                            mUnk_0004.Play(36);
                            func_0208e938(&mMenuIcons, (s8) (u8) r, 6, 6, 2, 10, 5);
                            FadeOutMenuScreens(this, 0, 1, 10, 0);
                            gModeMgr->StopMenuTint(0);
                            data_020f4724->mYesChosen = 1;
                            mState = 2;
                            break;
                        case 15:
                            mChoice = 1;
                            mUnk_0004.Play(37);
                            func_0208e938(&mMenuIcons, (s8) (u8) r, 6, 6, 2, 10, 5);
                            FadeOutMenuScreens(this, 0, 1, 10, 0);
                            mState = 2;
                            break;
                    }
                }
            }
            break;
        case 2:
            if (func_0208e8e8(&mMenuIcons) == 0) {
                mChoiceOpen = 0;
                mState = 3;
            }
            break;
        case 3:
            if (IsMenuCloseDone() != 0) {
                mUnk_0014.mUnk_08 = 24;
                mUnk_0014.mUnk_0a = -32;
                return 2;
            }
            break;
    }
    return mMenuId;
}

void MenuPokemonTap::LoadBgs() {
    DataFile u;
    CompressibleFile f;
    u8 *q;
    s32 m = 1;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mMesBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 0x20, 0x400);
    SetupBg(&mMesBg, (BgDesc *) q, 4, 0, 0);
    OpenCompressibleFile(&f, "menubg/poke_menu.dat");
    mListBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mListBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "poke_menuDesc");
    ((BgDesc *) q)->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 0x40, 0x800);
    SetupBg(&mListBg, (BgDesc *) q, 5, 0, 0);
    OpenCompressibleFile(&f, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mBackBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 0x80, 0x400);
    SetupBg(&mBackBg, (BgDesc *) q, 6, 0, 0);
    if (IsPokemonTapFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemonTap::PrintProfile() {
    u32 *buf;
    u16 *r = (u16 *) AllocBlock(200);
    s32 e = FindZukanPokemonEntry(&mZukanList, mSpeciesNo);
    FontHolder *g;
    Unk02081964B k;
    u16 *t;
    s32 z;
    SetTextBuffer(&mTextPrinter, 16, 2, &mTextPixels);
    g = gFontHolder;
    LoadPokemonTapFontHolder(g);
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    z = AppendMenuMessageAt(0, r, 0xd40073, 0);
    if (mUnk_0014.mDetailsHidden == 0) {
        AppendNumberAt(AppendMenuMessageAt(z, r, 0xd4007e, 0), r, e, 3, 1, 1);
    } else {
        AppendMenuMessageAt(z, r, 0xd40070, 1);
    }
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, r);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 16, 2, buf + 0x100);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40079));
    mTextPrinter.mPenX = 75;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mUnk_0014.mDetailsHidden == 0) {
        k = (Unk02081964B) mSpecies;
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22,
                                             gTypeNameTextIds[gPokemonDataTable->mEntries[k].mRecord->mTypeIndex]));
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
        mUnk_0014.mDetailsHidden == 1) {
        mTextPrinter.mPenX = 75;
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40070));
    } else {
        k = (Unk02081964B) mSpecies;
        if (gPokemonDataTable->mEntries[k].mRecord->mFieldParams->mWazaKind == 0) {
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
        mUnk_0014.mDetailsHidden == 0) {
        k = (Unk02081964B) mSpecies;
        AppendMenuMessageAt(0, r, gLineTypeTextIds[gPokemonDataTable->mEntries[k].mRecord->mCaptureParams->mLineType],
                            1);
        PrintText(&mTextPrinter, r);
    } else {
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40070));
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 10, 2, buf + 0x400);
    if (mUnk_0014.mDetailsHidden == 0) {
        t = GetPokemonName(gMessageTextMgr, (u16) mSpeciesNo, 0);
    } else {
        t = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1fa0, mTextPrinter.mPixelsSize);
    FreeBlock(r);
}

void MenuPokemonTap::PrintDescription() {
    u16 *b = (u16 *) AllocBlock(200);
    u32 *p;
    u16 *t;
    s32 r;
    s32 q;
    FontHolder *g;
    SetTextBuffer(&mTextPrinter, 15, 2, &mUnk_11d0 + 0x3d);
    ClearTextBuffer(&mTextPrinter);
    t = GetKindText(gMessageTextMgr, 22, 0xd40014);
    PrintText(&mTextPrinter, t);
    r = AppendPokemonLimitCount(this, 0, b);
    r = AppendMenuMessageAt(r, b, 0xd40015, 0);
    AppendMenuMessageAt(AppendNumberAt(r, b, GetMenuLimitExceptPartner(this), 1, 0, 0), b, 0xd40016, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, b);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    r = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 32;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q, r);
    p = &mUnk_11d0 + 0x3d;
    SetTextBuffer(&mTextPrinter, 28, 5, p + 0xf0);
    g = gFontHolder;
    LoadPokemonTapFontHolder(g);
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1 &&
        mUnk_0014.mDetailsHidden == 0) {
        t = GetKindText(gMessageTextMgr, 20, mSpeciesNo);
    } else {
        t = GetKindText(gMessageTextMgr, 22, 0xd40070);
    }
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    r = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0;
    QueueCallThreeArgs(gCallQueue, 111, (s32) mTextPrinter.mPixels, q, r);
    FreeBlock(b);
}

void MenuPokemonTap::ShowPicture() {
    if (mUnk_0014.mDetailsHidden != 0) {
        func_0207018c(data_020f4724, 1);
        SetObjParked(mNoPictureIconObj, 0);
    } else {
        func_02070578(data_020f4724, mSpeciesNo, 0);
        SetObjParked(mNoPictureIconObj, 1);
    }
}

void MenuPokemonTap::SetupWazaIcons() {
    DataFile u;
    CompressibleFile f;
    u8 *q;
    s32 m = 1;
    s32 k = 0;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    ClearDataFile(&u);
    InitFile(&f);
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&f, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
        ReadFileData(&f, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&f));
        LoadDataFileData(&u, mWazaIconFile, GetFileDataSize(&f));
        q = GetDataFileEntry(&u, 0);
        mWazaIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], q, 4, 1);
        for (j = 1; j < 3; j++) {
            mWazaIconObjs[j] = new Obj(*mWazaIconObjs[0]);
        }
    }
    Unk02081964A h = (Unk02081964A) mSpecies;
    e = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[h].mRecord->mFieldParams->mWazaKind);
    if (e != -1 && mUnk_0014.mDetailsHidden == 0 &&
        IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mSpeciesNo) == 1) {
        n = GetWazaIconCount(gPokemonDataTable, mSpecies);
        for (i = 0; i < 3; i++) {
            if (i < n) {
                SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
                SetObjAnim(mWazaIconObjs[i], e);
                RewindObjAnim(mWazaIconObjs[i]);
                SetObjParked(mWazaIconObjs[i], k);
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
        OpenCompressibleFile(&f, "menu/icon_unknown.dat");
        mNoPictureIconFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
        ReadFileData(&f, mNoPictureIconFile, 0);
        DC_FlushRange(mNoPictureIconFile, GetFileDataSize(&f));
        LoadDataFileData(&u, mNoPictureIconFile, GetFileDataSize(&f));
        q = GetDataFileEntry(&u, 0);
        mNoPictureIconObj = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mNoPictureIconObj, q, 1, 1);
        RewindObjAnim(mNoPictureIconObj);
        SetObjPriority(mNoPictureIconObj, 1);
        SetObjPosition(mNoPictureIconObj, 0, 210);
        SetObjParked(mNoPictureIconObj, 1);
    }
    if (IsPokemonTapFileOpen(&f) != 0) {
        FS_CloseFile(&f);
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

enum Unk0207fbd0A { Unk0207fbd0A_0 };
enum Unk0207fbd0B { Unk0207fbd0B_0 };
enum Unk0207fbd0C { Unk0207fbd0C_0 };

void MenuPokemonTap::UpdateObjPositions() {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
        }
    }
    e = FindZukanPokemonEntry(&mZukanList, mUnk_0014.mEntryNo);
    if (e != -1) {
        v = ((Unk0207fe9cA *) mZukanList.mPokemonEntries)[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
    if (mNoPictureIconObj != 0) {
        SetObjPosition(mNoPictureIconObj, 65, 80);
    }
}

void MenuPokemonTap::SetupSpeciesNo() {
    s32 n;
    s32 i;
    s32 k;
    func_0208c9d4(this, 0);
    if (mMenuId == 14) {
        n = CountPokemonMembers(gGameData->mParties);
        for (i = 0; i < n; i++) {
            if (CountPokemonMembers(gGameData->mParties) != 0) {
                k = gGameData->mParties[0].mMembers[mUnk_0040].mData.mRecord.mPokemon.mSpecies;
            } else {
                k = 0;
            }
            if (mUnk_0014.mEntryNo == gPokemonDataTable->mEntries[k].mRecord->mSpeciesNo) {
                break;
            }
            func_0208c9d4(this, 1);
        }
        if (CountPokemonMembers(gGameData->mParties) != 0) {
            k = gGameData->mParties[0].mMembers[mUnk_0040].mData.mRecord.mPokemon.mSpecies;
        } else {
            k = 0;
        }
        mSpeciesNo = gPokemonDataTable->mEntries[k].mRecord->mSpeciesNo;
    } else {
        mSpeciesNo = mUnk_0014.mEntryNo;
    }
}

void MenuPokemonTap::SetupSpecies() {
    s32 v;
    if (mMenuId == 14) {
        if (CountPokemonMembers(gGameData->mParties) != 0) {
            v = gGameData->mParties[0].mMembers[mUnk_0040].mData.mRecord.mPokemon.mSpecies;
        } else {
            v = 0;
        }
        mSpecies = v;
    } else {
        mSpecies = mUnk_0014.mSpecies;
    }
}

s32 GetPokemonTapIconInput(MenuPokemonTap *menu, s32 x, s32 y) {
    s32 icon;
    if (func_0208e8bc(&menu->mMenuIcons)) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            icon = func_0208ea70(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mMenuIcons.mUnk_6c == 0) {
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

MenuPokemonNewEntry::MenuPokemonNewEntry(const Unk020737c8D &a) : MenuPokemonBase(a) {
    s32 i;
    mWazaIconFile = 0;
    for (i = 0; i < 3; i++) {
        mWazaIconObjs[i] = 0;
    }
    LoadZukanList(&mZukanList, 10);
    LoadBgs();
    SetupWazaIcons();
    ShowPicture();
    func_0208e818(&mTitleIcon, data_020ea990[3].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 8;
    mTitleIcon.mUnk_0e52 = 0;
}

enum Unk020806b0A { Unk020806b0A_0 };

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
    DataFile u;
    CompressibleFile f;
    u8 *q;
    s32 m = 1;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mMesBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 0x20, 0x400);
    SetupBg(&mMesBg, (BgDesc *) q, 4, 0, 0);
    OpenCompressibleFile(&f, "menubg/poke_menu.dat");
    mListBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mListBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "poke_menuDesc");
    ((BgDesc *) q)->mChars->mSize = 0xfa0;
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 0x40, 0x800);
    SetupBg(&mListBg, (BgDesc *) q, 5, 0, 0);
    OpenCompressibleFile(&f, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mBackBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 0x80, 0x400);
    SetupBg(&mBackBg, (BgDesc *) q, 6, 0, 0);
    if (IsNewEntryFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuPokemonNewEntry::PrintProfile() {
    u16 *r = (u16 *) AllocBlock(200);
    s32 e = FindZukanPokemonEntry(&mZukanList, mUnk_0014.mEntryNo);
    FontHolder *g;
    SetTextBuffer(&mTextPrinter, 16, 2, &mTextPixels);
    g = LoadNewEntryFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    AppendNumberAt(AppendMenuMessageAt(AppendMenuMessageAt(0, r, 0xd40073, 0), r, 0xd4007e, 0), r, e, 3, 1, 1);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, r);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 16, 2, (u32 *) &mTextPixels + 0x100);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40079));
    mTextPrinter.mPenX = 75;
    Unk0207f60cA l = (Unk0207f60cA) mUnk_0014.mSpecies;
    PrintText(&mTextPrinter,
              GetKindText(gMessageTextMgr, 22, gTypeNameTextIds[gPokemonDataTable->mEntries[l].mRecord->mTypeIndex]));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 3, 1);
    SetTextBuffer(&mTextPrinter, 16, 2, (u32 *) &mTextPixels + 0x200);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40075));
    Unk0207f60cA m = (Unk0207f60cA) mUnk_0014.mSpecies;
    if (gPokemonDataTable->mEntries[m].mRecord->mFieldParams->mWazaKind == 0) {
        mTextPrinter.mPenX = 75;
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40056));
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 16, 2, (u32 *) &mTextPixels + 0x300);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40076));
    Unk0207f60cA n = (Unk0207f60cA) mUnk_0014.mSpecies;
    AppendMenuMessageAt(0, r, gLineTypeTextIds[gPokemonDataTable->mEntries[n].mRecord->mCaptureParams->mLineType], 1);
    mTextPrinter.mPenX = 75;
    PrintText(&mTextPrinter, r);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 10, 2, (u32 *) &mTextPixels + 0x400);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetPokemonName(gMessageTextMgr, mUnk_0014.mEntryNo, 0));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, 0x1fa0, mTextPrinter.mPixelsSize);
    FreeBlock(r);
}

void MenuPokemonNewEntry::PrintDescription() {
    u16 *r = (u16 *) AllocBlock(200);
    u32 *w;
    u16 v;
    s32 q;
    u32 *p;
    SetTextBuffer(&mTextPrinter, 15, 2, &mUnk_11d0 + 0x3d);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd4007f));
    AppendNumberAt(0, r, mZukanList.mCapturedCount, 3, 0, 1);
    mTextPrinter.mPenX = 95;
    PrintText(&mTextPrinter, r);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    v = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20;
    QueueCallThreeArgs(gCallQueue, 111, (s32) w, q, v);
    p = &mUnk_11d0 + 0x3d;
    SetTextBuffer(&mTextPrinter, 28, 5, p + 0xf0);
    u16 *t = GetKindText(gMessageTextMgr, 20, mUnk_0014.mEntryNo);
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    v = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0;
    QueueCallThreeArgs(gCallQueue, 111, (s32) w, q, v);
    FreeBlock(r);
}

void MenuPokemonNewEntry::UpdateObjPositions() {
    u8 i;
    s32 e;
    Unk0207fe9cA v;
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
        }
    }
    e = FindZukanPokemonEntry(&mZukanList, mUnk_0014.mEntryNo);
    if (e != -1) {
        v = ((Unk0207fe9cA *) mZukanList.mPokemonEntries)[e];
        func_020701d0(data_020f4724, (v.mUnk_00[5] + 67) & 0x1ff, v.mUnk_00[6] + 114);
    } else {
        func_020701d0(data_020f4724, 67, 114);
    }
}

void MenuPokemonNewEntry::ShowPicture() {
    func_02070578(data_020f4724, mUnk_0014.mEntryNo, 0);
}

void MenuPokemonNewEntry::SetupWazaIcons() {
    DataFile u;
    CompressibleFile f;
    u8 *q;
    s32 m = 1;
    s32 n;
    s32 e;
    s32 i;
    u8 j;
    ClearDataFile(&u);
    InitFile(&f);
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&f, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
        ReadFileData(&f, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&f));
        LoadDataFileData(&u, mWazaIconFile, GetFileDataSize(&f));
        q = GetDataFileEntry(&u, 0);
        mWazaIconObjs[0] = new Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], q, 4, 1);
        for (j = 1; j < 3; j++) {
            mWazaIconObjs[j] = new Obj(*mWazaIconObjs[0]);
        }
    }
    Unk020806b0A k = (Unk020806b0A) mUnk_0014.mSpecies;
    e = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[(s32) k].mRecord->mFieldParams->mWazaKind);
    i = 0;
    if (e != -1) {
        n = GetWazaIconCount(gPokemonDataTable, mUnk_0014.mSpecies);
        for (i = 0; i < 3; i++) {
            if (i < n) {
                SetObjPosition(mWazaIconObjs[i], i * 16 + 194, 88);
                SetObjAnim(mWazaIconObjs[i], e);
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
    if (IsNewEntryFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuYakumono::MenuYakumono(const Unk020737c8D &a) : MenuPokemonBase(a) {
    s32 i;
    mWazaIconFile = 0;
    for (i = 0; i < 12; i++) {
        mWazaIconObjs[i] = 0;
    }
    LoadZukanList(&mZukanList, 12);
    LoadBgs();
    SetupWazaIcons();
    ShowPicture();
    func_0208e818(&mTitleIcon, data_020ea990[3].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, mUnk_0014.mUnk_08, mUnk_0014.mUnk_0a);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 8;
    mTitleIcon.mUnk_0e52 = 0;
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
    s32 r;
    if (func_0208e8e8(&mMenuIcons)) {
        r = GetPokemonBaseIconInput(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        switch (r) {
            case 14:
                mChoice = 0;
                mUnk_0004.Play(36);
                func_0208e938(&mMenuIcons, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
            case 15:
                mChoice = 1;
                mUnk_0004.Play(37);
                func_0208e938(&mMenuIcons, (s8) (u8) r, 6, 6, 2, 10, 5);
                break;
        }
    } else {
        mChoiceOpen = 0;
    }
    return 19;
}

void MenuYakumono::LoadBgs() {
    DataFile u;
    CompressibleFile f;
    u8 *q;
    s32 m = 1;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mMesBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 0x20, 0x400);
    SetupBg(&mMesBg, (BgDesc *) q, 4, 0, 0);
    OpenCompressibleFile(&f, "menubg/menu_yaku.dat");
    mListBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mListBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_yakuDesc");
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 5, 0x3c00, 0x40, 0x800);
    SetupBg(&mListBg, (BgDesc *) q, 5, 0, 0);
    OpenCompressibleFile(&f, "menubg/menu_back.dat");
    mBackBgFile = AllocBlock((((GetFileDataSize(&f) >> 2) + 1) << 2) * m);
    ReadFileData(&f, mBackBgFile, 0);
    DC_FlushRange(mBackBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mBackBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_backDesc");
    SetBgScreenEntryCount(&mBackBg, 0x400);
    SetBgScreenMap(&mBackBg, mBackScreenMap);
    InitBg(&mBackBg, 6, 0x400, 0x80, 0x400);
    SetupBg(&mBackBg, (BgDesc *) q, 6, 0, 0);
    if (IsNewEntryFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuYakumono::PrintProfile() {
    u32 *buf;
    FontHolder *g;
    SetTextBuffer(&mTextPrinter, 14, 4, &mTextPixels);
    g = LoadNewEntryFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 1, 14, 15);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40004));
    PrintTextNewline(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40005));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    Unk0207fbd0A t = (Unk0207fbd0A) mTextPrinter.mPixelsSize;
    u32 w = GetBlockOffset(GetBgCharsBlock(&mListBg)) + 0x1560;
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, w, (u16) t);
    buf = &mTextPixels;
    SetTextBuffer(&mTextPrinter, 13, 2, buf + 0x1c0);
    g = LoadNewEntryFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    Unk0207fbd0C k = (Unk0207fbd0C) mUnk_0014.mEntryNo;
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 1, gYakumonoCsv->mYakumono[(s32) k].mNameTextId));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    Unk0207fbd0B t2 = (Unk0207fbd0B) mTextPrinter.mPixelsSize;
    u32 w2 = GetBlockOffset(GetBgCharsBlock(&mListBg)) + 0x1c60;
    QueueCallThreeArgs(gCallQueue, 112, (s32) mTextPrinter.mPixels, w2, (u16) t2);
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
    FontHolder *g;
    u32 *w;
    u16 v;
    u16 *t;
    u32 *x;
    MapParams *p = GetYakumonoMapMgrRecord(mUnk_0014.mMapId);
    SetTextBuffer(&mTextPrinter, 15, 2, &mUnk_11d0 + 0x3d);
    g = LoadYakumonoMenuFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    t = GetKindText(gMessageTextMgr, 5, p->mNameTextIndex);
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    v = mTextPrinter.mPixelsSize;
    QueueYakumonoTextChars((s32) w, v, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20);
    x = &mUnk_11d0 + 0x3d;
    SetTextBuffer(&mTextPrinter, 28, 5, x + 0xf0);
    g = LoadYakumonoMenuFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    ClearTextBuffer(&mTextPrinter);
    Unk0207e270E n = (Unk0207e270E) mUnk_0014.mEntryNo;
    t = GetKindText(gMessageTextMgr, 2, gYakumonoCsv->mYakumono[n].mDescriptionTextId);
    PrintText(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    v = mTextPrinter.mPixelsSize;
    QueueYakumonoTextChars((s32) w, v, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0);
}

void MenuYakumono::UpdateObjPositions() {
    s32 i;
    s32 e;
    Unk0207e270A v;
    for (i = 0; i < 3; i++) {
        if (mWazaIconObjs[i] != 0) {
            SetObjPosition(mWazaIconObjs[i], i * 30 + 154, 95);
        }
    }
    e = FindZukanYakumonoEntry(&mZukanList, mUnk_0014.mEntryNo);
    if (e != -1) {
        v = ((Unk0207e270A *) mZukanList.mYakumonoEntries)[e];
        func_020701d0(data_020f4724, (v.mUnk_00[2] + 63) & 0x1ff, v.mUnk_00[3] + 106);
    } else {
        func_020701d0(data_020f4724, 63, 106);
    }
}

void MenuYakumono::ShowPicture() {
    func_02070208(data_020f4724, mUnk_0014.mEntryNo, 0);
}

void MenuYakumono::SetupWazaIcons() {
    DataFile u;
    CompressibleFile f;
    MenuYakumonoWazaKinds v;
    u8 w[4];
    u8 *q;
    s32 m = 1;
    s32 i;
    s32 j;
    s32 e;
    u8 x;
    u8 y;
    ClearDataFile(&u);
    InitFile(&f);
    v = gEmptyWazaKinds;
    __clear(w, 4);
    i = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            x = GetMenuYakumonoRow((Unk0207e270E) mUnk_0014.mEntryNo)->mRequirements[i].mRequiredAmounts[j].mId;
            y = GetMenuYakumonoRow((Unk0207e270E) mUnk_0014.mEntryNo)->mRequirements[i].mRequiredAmounts[j].mAmount;
            if (x != 0) {
                for (s32 k = 0; k < 4; k++) {
                    if (v.mWazaKinds[k] == 50) {
                        v.mWazaKinds[k] = x;
                        w[k] = y;
                        break;
                    } else if (v.mWazaKinds[k] == x) {
                        if (w[k] > y) {
                            w[k] = y;
                        }
                        break;
                    }
                }
            }
        }
    }
    if (mWazaIconFile == 0) {
        OpenCompressibleFile(&f, "menu/icon_zukanwaza.dat");
        mWazaIconFile = AllocBlock(GetYakumonoMenuBufferSize(&f, m));
        ReadFileData(&f, mWazaIconFile, 0);
        DC_FlushRange(mWazaIconFile, GetFileDataSize(&f));
        LoadDataFileData(&u, mWazaIconFile, GetFileDataSize(&f));
        q = GetDataFileEntry(&u, 0);
        mWazaIconObjs[0] = new (::operator new(0x4c)) Obj(OBJ_FLAG_SUB_SCREEN);
        SetObjDesc(mWazaIconObjs[0], q, 4, 1);
        RewindObjAnim(mWazaIconObjs[0]);
        for (i = 1; i < 12; i++) {
            mWazaIconObjs[i] = new (::operator new(0x4c)) Obj(*mWazaIconObjs[0]);
        }
    }
    for (i = 0; i < 4; i++) {
        e = LookupWazaKindAnim(this, v.mWazaKinds[i]);
        for (j = 0; j < 3; j++) {
            if (e != -1 && v.mWazaKinds[i] != 50 && j < w[i]) {
                SetObjPosition(mWazaIconObjs[j + i * 3], j * 30 + 154, 95);
                SetObjAnim(mWazaIconObjs[j + i * 3], e);
                SetObjParked(mWazaIconObjs[j + i * 3], 0);
            } else {
                SetObjParked(mWazaIconObjs[j + i * 3], 1);
            }
        }
    }
    if (IsYakumonoMenuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 GetPokemonBaseIconInput(MenuPokemonBase *menu, u16 x, u16 y) {
    if (func_0208e8bc(&menu->mMenuIcons) != 0) {
        u8 icon;
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            icon = func_0208ea70(&menu->mMenuIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1) {
            if (menu->mMenuIcons.mUnk_6c == 0) {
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

MenuFile::MenuFile(const Unk020737c8D &a)
    : MenuBase(a), mPageBgFile(0), mListBgFile(0), mDetailBgFile(0), mMesBgFile(0), mPageBg(0), mListBg(0),
      mDetailBg(0), mMesBg(0) {
    DataFile u;
    CompressibleFile f;
    u8 *q;
    s32 m = 1;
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
    ClearDataFile(&u);
    InitFile(&f);
    mListKind = data_020f4724->mListKind;
    mListFilter = data_020f4724->mListFilter;
    LoadZukanList(&mListData, 10);
    BuildFileList();
    SetSubVisiblePlanes(this, 31);
    OpenCompressibleFile(&f, "menubg/menu_mes3x.dat");
    mMesBgFile = AllocBlock(GetYakumonoMenuBufferSize(&f, m));
    ReadFileData(&f, mMesBgFile, 0);
    DC_FlushRange(mMesBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mMesBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_mes3xDesc");
    SetBgScreenEntryCount(&mMesBg, 0x400);
    SetBgScreenMap(&mMesBg, mMesScreenMap);
    InitBg(&mMesBg, 4, 0x4000, 32, 0x400);
    SetupBg(&mMesBg, (BgDesc *) q, 4, 0, 0);
    mDetailBgFile = 0;
    LoadFileDetailBg();
    OpenCompressibleFile(&f, "menu/icon_zukanwaza.dat");
    mWazaIconFile = AllocBlock(GetYakumonoMenuBufferSize(&f, m));
    ReadFileData(&f, mWazaIconFile, 0);
    DC_FlushRange(mWazaIconFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mWazaIconFile, GetFileDataSize(&f));
    q = GetDataFileEntry(&u, 0);
    mWazaIconObjs[0] = new (::operator new(0x4c)) Obj(32);
    SetObjDesc(mWazaIconObjs[0], q, 4, 1);
    SetObjParked(mWazaIconObjs[0], 1);
    for (i = 1; i < 3; i++) {
        mWazaIconObjs[i] = new (::operator new(0x4c)) Obj(*mWazaIconObjs[0]);
        SetObjParked(mWazaIconObjs[i], 1);
    }
    ShowSelectedPicture();
    ShowSelectedWazaIcons();
    PlaceDetailObjs();
    SetBgHandleBg(*this, 2);
    func_0208e818(&mTitleIcon, data_020ea990[10].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    mTitleIcon.mUnk_0e50 = 4;
    mTitleIcon.mUnk_0e52 = 0;
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    LoadFileScreen();
    gModeMgr->SetMenuPriorityLimitRaised(0, 0);
    AddStat(gPlayStats, 0x1100000f, 1);
    StopLineScrollsOfKind(gLineScrollMgr, 16, LINE_SCROLL_TYPE_SPLIT);
    SetupLineScrollSplit(gLineScrollMgr, 16, 18, 3, 127);
    if (IsYakumonoMenuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuFile::~MenuFile() {
    s32 i;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    for (i = 0; i < 3; i++) {
        WhitePaletteCursorObj *p = mCursors[i];
        if (p != 0) {
            delete p;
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
    UnkStruct_0208fbf8 *q = mUnk_7fc0;
    if (q != 0) {
        if (q != 0) {
            q->~UnkStruct_0208fbf8();
            ::operator delete(q);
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
    func_0208e6f4(&mTitleIcon);
    UpdateFileKeyRepeat();
    switch (mState) {
        case 0:
            CloseLineScrollSplit(gLineScrollMgr, 16);
            PrintSelectedDetail();
            PrintFileTitle();
            PrintFileRows();
            func_0208cc78(this, 10);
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
                    mUnk_0014.mUnk_08 = 24;
                    mUnk_0014.mUnk_0a = -32;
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

static inline YakumonoRow *GetMenuYakumonoRow(Unk0207e270E yakumonoIndex) {
    return &gYakumonoCsv->mYakumono[yakumonoIndex];
}

s32 MenuFile::IsMenuCloseDone() {
    return IsSubScreenFadeDone(this);
}

s32 MenuFile::GetMenuPick(s32 a, s32 b) {
    MenuFilePageLayout *p = &gFilePageLayouts[mPage];
    s32 i;
    if (p != 0) {
        for (i = 0; i < p->mButtonCount; i++) {
            if (mPageButtons[i]->mUnk_04.mTouchEnabled != 0) {
                if (mUnk_0014.mCloseRequested != 0) {
                    return 0;
                }
                if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                    if (IsPointInTouchArea(&mPageButtons[i]->mUnk_04, a, b) != 0) {
                        return i;
                    }
                } else if (GetPressedKeys(&gInputMgr->mInput) & 8) {
                    mUnk_0014.mCloseRequested = 1;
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
    DataFile u;
    CompressibleFile f;
    u8 *q;
    s32 m = 1;
    ClearDataFile(&u);
    InitFile(&f);
    QueueCallThreeArgs(gCallQueue, 39, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 74, 1, 0, 1, 4);
    OpenCompressibleFile(&f, "menubg/menu_zukan3.dat");
    if (mListBgFile == 0) {
        mListBgFile = AllocBlock(GetYakumonoMenuBufferSize(&f, m));
    }
    ReadFileData(&f, mListBgFile, 0);
    DC_FlushRange(mListBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mListBgFile, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, "menu_zukan3Desc");
    SetBgScreenEntryCount(&mListBg, 0x800);
    SetBgScreenMap(&mListBg, mListScreenMap);
    InitBg(&mListBg, 2, 0x2c00, 32, 0x800);
    SetupBg(&mListBg, (BgDesc *) q, 2, 0, 0);
    QueueCallOneArg(gCallQueue, 87, 3);
    if (IsYakumonoMenuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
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
    u16 a = GetHeldKeys(&gInputMgr->mInput) & 0x40f0;
    if (mRepeatKeys != a) {
        mRepeatedKeys = a;
        mRepeatTimer = 60;
    } else {
        mRepeatTimer--;
        if (mRepeatTimer == 0) {
            mRepeatedKeys = a;
            mRepeatTimer = 3;
        } else {
            mRepeatedKeys = 0;
        }
    }
    mRepeatKeys = a;
}

s32 MenuFile::GetTouchedFileCursor() {
    u16 a = gInputMgr->mInput.mTouchX;
    u16 b = gInputMgr->mInput.mTouchY;
    s32 i;
    if ((mArrowHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000)) ||
        (mArrowHeld != 0 && (GetHeldKeys(&gInputMgr->mInput) & 0x4000))) {
        for (i = 0; i < 2; i++) {
            if (IsPointInTouchArea(&mCursors[i]->mCursorObj, a, b)) {
                mArrowHeld = 1;
                return i;
            }
        }
        mArrowHeld = 0;
    }
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) && IsPointInTouchArea(&mCursors[2]->mCursorObj, a, b)) {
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
    DataFile u;
    CompressibleFile f;
    BgDesc *b;
    u8 *t;
    s32 i;
    ZukanIcon *q;
    WhitePaletteCursorObj *a;
    ClearDataFile(&u);
    InitFile(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    QueueCallTwoArgs(gCallQueue, 96, 0, 4);
    OpenCompressibleFile(&f, "menubg/menu_zukan2.dat");
    mPageBgFile = AllocBlock(GetFileScreenBufferSize(&f, 1));
    ReadFileData(&f, mPageBgFile, 0);
    DC_FlushRange(mPageBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mPageBgFile, GetFileDataSize(&f));
    b = (BgDesc *) FindDataFileEntry(&u, "menu_zukan2Desc");
    SetBgScreenEntryCount(&mPageBg, 0x400);
    SetBgScreenMap(&mPageBg, &mPageScreenMap);
    InitBg(&mPageBg, 1, 0x2c00, 0x20, 0x400);
    SetupBg(&mPageBg, b, 1, 0, 0);
    QueueCallOneArg(gCallQueue, 86, 1);
    ActivateBgHandle(*this);
    OpenCompressibleFile(&f, "menu/icon_zukanmoji.dat");
    mLabelFile = AllocBlock(GetFileScreenBufferSize(&f, 1));
    ReadFileData(&f, mLabelFile, 0);
    DC_FlushRange(mLabelFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mLabelFile, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    mLabelObjs[0] = new Obj(0x2800);
    SetObjDesc(mLabelObjs[0], t, 1, 1);
    SetObjPosition(mLabelObjs[0], 0, 200);
    SetObjPriority(mLabelObjs[0], 1);
    OpenCompressibleFile(&f, "menu/icon_zukanwaza.dat");
    mPageIconFile = AllocBlock(GetFileScreenBufferSize(&f, 1));
    ReadFileData(&f, mPageIconFile, 0);
    DC_FlushRange(mPageIconFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mPageIconFile, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    mPageIconObjs[0] = new Obj(0x2800);
    SetObjDesc(mPageIconObjs[0], t, 4, 1);
    SetObjPosition(mPageIconObjs[0], 0, 200);
    SetObjPriority(mPageIconObjs[0], 1);
    SetObjParked(mPageIconObjs[0], 0);
    OpenCompressibleFile(&f, "menu/icon_zukanbase.dat");
    mButtonFile = AllocBlock(GetFileScreenBufferSize(&f, 1));
    ReadFileData(&f, mButtonFile, 0);
    DC_FlushRange(mButtonFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mButtonFile, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    q = new ZukanIcon();
    mPageButtons[0] = q;
    func_0208e2a8(mPageButtons[0], t, 7);
    func_0208e2fc(mPageButtons[0], 0, 200);
    i = 1;
    mPageButtons[0]->mUnk_04.mTouchEnabled = 1;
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
        q = new ZukanIcon(*mPageButtons[0]);
        mPageButtons[i] = q;
        func_0208e2fc(mPageButtons[i], 0, 200);
    }
    OpenCompressibleFile(&f, "menu/icon_check.dat");
    mCheckFile = AllocBlock(GetFileScreenBufferSize(&f, 1));
    ReadFileData(&f, mCheckFile, 0);
    DC_FlushRange(mCheckFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mCheckFile, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    mCheckObjs[0] = new Obj(0);
    SetObjDesc(mCheckObjs[0], t, 1, 1);
    SetObjParked(mCheckObjs[0], 1);
    for (i = 1; i < 7; i++) {
        mCheckObjs[i] = new Obj(*mCheckObjs[0]);
    }
    OpenCompressibleFile(&f, "menu/icon_zukanarrow.dat");
    mArrowFile = AllocBlock(GetFileScreenBufferSize(&f, 1));
    ReadFileData(&f, mArrowFile, 0);
    DC_FlushRange(mArrowFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mArrowFile, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    a = new WhitePaletteCursorObj(0x800);
    mCursors[0] = a;
    func_0208e040(&mCursors[0]->mCursorObj, t, 0, -2, 2, 1, 1);
    SetCursorObjAnim(&mCursors[0]->mCursorObj, 0);
    SetTouchObjArea(&mCursors[0]->mCursorObj, TOUCH_AREA_AT_OBJ, 0, 0, 0x26, 0x14);
    for (i = 1; i < 3; i++) {
        a = new WhitePaletteCursorObj(mCursors[0]->mCursorObj);
        mCursors[i] = a;
        SetCursorObjAnim(&mCursors[i]->mCursorObj, i * 2);
        if (i == 2) {
            SetTouchObjArea(&mCursors[i]->mCursorObj, TOUCH_AREA_ON_SCREEN, 8, 32, 0xa0, 0x8e);
        } else if (i == 1) {
            SetTouchObjArea(&mCursors[i]->mCursorObj, TOUCH_AREA_AT_OBJ, 0, 0, 0x26, 0x14);
            func_0208df64(&mCursors[i]->mCursorObj, 0, 2, -1);
        }
    }
    RefreshFileListMarks();
    if (IsFileScreenFileOpen(&f) != 0) {
        FS_CloseFile(&f);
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
    MenuFilePageLayout *p;
    s32 i;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    if (IsMainScreenFadeDone(this) != 0 && IsSubScreenFadeDone(this) != 0) {
        p = &gFilePageLayouts[mNextPage];
        if (p != 0) {
            d = 0;
            c = 0;
            b = 0;
            f = 0;
            e = 0;
            for (i = 0; i < 16; i++) {
                if (i < p->mButtonCount) {
                    if (i == 0) {
                        SetZukanIconAnim(mPageButtons[i], 1);
                        func_0208e2fc(mPageButtons[i], 0x102, p->mButtonPositions[i].mY);
                        func_0208e468(&mPageButtons[i]->mUnk_04, p->mButtonPositions[i].mX, p->mButtonPositions[i].mY,
                                      (u8) (p->mButtonCount << 2), 18);
                    } else if (i == 4) {
                        SetZukanIconAnim(mPageButtons[i], b);
                        func_0208e2fc(mPageButtons[i], 0x102, p->mButtonPositions[i].mY);
                        func_0208e468(&mPageButtons[i]->mUnk_04, p->mButtonPositions[i].mX, p->mButtonPositions[i].mY,
                                      (u8) ((i - 1) << 2), 18);
                    } else {
                        if (mNextPage == 2) {
                            SetZukanIconAnim(mPageButtons[i], 7);
                            SetTouchObjArea(&mPageButtons[i]->mUnk_04, TOUCH_AREA_AT_OBJ, c, c, 74, 28);
                        } else {
                            SetZukanIconAnim(mPageButtons[i], 4);
                            SetTouchObjArea(&mPageButtons[i]->mUnk_04, TOUCH_AREA_AT_OBJ, d, d, 64, 28);
                        }
                        func_0208e2fc(mPageButtons[i], 0x102, p->mButtonPositions[i].mY);
                        func_0208e468(&mPageButtons[i]->mUnk_04, p->mButtonPositions[i].mX, p->mButtonPositions[i].mY,
                                      (u8) ((i - 1) << 2), 18);
                    }
                    func_0208e334(mPageButtons[i], e);
                } else {
                    func_0208e458(&mPageButtons[i]->mUnk_04);
                    func_0208e2fc(mPageButtons[i], f, 200);
                    func_0208e334(mPageButtons[i], 1);
                }
            }
        }
        PrintPageLabels(mNextPage);
        AttachPageIcons(mNextPage);
        mPageState = 3;
    }
}

void MenuFile::WaitPageSlideIn() {
    MenuFilePageLayout *p;
    s32 i;
    p = &gFilePageLayouts[mNextPage];
    if (p != 0) {
        for (i = 0; i < p->mButtonCount; i++) {
            if (mPageButtons[i]->mUnk_04.mUnk_7c == 0 && mPageButtons[i]->mUnk_04.mUnk_7b == 0 &&
                i == p->mButtonCount - 1) {
                if (mPageButtons[0]->mUnk_04.mUnk_7c == 0 && mPageButtons[0]->mUnk_04.mUnk_7b == 0) {
                    mPageState = 4;
                    mPage = mNextPage;
                }
            }
        }
    }
}

void MenuFile::UpdatePageInput() {
    s32 a;
    if (mDetailSlideState == 0) {
        mPickedButton = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
    }
    if (mPickedButton == -1) {
        if (mDetailMovesRemaining != 2) {
            a = GetFileKeyInput();
            if (a != -1) {
                if (mLastListAction == 5 && (u32) (a - 3) <= 1) {
                    mLastListAction = a;
                }
            } else {
                a = GetTouchedFileCursor();
            }
            if (mLastListAction != a || a == 2) {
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
    s32 a;
    s32 n;
    if ((mPage == 1 || mPage == 11) && (mNextPage == 1 || mNextPage == 11)) {
        a = -1;
        if (GetHeldKeys(&gInputMgr->mInput) & 0x4000) {
            if (mRepeatedKeys & 0x4000) {
                a = GetTouchedFileCursor();
            }
        } else {
            mArrowHeld = 0;
            if (mRepeatedKeys & 0xf0) {
                a = GetFileKeyInput();
            }
        }
        if (a != -1) {
            if (mLastListAction >= 3 && a < 3) {
                if (mDetailSlideState == 4) {
                    mDetailMovesRemaining = 2;
                    mDetailSlideState = 1;
                } else if (mDetailSlideState == 5) {
                    mDetailMovesRemaining = 2;
                    mDetailSlideState = 3;
                    LoadFileDetailBg();
                }
            }
            mLastListAction = a;
        } else if (mRepeatKeys == 0) {
            if (mDetailMovesRemaining != 0 && mDetailMovesRemaining != 2) {
                mDetailMovesRemaining = 2;
            }
        }
        switch (a) {
            case 0:
            case 3:
                func_0208df44(&mCursors[0]->mCursorObj, 0, -2, 1, 0, 0);
                ScrollFileList(-1);
                PrintFileRows();
                mUnk_0004.Play(34);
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
                func_0208df44(&mCursors[1]->mCursorObj, 0, 2, 1, 0, 0);
                ScrollFileList(1);
                PrintFileRows();
                mUnk_0004.Play(33);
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
                n = (gInputMgr->mInput.mTouchY - 32) / 16;
                mDetailMovesRemaining = 2;
                if (mRow != n && mListEntries[mScroll + n] != 0) {
                    mRow = n;
                    func_0208df44(&mCursors[2]->mCursorObj, 0, 0, 1, 0, 0);
                    func_0208e140(&mCursors[2]->mCursorObj, 32, mRow * 16 + 32);
                    if (mDetailMovesRemaining != 0) {
                        StartDetailSlide(1);
                    } else {
                        StartDetailSlide(4);
                    }
                    mUnk_0004.Play(31);
                }
                break;
            case 5:
                if (mRepeatedKeys & 0x40) {
                    n = mRow - 1;
                    if (mDetailMovesRemaining != 0) {
                        mDetailMovesRemaining--;
                    }
                    func_0208df44(&mCursors[0]->mCursorObj, 0, -2, 1, 0, 0);
                } else if (mRepeatedKeys & 0x80) {
                    n = mRow + 1;
                    if (mDetailMovesRemaining != 0) {
                        mDetailMovesRemaining--;
                    }
                    func_0208df44(&mCursors[1]->mCursorObj, 0, 2, 1, 0, 0);
                }
                if (mRow != n && mListEntries[mScroll + n] != 0) {
                    mRow = n;
                    func_0208df44(&mCursors[2]->mCursorObj, 0, 0, 1, 0, 0);
                    func_0208e140(&mCursors[2]->mCursorObj, 32, mRow * 16 + 32);
                    if (mDetailMovesRemaining != 0) {
                        StartDetailSlide(1);
                    } else {
                        StartDetailSlide(4);
                    }
                    mUnk_0004.Play(31);
                }
                break;
            case 7:
                func_0208df44(&mCursors[0]->mCursorObj, 0, -2, 1, 0, 0);
                ScrollFileList(-7);
                mRow = 0;
                PrintFileRows();
                mUnk_0004.Play(34);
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
                func_0208df44(&mCursors[1]->mCursorObj, 0, 2, 1, 0, 0);
                ScrollFileList(7);
                for (mRow = 6; mRow != 0; mRow--) {
                    if (mListEntries[mScroll + mRow] != 0) {
                        break;
                    }
                }
                PrintFileRows();
                mUnk_0004.Play(33);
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
                mUnk_0004.Play(31);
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
    s32 n;
    s32 x;
    s32 y;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    n = mPickedButton;
    if (n != 0) {
        if (mPage == 1 || mPage == 11) {
            if ((u32) (n - 3) <= 1) {
                mPickedButton = ~0;
            } else if (n == 1) {
                SetZukanIconAnim(mPageButtons[n], 3);
                SetTouchObjArea(&mPageButtons[mPickedButton]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
            } else {
                x = GetObjX(&mPageButtons[n]->mUnk_04);
                y = GetObjY(&mPageButtons[mPickedButton]->mUnk_04);
                a = GetObjX(&mPageButtons[1]->mUnk_04);
                b = GetObjY(&mPageButtons[1]->mUnk_04);
                c = GetObjAnim(mPageButtons[mPickedButton]->mUnk_04.mUnk_6c);
                d = GetObjAnim(mPageButtons[1]->mUnk_04.mUnk_6c);
                func_0208e2fc(mPageButtons[mPickedButton], (s16) a, (s16) b);
                SetObjAnim(mPageButtons[mPickedButton]->mUnk_04.mUnk_6c, d);
                func_0208e2fc(mPageButtons[1], (s16) x, (s16) y);
                SetZukanIconAnim(mPageButtons[1], 3);
                SetTouchObjArea(&mPageButtons[1]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                SetObjAnim(mPageButtons[1]->mUnk_04.mUnk_6c, c);
                n = 1;
            }
        } else if (n == 1) {
            return;
        } else if (n == 2) {
            if (mPage == 2) {
                SetZukanIconAnim(mPageButtons[n], 6);
                SetTouchObjArea(&mPageButtons[mPickedButton]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
            } else {
                SetZukanIconAnim(mPageButtons[n], 3);
                SetTouchObjArea(&mPageButtons[mPickedButton]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
            }
        } else {
            x = GetObjX(&mPageButtons[n]->mUnk_04);
            y = GetObjY(&mPageButtons[mPickedButton]->mUnk_04);
            a = GetObjX(&mPageButtons[2]->mUnk_04);
            b = GetObjY(&mPageButtons[2]->mUnk_04);
            c = GetObjAnim(mPageButtons[mPickedButton]->mUnk_04.mUnk_6c);
            d = GetObjAnim(mPageButtons[2]->mUnk_04.mUnk_6c);
            func_0208e2fc(mPageButtons[mPickedButton], (s16) a, (s16) b);
            SetObjAnim(mPageButtons[mPickedButton]->mUnk_04.mUnk_6c, d);
            func_0208e2fc(mPageButtons[2], (s16) x, (s16) y);
            if (mPage == 2) {
                SetZukanIconAnim(mPageButtons[2], 6);
                SetTouchObjArea(&mPageButtons[2]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
            } else {
                SetZukanIconAnim(mPageButtons[2], 3);
                SetTouchObjArea(&mPageButtons[2]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
            }
            SetObjAnim(mPageButtons[2]->mUnk_04.mUnk_6c, c);
            n = 2;
        }
    }
    func_0208e1d4(mPageButtons[n], 2, 2, 10, 5);
    SetZukanIconPriority(mPageButtons[n], 0);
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
        if (mPageButtons[i]->mUnk_04.mPressTimer != 0) {
            break;
        }
    }
    if (i == 16) {
        mPageState = mNextPageState;
    }
}

void MenuFile::GatherPageButtons() {
    MenuFilePageLayout *e;
    s32 i;
    s16 a;
    s16 b;
    s16 x;
    s16 y;
    e = &gFilePageLayouts[mPage];
    if (e != 0) {
        a = GetObjX(&mPageButtons[1]->mUnk_04);
        b = GetObjY(&mPageButtons[1]->mUnk_04);
        for (i = 2; i < e->mButtonCount; i++) {
            x = GetObjX(&mPageButtons[i]->mUnk_04);
            y = GetObjY(&mPageButtons[i]->mUnk_04);
            if (b < y) {
                y -= 18;
                if (b > y) {
                    y = b;
                }
            } else if (a < x) {
                x -= 18;
                if (a > x) {
                    x = a;
                }
            } else if (mNextPage == 1 || mNextPage == 11) {
                mPageState = 13;
                mListSlideState = 2;
            } else {
                mPageState = 7;
            }
            func_0208e2fc(mPageButtons[i], x, y);
        }
    }
}

void MenuFile::SetupNextPage() {
    MenuFilePageLayout *e;
    s32 i;
    e = &gFilePageLayouts[mNextPage];
    if (e != 0) {
        for (i = 0; i < 16; i++) {
            SetZukanIconPriority(mPageButtons[i], 1);
            if (i < e->mButtonCount) {
                if (i == 0) {
                    SetZukanIconAnim(mPageButtons[i], 1);
                    func_0208e2fc(mPageButtons[i], e->mButtonPositions[i].mX, e->mButtonPositions[i].mY);
                } else {
                    if (i == 1 && mNextPage != 1 && mNextPage != 11) {
                        if (mPage == 2 || mNextPage == 4) {
                            SetZukanIconAnim(mPageButtons[i], 6);
                            SetTouchObjArea(&mPageButtons[i]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
                        } else {
                            SetZukanIconAnim(mPageButtons[i], 3);
                            SetTouchObjArea(&mPageButtons[i]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                        }
                        SetFileShadowOffset(mPageButtons[i]->mUnk_04.mUnk_80, 0);
                    } else if (i == 4 && (mNextPage == 1 || mNextPage == 11)) {
                        SetZukanIconAnim(mPageButtons[i], 0);
                        SetTouchObjArea(&mPageButtons[i]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                        SetFileShadowOffset(mPageButtons[i]->mUnk_04.mUnk_80, 2);
                    } else {
                        if (mNextPage == 2) {
                            SetZukanIconAnim(mPageButtons[i], 7);
                            SetTouchObjArea(&mPageButtons[i]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 74, 28);
                        } else {
                            SetZukanIconAnim(mPageButtons[i], 4);
                            SetTouchObjArea(&mPageButtons[i]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
                        }
                        SetFileShadowOffset(mPageButtons[i]->mUnk_04.mUnk_80, 2);
                    }
                    func_0208e2fc(mPageButtons[i], e->mButtonPositions[1].mX, e->mButtonPositions[1].mY);
                    func_0208e468(&mPageButtons[i]->mUnk_04, e->mButtonPositions[i].mX, e->mButtonPositions[i].mY, 0,
                                  18);
                    func_0208e334(mPageButtons[i], 0);
                }
            } else {
                func_0208e458(&mPageButtons[i]->mUnk_04);
                func_0208e2fc(mPageButtons[i], 0, 200);
                func_0208e334(mPageButtons[i], 1);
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
    MenuFilePageLayout *e;
    s32 i;
    e = &gFilePageLayouts[mNextPage];
    if (e != 0) {
        for (i = 0; i < e->mButtonCount; i++) {
            if (mPageButtons[i]->mUnk_04.mUnk_7c == 0 && mPageButtons[i]->mUnk_04.mUnk_7b == 0 &&
                i == e->mButtonCount - 1 && mPageButtons[0]->mUnk_04.mUnk_7c == 0 &&
                mPageButtons[0]->mUnk_04.mUnk_7b == 0) {
                mPageState = 4;
                mPage = mNextPage;
                PrintFileTitle();
            }
        }
    }
}

void MenuFile::StartFourthButtonSlide() {
    if (mNextPage == 1) {
        func_0208e2fc(mPageButtons[4], 0x102, 106);
        SetZukanIconAnim(mPageButtons[4], 4);
        SetTouchObjArea(&mPageButtons[4]->mUnk_04, TOUCH_AREA_AT_OBJ, 0, 0, 64, 28);
        func_0208e468(&mPageButtons[4]->mUnk_04, 176, 106, 0, 18);
        func_0208e334(mPageButtons[4], 0);
        PrintPageLabels(mNextPage);
        AttachPageIcons(mNextPage);
    } else {
        func_0208e468(&mPageButtons[4]->mUnk_04, 0x102, 106, 0, 18);
    }
    mPageState = 10;
}

void MenuFile::WaitFourthButtonSlide() {
    if (mPageButtons[4]->mUnk_04.mUnk_7c == 0 && mPageButtons[4]->mUnk_04.mUnk_7b == 0) {
        mPage = mNextPage;
        mPageState = 4;
        PrintPageLabels(mPage);
        PrintFileTitle();
        AttachPageIcons(mPage);
    }
}

void MenuFile::StartPageButtonsReturn() {
    MenuFilePageLayout *e;
    s32 i;
    u8 d;
    s32 y;
    e = &gFilePageLayouts[mPage];
    if (e != 0) {
        for (i = 0; i < e->mButtonCount; i++) {
            if (i < 1) {
                y = GetObjY(&mPageButtons[i]->mUnk_04);
                func_0208e468(&mPageButtons[i]->mUnk_04, (u16) GetObjX(&mPageButtons[i]->mUnk_04), (u16) y, 0, 18);
            } else {
                d = 0;
                if (mPickedButton > 0 && i == 2 && mPage != 1 && mPage != 11) {
                    d = 20;
                }
                if (mPickedButton == 0) {
                    func_0208e468(&mPageButtons[i]->mUnk_04, e->mButtonPositions[1].mX, e->mButtonPositions[1].mY, d,
                                  18);
                } else if (mPickedButton == 1 && (mPage == 1 || mPage == 11)) {
                    func_0208e468(&mPageButtons[i]->mUnk_04, e->mButtonPositions[1].mX, e->mButtonPositions[1].mY, d,
                                  18);
                } else if (i == 1) {
                    func_0208e468(&mPageButtons[i]->mUnk_04, e->mButtonPositions[1].mX, e->mButtonPositions[1].mY, d,
                                  18);
                } else {
                    s32 r = GetObjY(&mPageButtons[2]->mUnk_04);
                    s32 t = GetObjX(&mPageButtons[2]->mUnk_04);
                    func_0208e468(&mPageButtons[i]->mUnk_04, t, r, d, 18);
                }
            }
        }
    }
    mPageState = 12;
}

void MenuFile::WaitPageButtonsReturn() {
    MenuFilePageLayout *e;
    s32 i;
    e = &gFilePageLayouts[mPage];
    if (e != 0) {
        for (i = 0; i < e->mButtonCount; i++) {
            if (mPageButtons[i]->mUnk_04.mUnk_7c == 0 && mPageButtons[i]->mUnk_04.mUnk_7b == 0 &&
                i == e->mButtonCount - 1 && mPageButtons[1]->mUnk_04.mUnk_7c == 0 &&
                mPageButtons[1]->mUnk_04.mUnk_7b == 0 && mPageButtons[2]->mUnk_04.mUnk_7c == 0 &&
                mPageButtons[2]->mUnk_04.mUnk_7b == 0) {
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
    s32 n;
    s16 l;
    s32 i;
    s32 t;
    s16 x;
    s16 y;
    n = gFilePageLayouts[mPage].mButtonCount;
    if (mPage == 1 || mPage == 11) {
        l = gFilePageLayouts[mNextPage].mButtonPositions[1].mX;
        for (i = 0; i < n; i++) {
            if (mPageButtons[i]->mUnk_04.mUnk_7c == 0 && mPageButtons[i]->mUnk_04.mUnk_7b == 0) {
                t = GetObjX(&mPageButtons[i]->mUnk_04);
                x = t;
                y = GetObjY(&mPageButtons[i]->mUnk_04);
                if ((s16) t > l) {
                    x -= 18;
                    if (x < l) {
                        x = l;
                    }
                    func_0208e2fc(mPageButtons[i], x, y);
                } else if (l == GetObjX(&mPageButtons[0]->mUnk_04)) {
                    mPageState = 7;
                }
            }
        }
    } else {
        for (i = 0; i < n; i++) {
            if (mPageButtons[i]->mUnk_04.mUnk_7c == 0 && mPageButtons[i]->mUnk_04.mUnk_7b == 0) {
                t = GetObjX(&mPageButtons[i]->mUnk_04);
                x = t;
                y = GetObjY(&mPageButtons[i]->mUnk_04);
                if ((s16) t < 176) {
                    x += 18;
                    if (x > 176) {
                        x = 176;
                    }
                    func_0208e2fc(mPageButtons[i], x, y);
                } else if (GetObjX(&mPageButtons[0]->mUnk_04) == 176) {
                    mPageState = 7;
                }
            }
        }
    }
}

void MenuFile::StartPageSlideOut() {
    MenuFilePageLayout *e;
    s32 i;
    e = &gFilePageLayouts[mPage];
    if (e != 0) {
        for (i = 0; i < e->mButtonCount; i++) {
            if (i < 0) {
                func_0208e468(&mPageButtons[i]->mUnk_04, -82, GetObjY(&mPageButtons[i]->mUnk_04), (u8) (i << 2), 18);
            } else if (i == 0) {
                func_0208e468(&mPageButtons[i]->mUnk_04, 0x102, GetObjY(&mPageButtons[i]->mUnk_04), 0, 18);
            } else {
                func_0208e468(&mPageButtons[i]->mUnk_04, 0x102, GetObjY(&mPageButtons[i]->mUnk_04), (u8) ((5 - i) << 2),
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
    MenuFilePageLayout *e;
    e = &gFilePageLayouts[mPage];
    if (e != 0) {
        if (mPageButtons[1]->mUnk_04.mUnk_7c == 0 && mPageButtons[1]->mUnk_04.mUnk_7b == 0 &&
            mPageButtons[0]->mUnk_04.mUnk_7c == 0 && mPageButtons[0]->mUnk_04.mUnk_7b == 0) {
            mPageState = 0;
            mPage = mNextPage;
            mClosePending = 1;
            FadeOutMenuScreens(this, 1, 1, 10, 0);
            OpenLineScrollSplit(gLineScrollMgr, 16);
        }
    }
}

void MenuFile::PrintPageLabels(s32 page) {
    MenuFilePageLayout *e;
    s32 i;
    e = &gFilePageLayouts[page];
    if (e != 0) {
        for (i = 0; i < e->mButtonCount; i++) {
            PrintPageLabel(page, i);
        }
        for (; i < 14; i++) {
            SetObjPosition(mLabelObjs[i], 0, 200);
            SetObjParked(mLabelObjs[i], 1);
        }
    }
}

void MenuFile::PrintPageLabel(s32 page, s32 button) {
    s32 i;
    MenuFilePageLayout *e;
    FontHolder *g;
    u16 *w;
    u32 *q;
    u32 m;
    u16 h;
    if (button < 14) {
        i = button;
        if (GetObjAnim(&mPageButtons[button]->mUnk_04) == 6 || GetObjAnim(&mPageButtons[button]->mUnk_04) == 7) {
            if (button == 1) {
                i = button + 10;
            } else {
                i = button + 9;
            }
        }
        e = &gFilePageLayouts[page];
        if (i < 11) {
            SetTextBuffer(&mTextPrinter, 8, 2, mLabelTextPixels);
        } else {
            SetTextBuffer(&mTextPrinter, 10, 2, mLabelTextPixels);
        }
        g = LoadFilePageLabelFont();
        SetTextFont(&mTextPrinter, g->mFont);
        switch (GetObjAnim(&mPageButtons[button]->mUnk_04)) {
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
        w = GetKindText(gMessageTextMgr, 22, e->mButtonTextIds[button]);
        PrintTextCentered(&mTextPrinter, w);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        q = mTextPrinter.mPixels;
        m = mLabelObjs[0]->mCharsVram->mBlock->mStart;
        h = mTextPrinter.mPixelsSize;
        if (i < 11) {
            GX_LoadOBJ(q, m + (button << 9), h);
        } else {
            GX_LoadOBJ(q, m + (((i - 11) * 20 + 176) << 5), h);
        }
        SetObjPosition(mLabelObjs[button], 0, 200);
        SetObjAnim(mLabelObjs[button], i);
        func_0208e448(&mPageButtons[button]->mUnk_04, mLabelObjs[button], 0, 4);
        if (e->mButtonTextIds[button] != 0xd40001) {
            SetObjParked(mLabelObjs[button], 0);
        } else {
            SetObjParked(mLabelObjs[button], 1);
        }
    }
}

void MenuFile::AttachPageIcons(s32 a) {
    s32 i;
    s32 k;
    switch (a) {
        case 7:
            for (i = 1; i < 10; i++) {
                SetObjAnim(mPageIconObjs[i], gFilePageIconAnims[i]);
                func_0208e448(&mPageButtons[i + 1]->mUnk_04, mPageIconObjs[i], 24, 8);
            }
            break;
        case 14:
            for (i = 1; i < 10; i++) {
                SetObjAnim(mPageIconObjs[i], gFilePageIconAnims[i]);
                func_0208e448(&mPageButtons[i + 1]->mUnk_04, mPageIconObjs[i], 24, 8);
            }
            break;
        default:
            for (i = 1, k = 0; i < 10; i++) {
                SetObjPosition(mPageIconObjs[i], k, 200);
            }
            break;
    }
}

void MenuFile::RefreshFileListMarks() {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    u16 h;
    if ((mPage == 1 || mPage == 11) && (mNextPage == 1 || mNextPage == 11)) {
        if (mScroll != 0) {
            func_0208e140(&mCursors[0]->mCursorObj, 64, 9);
            func_0208e020(&mCursors[0]->mCursorObj, 0);
            mCursors[0]->mCursorObj.mTouchEnabled = 1;
        } else {
            func_0208e020(&mCursors[0]->mCursorObj, 1);
            mCursors[0]->mCursorObj.mTouchEnabled = 0;
        }
        if (mListCount > mScroll + 7) {
            func_0208e140(&mCursors[1]->mCursorObj, 64, 143);
            func_0208e020(&mCursors[1]->mCursorObj, 0);
            mCursors[1]->mCursorObj.mTouchEnabled = 1;
        } else {
            func_0208e020(&mCursors[1]->mCursorObj, 1);
            mCursors[1]->mCursorObj.mTouchEnabled = 0;
        }
        n = mRow;
        if (mListEntries[mScroll + n] != 0) {
            func_0208e140(&mCursors[2]->mCursorObj, 32, n * 16 + 32);
            func_0208e020(&mCursors[2]->mCursorObj, 0);
            mCursors[2]->mCursorObj.mTouchEnabled = 1;
        } else {
            func_0208e020(&mCursors[2]->mCursorObj, 1);
        }
    } else {
        for (i = 0, k = 0; i < 3; i++) {
            func_0208e020(&mCursors[i]->mCursorObj, 1);
            mCursors[i]->mCursorObj.mTouchEnabled = k;
        }
    }
    for (i = 0, j = 0; i < 7; i++) {
        SetObjPosition(mCheckObjs[i], 16 - mListScrollX, i * 16 + 32);
        if (16 - mListScrollX >= 0) {
            h = mListEntries[mScroll + i];
            if (mListKind < 11) {
                if (h != 0 && IsFilePokemonCaptured(h) != 0) {
                    SetObjParked(mCheckObjs[i], j);
                } else {
                    SetObjParked(mCheckObjs[i], 1);
                }
            } else {
                if (h != 0 && IsFileYakumonoReactionSeen(h) != 0) {
                    SetObjParked(mCheckObjs[i], j);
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
    u16 *r;
    u16 *p;
    u16 h;
    u32 q;
    FontHolder *g;
    SetObjPosition(mPageIconObjs[0], 0, 200);
    SetTextBuffer(&mTextPrinter, 12, 2, &mListTextPixels);
    g = LoadFileTitleFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    r = (u16 *) AllocBlock(200);
    switch (mListKind) {
        case 1:
            switch (mListFilter) {
                case 46:
                    AppendMenuMessageAt(0, r, 0xd4005f, 1);
                    break;
                case 47:
                    AppendMenuMessageAt(AppendMenuMessageAt(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 12:
            switch (mListFilter) {
                case 46:
                    AppendMenuMessageAt(AppendMenuMessageAt(0, r, 0xd40060, 0), r, 0xd4005f, 1);
                    break;
                case 47:
                    AppendMenuMessageAt(AppendMenuMessageAt(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 2:
        case 13:
            AppendMenuMessageAt(AppendMenuMessageAt(AppendMenuMessageAt(0, r, 0xd40033, 0), r, 0xd40071, 0), r,
                                gListFilterTextIds[mListFilter - 1], 1);
            break;
        case 3:
            AppendMenuMessageAt(AppendMenuMessageAt(AppendMenuMessageAt(0, r, 0xd40034, 0), r, 0xd40071, 0), r,
                                gTypeNameTextIds[mListFilter - 10], 1);
            break;
        case 6:
            AppendMenuMessageAt(0, r, gLineTypeTextIds[mListFilter - 10], 1);
            break;
        case 7:
        case 15:
            AppendMenuMessageAt(AppendMenuMessageAt(0, r, 0xd40038, 0), r, 0xd40071, 1);
            SetObjPosition(mPageIconObjs[0], 220, 4);
            SetObjAnim(mPageIconObjs[0], mListFilter - 28);
            break;
        case 8:
        case 16:
            switch (mListFilter) {
                case 49:
                    AppendMenuMessageAt(0, r, 0xd40063, 1);
                    break;
                case 50:
                    AppendMenuMessageAt(0, r, 0xd40064, 1);
                    break;
            }
            break;
        case 9:
        case 17:
            switch (mListFilter) {
                case 51:
                    AppendMenuMessageAt(0, r, 0xd40066, 1);
                    break;
                case 52:
                    AppendMenuMessageAt(0, r, 0xd40067, 1);
                    break;
            }
            break;
        case 10:
            AppendMenuMessageAt(0, r, 0xd40037, 1);
            break;
    }
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, r);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    h = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mPageBg)) + 0x260;
    QueueCallThreeArgs(gCallQueue, 63, (s32) mTextPrinter.mPixels, q, h);
    if ((u32) mPage <= 1) {
        p = GetKindText(gMessageTextMgr, 22, 0xd4007b);
    } else if (mPage == 11) {
        p = GetKindText(gMessageTextMgr, 22, 0xd4007c);
    } else {
        p = GetKindText(gMessageTextMgr, 22, 0xd4007d);
    }
    buf = &mListTextPixels;
    SetTextBuffer(&mTextPrinter, 28, 2, buf + 0xc0);
    g = LoadFileTitleFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, p);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    h = mTextPrinter.mPixelsSize;
    q = GetBlockOffset(GetBgCharsBlock(&mPageBg)) + 0x560;
    QueueCallThreeArgs(gCallQueue, 63, (s32) mTextPrinter.mPixels, q, h);

    FreeBlock(r);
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
    FontHolder *g;
    u16 *p;
    u16 *o;
    s32 a;
    s32 b;
    s32 i;
    s32 t;
    u16 v1;
    u16 v;
    u16 *w;
    u32 q;
    w = (u16 *) AllocBlock(200);
    a = 63;
    b = 0;
    for (i = 0; i < 7; i++) {
        SetFileRowTextBuffer(&mTextPrinter, (u8 *) this + 0x1bd0, b);
        g = LoadFileRowFont();
        SetTextFont(&mTextPrinter, g->mFont);
        if (((mScroll + i) & 1) != 0) {
            SetTextColors(&mTextPrinter, 1, 2, 3);
        } else {
            SetTextColors(&mTextPrinter, 1, 2, 4);
        }
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        v1 = mListEntries[mScroll + i];
        if (v1 != 0) {
            if (mListKind < 11) {
                PokemonZukanEntry c = mListData.mPokemonEntries[v1];
                if (v1 != 0) {
                    t = BuildFileEntryNumber(w, v1);
                    if (IsFilePokemonSeenOnly(v1) != 0 || IsFilePokemonCaptured(v1) != 0) {
                        if (c.mSpeciesNo == 213) {
                            p = GetPokemonName(gMessageTextMgr, c.mSpeciesNo, mDeoxysForm);
                        } else {
                            p = GetPokemonName(gMessageTextMgr, c.mSpeciesNo, 0);
                        }
                        AppendTextAt(t, w, p, 1);
                    } else {
                        AppendMenuMessageAt(t, w, 0xd40070, 1);
                    }
                } else {
                    AppendTextAt(0, w, data_020e8548, 1);
                }
            } else {
                YakumonoZukanEntry d = mListData.mYakumonoEntries[v1];
                if (v1 != 0) {
                    t = AppendMenuMessageAt(AppendNumberAt(0, w, v1, 2, 1, 0), w, 0xd40071, 0);
                    p = GetKindText(gMessageTextMgr, 1, gYakumonoCsv->mYakumono[d.mYakumonoId].mNameTextId);
                    AppendTextAt(t, w, p, 1);
                } else {
                    AppendTextAt(0, w, data_020e8548, 1);
                }
            }
            o = w;
        } else {
            o = data_020e8548;
        }
        SetTextStart(&mTextPrinter, 16, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, o);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        v = mTextPrinter.mPixelsSize;
        q = GetBlockOffset(GetBgCharsBlock(&mListBg)) + (a << 5);
        QueueCallThreeArgs(gCallQueue, 64, (s32) mTextPrinter.mPixels, q, v);
        a += 38;
        b += 38;
    }
    FreeBlock(w);
}

static inline BOOL IsFileDetailFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetFileListBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void MenuFile::ScrollFileList(s32 amount) {
    s32 b;
    s32 c;
    s32 i;
    if (amount > 0) {
        b = mListCount;
        for (i = 0; i < amount; i++) {
            c = mScroll + 8;
            if (c > b) {
                break;
            }
            mScroll++;
            if (c == b) {
                break;
            }
            if (mListEntries[c] == 0) {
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
        data_020f4724->mListKind = listKind;
    }
    if (listFilter != 0) {
        mListFilter = listFilter;
        data_020f4724->mListFilter = listFilter;
    }
    switch (soundKind) {
        case 0:
            mUnk_0004.Play(31);
            break;
        case 1:
            mUnk_0004.Play(30);
            break;
        case 2:
            mUnk_0004.Play(31);
            break;
        case 3:
            mUnk_0004.Play(32);
            break;
        case 4:
            mUnk_0004.Play(36);
            break;
    }
}

void MenuFile::OpenFileList(s32 a) {
    if (mListData.mHoldsPokemonList == 0 && a == 10) {
        mDetailPage = 0;
    }
    if (LoadZukanList(&mListData, a) != 0) {
        mUnk_81ae = 1;
    }
    BuildFileList();
    PrintFileRows();
    StartDetailSlide(1);
}

void MenuFile::BuildFileList() {
    DataFile u;
    CompressibleFile f;
    void *n;
    ZukanSortRow *p;
    if (mListKind == 0) {
        return;
    }
    ClearDataFile(&u);
    InitFile(&f);
    if (mListKind < 11) {
        OpenCompressibleFile(&f, "menu/pokemon_sort.dat");
        n = AllocBlock(GetFileListBufferSize(&f, 1));
        ReadFileData(&f, n, 0);
        DC_FlushRange(n, GetFileDataSize(&f));
        LoadDataFileData(&u, n, GetFileDataSize(&f));
        p = (ZukanSortRow *) FindDataFileEntry(&u, "pokemon_sort");
    } else {
        OpenCompressibleFile(&f, "menu/yakumono_sort.dat");
        n = AllocBlock(GetFileListBufferSize(&f, 1));
        ReadFileData(&f, n, 0);
        DC_FlushRange(n, GetFileDataSize(&f));
        LoadDataFileData(&u, n, GetFileDataSize(&f));
        p = (ZukanSortRow *) FindDataFileEntry(&u, "yakumono_sort");
    }
    MI_CpuFill8(mListEntries, 0, 0x1ac);
    mScroll = 0;
    mListCount = 0;
    mRow = 0;
    switch (mListKind) {
        case 1:
            BuildListKind1(p);
            break;
        case 2:
            BuildListKind2(p);
            break;
        case 8:
            BuildListKind8(p);
            break;
        case 9:
            BuildListKind9(p);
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
            BuildListKind10(p);
            break;
        case 12:
            BuildListKind12();
            break;
        case 13:
            BuildListKind13(p);
            break;
        case 15:
            BuildListKind15();
            break;
        case 16:
            BuildListKind16(p);
            break;
        case 17:
            BuildListKind17(p);
            break;
    }
    FreeBlock(n);
    if (IsFileDetailFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

u16 MenuFile::GetSortedFileEntry(ZukanSortRow *a, u16 b) {
    switch (mListFilter) {
        case 49:
            return a[b].mFilter49Entry;
        case 50:
            return a[b].mFilter50Entry;
        case 51:
            return a[b].mFilter51Entry;
        case 52:
            return a[b].mFilter52Entry;
        case 48:
            return a[b].mFilter48Entry;
        case 1:
            return a[b].mFilter1Entry;
        case 2:
            return a[b].mFilter2Entry;
        case 3:
            return a[b].mFilter3Entry;
        case 4:
            return a[b].mFilter4Entry;
        case 5:
            return a[b].mFilter5Entry;
        case 6:
            return a[b].mFilter6Entry;
        case 7:
            return a[b].mFilter7Entry;
        case 8:
            return a[b].mFilter8Entry;
        case 9:
            return a[b].mFilter9Entry;
        case 0:
        default:
            return 0;
    }
}

void MenuFile::BuildListKind1(ZukanSortRow *a) {
    s32 r = mListData.mSeenCount;
    u16 k = 0;
    s32 j;
    u16 v;
    switch (mListFilter) {
        case 46:
            for (j = 0; j < 213; j++) {
                while (k < 214) {
                    k = k + 1;
                    if (r != 0) {
                        if (IsFilePokemonSeenOnly(k) != 0 || IsFilePokemonCaptured(k) != 0) {
                            r = r - 1;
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
                    v = GetSortedFileEntry(a, k);
                    k = k + 1;
                    if (IsFilePokemonSeenOnly(v) != 0 || IsFilePokemonCaptured(v) != 0) {
                        mListEntries[j] = v;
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

void MenuFile::BuildListKind2(ZukanSortRow *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = GetSortedFileEntry(a, k);
            k = k + 1;
            if (v != 0) {
                if (IsFilePokemonSeenOnly(v) != 0 || IsFilePokemonCaptured(v) != 0) {
                    mListEntries[j] = v;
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

void MenuFile::BuildListKind8(ZukanSortRow *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = GetSortedFileEntry(a, k);
            k = k + 1;
            if (v != 0) {
                if (IsFilePokemonCaptured(v) != 0) {
                    mListEntries[j] = v;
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

void MenuFile::BuildListKind9(ZukanSortRow *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = GetSortedFileEntry(a, k);
            k = k + 1;
            if (v != 0) {
                if (IsFilePokemonCaptured(v) != 0) {
                    mListEntries[j] = v;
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
    u16 t = mListFilter - 10;
    if (mListFilter < 10 || t > 16) {
        return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            PokemonZukanEntry v = mListData.mPokemonEntries[k];
            if ((v.mTypeIndex == t || v.mSecondTypeIndex == t) && IsFilePokemonCaptured(k) != 0) {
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
    u16 t = mListFilter - 10;
    if (mListFilter < 10 || mListFilter > 27) {
        return;
    }
    k = 0;
    if (mListFilter == 27) {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                PokemonZukanEntry v = mListData.mPokemonEntries[k];
                if ((v.mSpecies == 191 || v.mSpecies == 193) && IsFilePokemonCaptured(k) != 0) {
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
                PokemonZukanEntry v = mListData.mPokemonEntries[k];
                if (v.mSpecies != 0 &&
                    t == gPokemonDataTable->mEntries[v.mSpecies].mRecord->mCaptureParams->mLineType &&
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
    s32 t;
    u16 k;
    s32 j;
    switch (mListFilter) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        case 38:
            t = 28;
            break;
        case 40:
            t = 17;
            break;
        case 42:
            t = 18;
            break;
        case 43:
            t = 24;
            break;
        case 44:
            t = 23;
            break;
        case 45:
            t = 30;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            PokemonZukanEntry v = mListData.mPokemonEntries[k];
            if (v.mSpecies != 0 && t == gPokemonDataTable->mEntries[v.mSpecies].mRecord->mFieldParams->mWazaKind &&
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

void MenuFile::BuildListKind10(ZukanSortRow *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = GetSortedFileEntry(a, k);
            k = k + 1;
            if (v != 0) {
                if (IsFilePokemonSeenOnly(v) != 0 || IsFilePokemonCaptured(v) != 0) {
                    mListEntries[j] = v;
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
    s16 *q = &mListCount;
    for (; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            if (IsFileYakumonoSeen(k) != 0 || IsFileYakumonoReactionSeen(k) != 0) {
                mListEntries[j] = k;
                *q = *q + 1;
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void MenuFile::BuildListKind13(ZukanSortRow *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = GetSortedFileEntry(a, k);
            k = k + 1;
            if (v != 0) {
                if (IsFileYakumonoSeen(v) != 0 || IsFileYakumonoReactionSeen(v) != 0) {
                    mListEntries[j] = v;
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
    s32 t;
    u16 k;
    s32 j;
    s32 x;
    s32 y;
    switch (mListFilter) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            YakumonoZukanEntry v = mListData.mYakumonoEntries[k];
            for (x = 0; x < 4; x++) {
                for (y = 0; y < 4; y++) {
                    if (t == ((YakumonoRow *) ((u8 *) gYakumonoCsv->mYakumono + v.mYakumonoId * 80))
                                 ->mRequirements[x]
                                 .mRequiredAmounts[y]
                                 .mId) {
                        if (IsFileYakumonoSeen(k) != 0 || IsFileYakumonoReactionSeen(k) != 0) {
                            mListEntries[j] = k;
                            mListCount = mListCount + 1;
                        }
                        x = 4;
                        y = x;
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

void MenuFile::BuildListKind16(ZukanSortRow *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = GetSortedFileEntry(a, k);
            k = k + 1;
            if (v != 0) {
                if (IsFileYakumonoReactionSeen(v) != 0) {
                    mListEntries[j] = v;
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

void MenuFile::BuildListKind17(ZukanSortRow *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = GetSortedFileEntry(a, k);
            k = k + 1;
            if (v != 0) {
                if (IsFileYakumonoReactionSeen(v) != 0) {
                    mListEntries[j] = v;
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
    PokemonZukanEntry v = mListData.mPokemonEntries[entry];
    if (IsZukanEntrySeenOnly(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], v.mSpeciesNo) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::IsFilePokemonCaptured(s32 entry) {
    PokemonZukanEntry v = mListData.mPokemonEntries[entry];
    if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], v.mSpeciesNo) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::IsFileYakumonoSeen(s32 entry) {
    YakumonoZukanEntry v = mListData.mYakumonoEntries[entry];
    if (IsYakumonoEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], v.mYakumonoId) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::IsFileYakumonoReactionSeen(s32 entry) {
    YakumonoZukanEntry v = mListData.mYakumonoEntries[entry];
    if (IsYakumonoReactionSeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], v.mYakumonoId) == 1) {
        return 1;
    }
    return 0;
}

void MenuFile::LoadFileDetailBg() {
    DataFile u;
    CompressibleFile f;
    u32 n;
    u32 m;
    BgDesc *p;
    BgData *c;
    ClearDataFile(&u);
    InitFile(&f);
    if (mDetailBgFile == 0) {
        OpenCompressibleFile(&f, "menubg/poke_menu.dat");
        n = GetFileDataSize(&f);
        OpenCompressibleFile(&f, "menubg/menu_yaku.dat");
        m = GetFileDataSize(&f);
        if (n < m) {
            n = GetFileDataSize(&f);
        }
        mDetailBgFile = AllocBlock(((n >> 2) + 1) << 2);
        SetBgScreenEntryCount(&mDetailBg, 0x800);
        SetBgScreenMap(&mDetailBg, mDetailScreenMap);
        InitBg(&mDetailBg, 5, 0x2800, 0x60, 0x800);
    }
    if (mListData.mHoldsPokemonList != 0) {
        OpenCompressibleFile(&f, "menubg/poke_menu.dat");
    } else {
        OpenCompressibleFile(&f, "menubg/menu_yaku.dat");
    }
    ReadFileData(&f, mDetailBgFile, 0);
    DC_FlushRange(mDetailBgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mDetailBgFile, GetFileDataSize(&f));
    p = (BgDesc *) GetDataFileEntry(&u, 0);
    c = p->mChars;
    if (mListData.mHoldsPokemonList == 0) {
        c->mSize = 0x1060;
    }
    SetupBg(&mDetailBg, p, 5, 0, 0);
    if (IsFileDetailFileOpen(&f) != 0) {
        FS_CloseFile(&f);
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

void MenuFile::PrintFilePokemonDetail(s32 a) {
    u16 *r = (u16 *) AllocBlock(200);
    u16 t = 125;
    PokemonZukanEntry v = mListData.mPokemonEntries[a];
    u32 b = v.mSpeciesNo;
    FontHolder *g;
    u16 *p;
    void *w;
    s32 x;
    s32 y;
    if (mDetailPage != 0) {
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        g = LoadFilePokemonFont();
        SetTextFont(&mTextPrinter, g->mFont);
        SetTextColors(&mTextPrinter, 2, 3, 1);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 2, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        if (IsFilePokemonCaptured(a) == 0) {
            x = AppendMenuMessageAt(0, r, 0xd40070, 0);
        } else {
            x = AppendTextAt(0, r,
                             b == 0xd5 ? GetPokemonBunrui(gMessageTextMgr, b, mDeoxysForm)
                                       : GetPokemonBunrui(gMessageTextMgr, b, 0),
                             0);
        }
        AppendMenuMessageAt(x, r, 0xd4002d, 1);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, r);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        SetTextStart(&mTextPrinter, 2, 0);
        ClearTextBuffer(&mTextPrinter);
        p = GetKindText(gMessageTextMgr, 22, 0xd40077);
        PrintText(&mTextPrinter, p);
        if (IsFilePokemonCaptured(a) == 0) {
            AppendMenuMessageAt(0, r, 0xd40070, 1);
        } else {
            u16 c = v.mUnk_04;
            y = AppendMenuMessageAt(AppendUnpaddedNumberAt(0, r, c / 100, 0), r, 0xd40089, 0);
            AppendMenuMessageAt(AppendNumberAt(y, r, c % 100, 2, 1, 0), r, 0xd4008a, 1);
        }
        mTextPrinter.mPenX = 40;
        PrintText(&mTextPrinter, r);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        SetTextStart(&mTextPrinter, 2, 0);
        ClearTextBuffer(&mTextPrinter);
        p = GetKindText(gMessageTextMgr, 22, 0xd40078);
        PrintText(&mTextPrinter, p);
        if (IsFilePokemonCaptured(a) == 0) {
            x = AppendMenuMessageAt(0, r, 0xd40070, 0);
        } else {
            u16 d = v.mUnk_06;
            y = AppendMenuMessageAt(AppendUnpaddedNumberAt(0, r, d / 10, 0), r, 0xd4006d, 0);
            x = AppendNumberAt(y, r, d % 10, 1, 1, 0);
        }
        AppendMenuMessageAt(x, r, 0xd4006f, 1);
        mTextPrinter.mPenX = 40;
        PrintText(&mTextPrinter, r);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        p = GetKindText(gMessageTextMgr, 22, 0xd40074);
        PrintText(&mTextPrinter, p);
        mTextPrinter.mPenX = 40;
        if (IsFilePokemonCaptured(a) == 0) {
            AppendMenuMessageAt(0, r, 0xd40070, 1);
            PrintText(&mTextPrinter, r);
        } else {
            u8 q = v.mSecondTypeIndex;
            u8 o = v.mTypeIndex;
            if (o == q) {
                AppendMenuMessageAt(0, r, gTypeNameTextIds[o], 1);
                PrintText(&mTextPrinter, r);
            } else {
                mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
                x = AppendMenuMessageAt(0, r, gTypeNameTextIds[o], 0);
                x = AppendMenuMessageAt(x, r, 0xd40072, 0);
                AppendMenuMessageAt(x, r, gTypeNameTextIds[q], 1);
                PrintText(&mTextPrinter, r);
                mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
            }
        }
        SetTextColors(&mTextPrinter, 2, 3, 1);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
        t += 0x80;
    } else {
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        g = LoadFilePokemonFont();
        SetTextFont(&mTextPrinter, g->mFont);
        SetTextColors(&mTextPrinter, 2, 3, 1);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 2, 0);
        SetTextSpacing(&mTextPrinter, 0, 3);
        x = AppendMenuMessageAt(0, r, 0xd40073, 0);
        x = AppendMenuMessageAt(x, r, 0xd4007e, 0);
        AppendNumberAt(x, r, a, 3, 1, 1);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, r);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0xfa0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        p = GetKindText(gMessageTextMgr, 22, 0xd40079);
        PrintText(&mTextPrinter, p);
        mTextPrinter.mPenX = 75;
        if (IsFilePokemonCaptured(a) == 0) {
            p = GetKindText(gMessageTextMgr, 22, 0xd40070);
            PrintText(&mTextPrinter, p);
        } else {
            p = GetKindText(gMessageTextMgr, 22,
                            gTypeNameTextIds[gPokemonDataTable->mEntries[v.mSpecies].mRecord->mTypeIndex]);
            PrintText(&mTextPrinter, p);
        }
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x13a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        p = GetKindText(gMessageTextMgr, 22, 0xd40075);
        PrintText(&mTextPrinter, p);
        if (IsFilePokemonCaptured(a) == 0) {
            mTextPrinter.mPenX = 75;
            p = GetKindText(gMessageTextMgr, 22, 0xd40070);
            PrintText(&mTextPrinter, p);
        } else if (gPokemonDataTable->mEntries[v.mSpecies].mRecord->mFieldParams->mWazaKind == 0) {
            mTextPrinter.mPenX = 75;
            p = GetKindText(gMessageTextMgr, 22, 0xd40056);
            PrintText(&mTextPrinter, p);
        }
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x17a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 16, 2, &mDetailTextPixels);
        ClearTextBuffer(&mTextPrinter);
        p = GetKindText(gMessageTextMgr, 22, 0xd40076);
        PrintText(&mTextPrinter, p);
        if (IsFilePokemonCaptured(a) == 0) {
            AppendMenuMessageAt(0, r, 0xd40070, 1);
        } else if (v.mSpecies != 0) {
            AppendMenuMessageAt(
                0, r, gLineTypeTextIds[gPokemonDataTable->mEntries[v.mSpecies].mRecord->mCaptureParams->mLineType], 1);
        } else {
            AppendTextAt(0, r, data_020e8548, 1);
        }
        mTextPrinter.mPenX = 75;
        PrintText(&mTextPrinter, r);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG1CharSub(mTextPrinter.mPixels, 0x1ba0, mTextPrinter.mPixelsSize);
        t += 0x80;
    }
    SetTextBuffer(&mTextPrinter, 10, 2, &mDetailTextPixels);
    ClearTextBuffer(&mTextPrinter);
    if (IsFilePokemonSeenOnly(a) != 0 || IsFilePokemonCaptured(a) != 0) {
        if (b == 0xd5) {
            PrintTextCentered(&mTextPrinter, GetPokemonName(gMessageTextMgr, b, mDeoxysForm));
        } else {
            PrintTextCentered(&mTextPrinter, GetPokemonName(gMessageTextMgr, b, 0));
        }
    } else {
        PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd40070));
    }
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, t << 5, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, &mDetailTextPixels);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 22, 0xd4007f));
    AppendNumberAt(0, r, mListData.mCapturedCount, 3, 0, 1);
    mTextPrinter.mPenX = 80;
    PrintText(&mTextPrinter, r);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    LoadBG0CharSub(w, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 28, 5, &mDetailTextPixels);
    if (IsFilePokemonCaptured(a) == 0) {
        p = GetKindText(gMessageTextMgr, 22, 0xd40070);
    } else {
        p = GetKindText(gMessageTextMgr, 20, b);
    }
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, p);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    LoadBG0CharSub(w, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0, mTextPrinter.mPixelsSize);
    FreeBlock(r);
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

void MenuFile::PrintFileYakumonoDetail(u16 a) {
    u16 *r = (u16 *) AllocBlock(200);
    YakumonoZukanEntry v = mListData.mYakumonoEntries[a];
    FontHolder *g;
    u16 *t;
    void *w;
    SetTextBuffer(&mTextPrinter, 14, 2, &mDetailTextPixels);
    g = LoadFileYakumonoFont();
    SetTextFont(&mTextPrinter, g->mFont);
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
    g = LoadFileYakumonoFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, data_020e8548);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0x13e0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 13, 2, &mDetailTextPixels);
    g = LoadFileYakumonoFont();
    SetTextFont(&mTextPrinter, g->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    t = GetKindText(gMessageTextMgr, 1, gYakumonoCsv->mYakumono[v.mYakumonoId].mNameTextId);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG1CharSub(mTextPrinter.mPixels, 0x1760, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 15, 2, &mDetailTextPixels);
    AppendNumberAt(AppendMenuMessageAt(0, r, 0xd4007f, 0), r, mListData.mCapturedCount, 2, 0, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextColors(&mTextPrinter, 2, 4, 1);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, r);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    LoadBG0CharSub(w, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x20, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 28, 5, &mDetailTextPixels);
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 5);
    t = GetKindText(gMessageTextMgr, 2, gYakumonoCsv->mYakumono[v.mYakumonoId].mDescriptionTextId);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, t);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    w = mTextPrinter.mPixels;
    LoadBG0CharSub(w, GetBlockOffset(GetBgCharsBlock(&mMesBg)) + 0x3e0, mTextPrinter.mPixelsSize);
    FreeBlock(r);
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
            mTitleIcon.mUnk_0e4c = 3;
            mTitleIcon.mUnk_0e50 = 4;
            mTitleIcon.mUnk_0e52 = 0;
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
        mTitleIcon.mUnk_0e4c = 4;
        mTitleIcon.mUnk_0e50 = 4;
        mTitleIcon.mUnk_0e52 = 0;
        OpenLineScrollSplit(gLineScrollMgr, 16);
    }
}

void MenuFile::PlaceDetailObjs() {
    s32 i;
    u16 a;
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
    a = mListEntries[mScroll + mRow];
    if (mListData.mHoldsPokemonList != 0) {
        PokemonZukanEntry v = mListData.mPokemonEntries[a];
        func_020701d0(data_020f4724, (v.mPictureOffsetX + 67 - mDetailScrollX) & 0x1ff, v.mPictureOffsetY + 112);
    } else {
        YakumonoZukanEntry v = mListData.mYakumonoEntries[a];
        func_020701d0(data_020f4724, (v.mPictureOffsetX + 63 - mDetailScrollX) & 0x1ff, v.mPictureOffsetY + 106);
    }
}

enum Unk02078ac0A { Unk02078ac0A_0 };

void MenuFile::ShowSelectedPicture() {
    u16 a = mListEntries[mScroll + mRow];
    PokemonZukanEntry v = mListData.mPokemonEntries[a];
    Unk02078ac0A g = (Unk02078ac0A) v.mSpecies;
    u16 c = v.mSpeciesNo;
    if (g != 0 && (IsFilePokemonSeenOnly(a) != 0 || IsFilePokemonCaptured(a) != 0)) {
        if (c == 213) {
            func_02070318(data_020f4724, mDeoxysForm);
            mDeoxysForm = mDeoxysForm + 1;
            if (mDeoxysForm == 4) {
                mDeoxysForm = 0;
            }
        } else {
            func_02070578(data_020f4724, c, 0);
        }
    } else {
        func_0207018c(data_020f4724, 1);
    }
}

void MenuFile::ShowSelectedWazaIcons() {
    u16 a = mListEntries[mScroll + mRow];
    s32 c;
    s32 d;
    s32 e;
    if (mListData.mHoldsPokemonList != 0) {
        PokemonZukanEntry v = mListData.mPokemonEntries[a];
        u32 b = v.mSpecies;
        s32 i;
        for (i = 0; i < 3; i++) {
            SetObjParked(mWazaIconObjs[i], 1);
        }
        if (mDetailPage == 0 && b != 0) {
            c = LookupWazaKindAnim(this, gPokemonDataTable->mEntries[b].mRecord->mFieldParams->mWazaKind);
            d = GetWazaIconCount(gPokemonDataTable, b);
            if (c != -1) {
                if (IsFilePokemonCaptured(a) == 1) {
                    e = 0;
                    for (i = 0; i < d; i++) {
                        SetObjPosition(mWazaIconObjs[i], i * 16 + 194 - mDetailScrollX, 88);
                        SetObjAnim(mWazaIconObjs[i], c);
                        SetObjParked(mWazaIconObjs[i], e);
                    }
                }
            }
        }
        mShowsPokemon = 1;
    } else {
        mShowsPokemon = 0;
    }
}

CaptureWinObj::CaptureWinObj(s16 a, s16 b)
    : mUnk_04(0), mUnk_08(0), mUnk_0c(0), mUnk_0e(a), mUnk_10(b), mUnk_12(0), mUnk_14(0), mUnk_16(0), mUnk_18(0),
      mUnk_1a(0) {}

CaptureWinObj::~CaptureWinObj() {
    if (mUnk_04 != 0) {
        delete mUnk_04;
    }
    if (mUnk_08 != 0) {
        FreeBlock(mUnk_08);
    }
}

static inline u32 GetCaptureWinBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsCaptureWinFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void CaptureWinObj::func_02078718() {
    Obj *p = mUnk_04;
    if (p != 0) {
        switch (mUnk_0c) {
            case 1:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    mUnk_0c = 2;
                    ResetObjAnim(mUnk_04);
                    SetObjAnim(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 2:
                if (mUnk_0e > mUnk_12) {
                    mUnk_0e = mUnk_0e - 16;
                    if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                } else if (mUnk_0e < mUnk_12) {
                    mUnk_0e = mUnk_0e + 16;
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                }
                if (mUnk_10 > mUnk_14) {
                    mUnk_10 = mUnk_10 - 16;
                    if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                } else if (mUnk_10 < mUnk_14) {
                    mUnk_10 = mUnk_10 + 16;
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                }
                if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                    mUnk_1a = mUnk_1a - 1;
                    if (mUnk_1a == 0) {
                        mUnk_0c = 3;
                        ResetObjAnim(mUnk_04);
                        SetObjAnim(mUnk_04, 1);
                    }
                }
                break;
            case 3:
                if (IsObjAnimFinished(p) != 0) {
                    func_020786c4(mUnk_0e, mUnk_10);
                }
                break;
            case 4:
                func_v4();
                break;
            case 5:
                mUnk_0c = 6;
                ResetObjAnim(mUnk_04);
                SetObjAnim(mUnk_04, 3);
                func_v3();
                break;
            case 6:
                if (IsObjAnimFinished(p) != 0) {
                    mUnk_0c = 7;
                    ResetObjAnim(mUnk_04);
                    SetObjAnim(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 7:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_0e - 16;
                        if (mUnk_0e < mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    } else if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_0e + 16;
                        if (mUnk_0e > mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    }
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_10 - 16;
                        if (mUnk_10 < mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    } else if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_10 + 16;
                        if (mUnk_10 > mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    }
                    if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                        mUnk_0c = 0;
                    }
                }
                break;
        }
        SetObjPosition(mUnk_04, mUnk_0e + mUnk_16, mUnk_10 + mUnk_18);
    }
}

void CaptureWinObj::func_020786ec(s32 a, s32 b, s32 c, u8 d) {
    if (d != 0) {
        func_020785e4(1, a, b);
        mUnk_1a = c;
    } else {
        func_020786c4(a, b);
    }
}

void CaptureWinObj::func_020786c4(s32 a, s32 b) {
    mUnk_0c = 4;
    ResetObjAnim(mUnk_04);
    SetObjAnim(mUnk_04, 2);
    func_v2();
    mUnk_0e = a;
    mUnk_10 = b;
}

void CaptureWinObj::func_020785fc(const char *a) {
    DataFile c;
    CompressibleFile d;
    u8 *e;
    ClearDataFile(&c);
    InitFile(&d);
    if (mUnk_08 == 0) {
        OpenCompressibleFile(&d, a);
        mUnk_08 = AllocBlock(GetCaptureWinBufferSize(&d, 1));
        ReadFileData(&d, mUnk_08, 0);
        DC_FlushRange(mUnk_08, GetFileDataSize(&d));
        LoadDataFileData(&c, mUnk_08, GetFileDataSize(&d));
        e = GetDataFileEntry(&c, 0);
        mUnk_04 = new Obj(0x1020);
        SetObjDesc(mUnk_04, e, 2, 1);
        SetObjPriority(mUnk_04, 0);
        SetObjPosition(mUnk_04, mUnk_0e, mUnk_10);
        SetObjReverseParts(mUnk_04, 1);
    }
    if (IsCaptureWinFileOpen(&d)) {
        FS_CloseFile(&d);
    }
}

void CaptureWinObj::func_020785e4(s32 a, s32 b, s32 c) {
    mUnk_0c = a;
    if (b != -1) {
        mUnk_12 = b;
    }
    if (c != -1) {
        mUnk_14 = c;
    }
}

CaptureNameWinObj::CaptureNameWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
}

CaptureNameWinObj::~CaptureNameWinObj() {
    if (mUnk_1c != 0) {
        FreeBlock(mUnk_1c);
    }
}

void CaptureNameWinObj::func_020784ec() {
    DataFile c;
    CompressibleFile d;
    func_020785fc("menu/menu_capwin1.dat");
    if (mUnk_1c == 0) {
        ClearDataFile(&c);
        InitFile(&d);
        OpenCompressibleFile(&d, "menubg/menu_capwin1_paPalt.dat");
        mUnk_1c = AllocBlock(GetCaptureWinBufferSize(&d, 1));
        ReadFileData(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, GetFileDataSize(&d));
        LoadDataFileData(&c, mUnk_1c, GetFileDataSize(&d));
        mUnk_20 = (u8 **) GetDataFileEntry(&c, 0);
        if (IsCaptureWinFileOpen(&d)) {
            FS_CloseFile(&d);
        }
    }
}

void CaptureNameWinObj::func_v4() {
    if (mUnk_24 == 0) {
        QueueSubObjPalette(mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 60) {
        QueueSubObjPalette(mUnk_04, *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 62) {
        QueueSubObjPalette(mUnk_04, *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 64) {
        QueueSubObjPalette(mUnk_04, *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 66) {
        QueueSubObjPalette(mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 68) {
        QueueSubObjPalette(mUnk_04, *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 70) {
        QueueSubObjPalette(mUnk_04, *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 72) {
        QueueSubObjPalette(mUnk_04, *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 74) {
        mUnk_24 = -1;
    }
    mUnk_24 = mUnk_24 + 1;
}

void CaptureNameWinObj::func_v2() {
    mUnk_24 = 0;
}

void CaptureNameWinObj::func_v3() {}

enum Unk02078154A { Unk02078154A_0 };

CaptureTimeWinObj::CaptureTimeWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_34 = 0;
}

CaptureTimeWinObj::~CaptureTimeWinObj() {
    for (s32 i = 0; i < 5; i++) {
        Obj *p = mUnk_20[i];
        if (p != 0) {
            delete p;
        }
    }
    if (mUnk_1c != 0) {
        FreeBlock(mUnk_1c);
    }
}

void CaptureTimeWinObj::func_020782a0() {
    DataFile c;
    CompressibleFile d;
    u8 *e;
    func_020785fc("menu/menu_capwin3.dat");
    if (mUnk_1c == 0) {
        ClearDataFile(&c);
        InitFile(&d);
        OpenCompressibleFile(&d, "menu/menu_capture.dat");
        mUnk_1c = AllocBlock(GetCaptureWinBufferSize(&d, 1));
        ReadFileData(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, GetFileDataSize(&d));
        LoadDataFileData(&c, mUnk_1c, GetFileDataSize(&d));
        e = GetDataFileEntry(&c, 0);
        mUnk_20[0] = new Obj(0x20);
        SetObjDesc(mUnk_20[0], e, 1, 1);
        SetObjPriority(mUnk_20[0], 0);
        SetObjParked(mUnk_20[0], 1);
        for (s32 i = 1; i < 5; i++) {
            mUnk_20[i] = new Obj(*mUnk_20[0]);
        }
        if (IsCaptureWinFileOpen(&d)) {
            FS_CloseFile(&d);
        }
    }
}

void CaptureTimeWinObj::func_v2() {
    func_02078154();
    for (s32 i = 0; i < 5; i++) {
        SetObjParked(mUnk_20[i], 0);
    }
}

void CaptureTimeWinObj::func_02078238(s32 a, s32 b, s32 c, u32 d, u8 e) {
    switch (d) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 17:
        case 18:
            return;
        default:
            func_020786ec(a, b, c, e);
            break;
    }
}

void CaptureTimeWinObj::func_v3() {
    for (s32 i = 0; i < 5; i++) {
        SetObjParked(mUnk_20[i], 1);
    }
}

void CaptureTimeWinObj::func_v4() {
    func_02078154();
}

void CaptureTimeWinObj::func_02078154() {
    Unk02078154A b;
    s32 a;
    a = mUnk_16;
    b = (Unk02078154A) mUnk_18;
    SetObjAnim(mUnk_20[0], mUnk_34 / 600 % 10);
    b = (Unk02078154A) (b + 125);
    SetObjPosition(mUnk_20[0], a + 166, b);
    SetObjAnim(mUnk_20[1], mUnk_34 / 60 % 10);
    SetObjPosition(mUnk_20[1], a + 182, b);
    SetObjAnim(mUnk_20[2], 10);
    SetObjPosition(mUnk_20[2], a + 197, b);
    SetObjAnim(mUnk_20[3], mUnk_34 % 60 * 100 / 600 + 11);
    SetObjPosition(mUnk_20[3], a + 205, b);
    SetObjAnim(mUnk_20[4], mUnk_34 % 60 * 100 / 60 % 10 + 11);
    SetObjPosition(mUnk_20[4], a + 219, b);
}

void CaptureTimeWinObj::func_02078150(u32 a) {
    mUnk_34 = a;
}

CaptureExpWinObj::CaptureExpWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = 0;
    mUnk_2c = 0;
}

CaptureExpWinObj::~CaptureExpWinObj() {
    Obj *p = mUnk_20;
    if (p != 0) {
        delete p;
    }
    if (mUnk_1c != 0) {
        FreeBlock(mUnk_1c);
    }
    if (mUnk_24 != 0) {
        FreeBlock(mUnk_24);
    }
}

void CaptureExpWinObj::func_02077f80() {
    DataFile c;
    CompressibleFile d;
    u8 *e;
    func_020785fc("menu/menu_capwin2.dat");
    ClearDataFile(&c);
    InitFile(&d);
    if (mUnk_1c == 0) {
        OpenCompressibleFile(&d, "menu/menu_capicon.dat");
        mUnk_1c = AllocBlock(GetCaptureWinBufferSize(&d, 1));
        ReadFileData(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, GetFileDataSize(&d));
        LoadDataFileData(&c, mUnk_1c, GetFileDataSize(&d));
        e = GetDataFileEntry(&c, 0);
        mUnk_20 = new Obj(0x60);
        SetObjDesc(mUnk_20, e, 3, 1);
        SetObjPriority(mUnk_20, 0);
        SetObjPosition(mUnk_20, -64, -200);
        SetObjParked(mUnk_20, 0);
        SetObjReverseParts(mUnk_20, 1);
    }
    if (mUnk_24 == 0) {
        OpenCompressibleFile(&d, "menubg/menu_capwin2_paPalt.dat");
        mUnk_24 = AllocBlock(GetCaptureWinBufferSize(&d, 1));
        ReadFileData(&d, mUnk_24, 0);
        DC_FlushRange(mUnk_24, GetFileDataSize(&d));
        LoadDataFileData(&c, mUnk_24, GetFileDataSize(&d));
        mUnk_28 = (u8 **) GetDataFileEntry(&c, 0);
    }
    if (IsCaptureWinFileOpen(&d)) {
        FS_CloseFile(&d);
    }
}

void CaptureExpWinObj::func_02077f08(s32 a, s32 b, s32 c, s32 d, u8 e) {
    switch (d) {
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
            SetObjAnim(mUnk_20, 4);
            break;
        case 2:
        case 3:
        case 4:
        case 12:
            SetObjAnim(mUnk_20, 0);
            break;
        case 1:
        case 7:
        case 9:
        case 13:
            SetObjAnim(mUnk_20, 1);
            break;
    }
    func_020786ec(a, b, c, e);
}

void CaptureExpWinObj::func_v2() {
    SetObjPosition(mUnk_20, 200, 47);
    mUnk_2c = 0;
}

void CaptureExpWinObj::func_v3() {
    SetObjPosition(mUnk_20, -64, -200);
}

void CaptureExpWinObj::func_v4() {
    if (mUnk_2c == 0) {
        QueueSubObjPalette(mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 60) {
        QueueSubObjPalette(mUnk_04, *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 62) {
        QueueSubObjPalette(mUnk_04, *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 64) {
        QueueSubObjPalette(mUnk_04, *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 66) {
        QueueSubObjPalette(mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 68) {
        QueueSubObjPalette(mUnk_04, *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 70) {
        QueueSubObjPalette(mUnk_04, *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 72) {
        QueueSubObjPalette(mUnk_04, *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 74) {
        mUnk_2c = -1;
    }
    mUnk_2c = mUnk_2c + 1;
}

MenuCapture::MenuCapture(const Unk020737c8D &a)
    : MenuBase(a), mUnk_3b68(0), mCapture1File(0), mCapture3File(0), mCapture2File(0), mUnk_3b78(0), mCapture1Bg(0),
      mCapture3Bg(0), mCapture2Bg(0), mUnk_3c18(0), mCapture3PaletteFile(0), mColorPaletteFile(0), mCapture2BgDesc(0),
      mUnk_3c28(0), mCapture3Palettes(0), mColorPalettes(0), mNameWindow(80, -28), mTimeWindow(0x138, 127),
      mExpWindow(0x138, 47), mUnk_3cc4(0), mPaletteFrames(15), mPaletteIndex(0), mPictureState(0), mPictureFrames(0),
      mShownSpecies(0), mPendingSpecies(0), mShownPokemonId(0), mPendingPokemonId(0), mPictureBobY(0), mBobFrames(0),
      mBobbingUp(0), mMenuIcons(0, 3), mYesNoIcons(0, 2), mChoice(-1), mPickedIcon(-1), mNextMenuId(0), mState(0),
      mWindowOffsetSet(0) {
    DataFile c;
    CompressibleFile d;
    BgDesc *e;
    mNameWindow.func_020784ec();
    mTimeWindow.func_020782a0();
    mExpWindow.func_02077f80();
    ClearDataFile(&c);
    InitFile(&d);
    SetSubVisiblePlanes(this, 22);
    QueueCallTwoArgs(gCallQueue, 128, 0, 0);
    QueueCallTwoArgs(gCallQueue, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 1;
    OpenCompressibleFile(&d, "menubg/menu_capture1.dat");
    mCapture1File = AllocBlock(GetCaptureWinBufferSize(&d, 1));
    ReadFileData(&d, mCapture1File, 0);
    DC_FlushRange(mCapture1File, GetFileDataSize(&d));
    LoadDataFileData(&c, mCapture1File, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_capture1Desc");
    SetBgScreenEntryCount(&mCapture1Bg, 0x400);
    SetBgScreenMap(&mCapture1Bg, &mCapture1ScreenMap);
    InitBg(&mCapture1Bg, 4, 0x4000, 32, 0x400);
    SetupBg(&mCapture1Bg, e, 4, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_capture3.dat");
    mCapture3File = AllocBlock(GetCaptureWinBufferSize(&d, 1));
    ReadFileData(&d, mCapture3File, 0);
    DC_FlushRange(mCapture3File, GetFileDataSize(&d));
    LoadDataFileData(&c, mCapture3File, GetFileDataSize(&d));
    e = (BgDesc *) FindDataFileEntry(&c, "menu_capture3Desc");
    SetBgScreenEntryCount(&mCapture3Bg, 0x800);
    SetBgScreenMap(&mCapture3Bg, &mCapture3ScreenMap);
    InitBg(&mCapture3Bg, 5, 0x2400, 0x60, 0x800);
    SetupBg(&mCapture3Bg, e, 5, 0, 0);
    OpenCompressibleFile(&d, "menubg/menu_capture2.dat");
    mCapture2File = AllocBlock(GetCaptureWinBufferSize(&d, 1));
    ReadFileData(&d, mCapture2File, 0);
    DC_FlushRange(mCapture2File, GetFileDataSize(&d));
    LoadDataFileData(&c, mCapture2File, GetFileDataSize(&d));
    mCapture2BgDesc = (BgDesc *) FindDataFileEntry(&c, "menu_capture2Desc");
    SetBgScreenEntryCount(&mCapture2Bg, 0x400);
    SetBgScreenMap(&mCapture2Bg, &mCapture2ScreenMap);
    InitBg(&mCapture2Bg, 6, 0x1c00, 0x40, 0x400);
    SetupBg(&mCapture2Bg, mCapture2BgDesc, 6, 0, 0);
    OpenCompressibleFile(&d, gColorPaletteFileNames[0]);
    mColorPaletteFile = AllocBlock(GetCaptureWinBufferSize(&d, 1));
    if (a.mCaptureSpeciesNo != 0) {
        ShowCapturePokemon(this, a.mCaptureCharacterId, a.mCaptureSpeciesNo, 0);
        PrintCaptureNames(this);
    } else {
        LoadCaptureBgPalette(this, 0);
        LoadCaptureColorPalette(this, 0);
    }
    StopLineScrollsOfKind(gLineScrollMgr, 16, LINE_SCROLL_TYPE_SPLIT);
    if (IsCaptureWinFileOpen(&d)) {
        FS_CloseFile(&d);
    }
}

MenuCapture::~MenuCapture() {
    MenuCapture *t = this;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    if (t->mColorPaletteFile != 0) {
        FreeBlock(t->mColorPaletteFile);
    }
    if (t->mCapture3PaletteFile != 0) {
        FreeBlock(t->mCapture3PaletteFile);
    }
    if (t->mUnk_3c18 != 0) {
        FreeBlock(t->mUnk_3c18);
    }
    if (t->mUnk_3b68 != 0) {
        FreeBlock(t->mUnk_3b68);
    }
    if (t->mCapture3File != 0) {
        FreeBlock(t->mCapture3File);
    }
    if (t->mCapture2File != 0) {
        FreeBlock(t->mCapture2File);
    }
    if (t->mCapture1File != 0) {
        FreeBlock(t->mCapture1File);
    }
    QueueCallTwoArgs(gCallQueue, 127, 0, 4);
    QueueCallTwoArgs(gCallQueue, 128, 0, 0);
    QueueCallTwoArgs(gCallQueue, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
}

s32 MenuCapture::UpdateMenu() {
    MenuCapture *t = this;
    s32 a;
    func_0208ea0c(&t->mMenuIcons);
    func_0208ea0c(&t->mYesNoIcons);
    t->mNameWindow.func_02078718();
    t->mTimeWindow.func_02078718();
    t->mExpWindow.func_02078718();
    t->mPaletteFrames += 1;
    if (t->mPaletteFrames >= 15) {
        t->mPaletteFrames = 0;
        t->mPaletteIndex += 1;
        if (t->mPaletteIndex >= 16) {
            t->mPaletteIndex = 0;
        }
        QueueBgPaletteWrapper(&t->mCapture3Bg, 5, *t->mCapture3Palettes + (t->mPaletteIndex << 5), 32);
    }
    UpdateCapturePictureBob(this);
    switch (t->mState) {
        case 0:
            ClearCaptureText(this);
            PrintCaptureNames(this);
            if (IsItemObtained(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], 12) == 0) {
                mUnk_0014.mUnk_1f = 0;
            }
            func_0208cc78(this, 10);
            t->mState = 1;
        case 1:
            UpdateCapturePicture(this);
            if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
                a = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                t->mPickedIcon = a;
                switch (t->mPickedIcon) {
                    case 19:
                    case 21:
                    case 23:
                    case 24:
                        gModeMgr->func_v80(0);
                        func_0208e938(&t->mMenuIcons, (s8) (u8) t->mPickedIcon, 5, 5, 2, 4, 4);
                        t->mState = 2;
                        FadeOutMenuScreens(this, 0, 1, 8, 0);
                        t->mNextMenuId = 16;
                        SetupLineScrollSplit(gLineScrollMgr, 16, 11, 5, 127);
                        OpenLineScrollSplit(gLineScrollMgr, 16);
                        break;
                    case 18:
                    case 22:
                        t->mState = 2;
                        func_0208e938(&t->mMenuIcons, (s8) (u8) t->mPickedIcon, 4, 4, 2, 10, 5);
                        gModeMgr->RequestCaptureEnd(0);
                        break;
                    case 20:
                        break;
                }
                if (IsMenuChoiceOpen() != 0) {
                    a = func_0208ea70(&t->mYesNoIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                    if (a == 34) {
                        t->mChoice = 0;
                        mUnk_0004.Play(35);
                        func_0208e938(&t->mYesNoIcons, (s8) (u8) a, 6, 6, 2, 10, 5);
                    }
                }
                a = func_0208ea70(&t->mYesNoIcons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
                switch (a) {
                    case 14:
                        t->mChoice = 0;
                        mUnk_0004.Play(36);
                        func_0208e938(&t->mYesNoIcons, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        t->mChoice = 1;
                        mUnk_0004.Play(37);
                        func_0208e938(&t->mYesNoIcons, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 2:
            if (IsMenuCloseDone() != 0) {
                if (t->mNextMenuId != 0) {
                    return t->mNextMenuId;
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
        mUnk_0014.mUnk_08 = 24;
        mUnk_0014.mUnk_0a = -32;
    }
    SetupLineScrollSplit(gLineScrollMgr, 16, 11, 5, 127);
    OpenLineScrollSplit(gLineScrollMgr, 16);
    mNextMenuId = 0;
}

s32 MenuCapture::IsMenuCloseDone() {
    return IsSubScreenFadeDone(this);
}

s32 MenuCapture::GetMenuPick(s32 a, s32 b) {
    MenuCapture *t = this;
    u8 r;
    if (func_0208e8e8(&t->mMenuIcons)) {
        r = func_0208ea70(&t->mMenuIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&t->mYesNoIcons)) {
        r = func_0208ea70(&t->mYesNoIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

void MenuCapture::OpenMenuIconSet(s32 a) {
    MenuCapture *t = this;
    UnkStruct_0208fbf8 **p;
    s32 i;
    s32 j;
    s32 k;
    switch (a) {
        case 16:
            if (gModeMgr->IsCompeRunning(0) == 0) {
                if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
                    func_0208ee40(&t->mMenuIcons, 16, 0);
                } else {
                    func_0208ee40(&t->mMenuIcons, 17, 0);
                }
            } else {
                func_0208ee40(&t->mMenuIcons, 20, 0);
            }
            i = func_0208eac8(&t->mMenuIcons, 23);
            j = func_0208eac8(&t->mMenuIcons, 22);
            k = func_0208eac8(&t->mMenuIcons, 24);
            if (i == -1) {
                i = func_0208eac8(&t->mMenuIcons, 19);
            }
            if (i != -1) {
                if (t->mMenuIcons.mUnk_48[i] != 0) {
                    func_0208f5ec(t->mMenuIcons.mUnk_48[i], 0x116, 214);
                }
            }
            if (j != -1) {
                p = &t->mMenuIcons.mUnk_48[j];
                if (*p != 0) {
                    func_0208fbcc(*p, -24, 214);
                }
                if (*p != 0) {
                    func_0208f5ec(*p, -24, 214);
                }
            }
            if (k != -1) {
                p = &t->mMenuIcons.mUnk_48[k];
                if (*p != 0) {
                    func_0208fbcc(*p, 0x116, -24);
                }
                if (*p != 0) {
                    func_0208f5ec(*p, 0x116, -24);
                }
            }
            break;
        case 15:
            func_0208ee58(&t->mYesNoIcons, 15, 128, 96, 30, 0);
            t->mChoice = -1;
            break;
    }
}

void MenuCapture::CloseMenuIconSet(s32 a) {
    MenuCapture *t = this;
    switch (a) {
        case 16:
            func_0208e938(&t->mMenuIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
        case 18:
            func_0208e938(&t->mYesNoIcons, 0, 6, 6, 2, 10, 5);
            break;
    }
}

void MenuCapture::SlideInMenuIcon(s32 a) {
    MenuCapture *t = this;
    s32 i = func_0208eac8(&t->mMenuIcons, (s8) a);
    UnkStruct_0208fbf8 **p;
    UnkStruct_0208fbf8 *q;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mMenuIcons, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mMenuIcons, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mMenuIcons, 24);
        }
    }
    if (i != -1) {
        p = &t->mMenuIcons.mUnk_48[i];
        q = *p;
        if (q != 0 && q->mUnk_0cc1 == 1) {
            q->mUnk_0ca0 = 1;
        }
        if (*p != 0) {
            func_0208f7d4(*p, 4, 0);
        }
        if (*p != 0) {
            func_0208f878(*p, 0);
        }
    }
}

void MenuCapture::SlideOutMenuIcon(s32 a) {
    MenuCapture *t = this;
    s32 i = func_0208eac8(&t->mMenuIcons, (s8) a);
    UnkStruct_0208fbf8 **p;
    UnkStruct_0208fbf8 *q;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mMenuIcons, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mMenuIcons, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mMenuIcons, 24);
        }
    }
    if (i != -1) {
        p = &t->mMenuIcons.mUnk_48[i];
        q = *p;
        if (q != 0 && q->mUnk_0cc1 == 1) {
            q->mUnk_0ca0 = 4;
        }
        if (*p != 0) {
            func_0208f7d4(*p, 4, 0);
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

void MenuCapture::SetMenuShownTime(s32 a) {
    MenuCapture *t = this;
    t->mTimeWindow.func_02078150(a);
}

void MenuCapture::SetMenuIconKindParked(s32 a, s32 b) {
    MenuCapture *t = this;
    s32 i = func_0208eac8(&t->mMenuIcons, (s8) a);
    UnkStruct_0208fbf8 **p;
    if (i == -1) {
        if (a == 18) {
            i = func_0208eac8(&t->mMenuIcons, 22);
        } else if (a == 19) {
            i = func_0208eac8(&t->mMenuIcons, 23);
        } else if (a == 21) {
            i = func_0208eac8(&t->mMenuIcons, 24);
        }
    }
    if (i != -1) {
        p = &t->mMenuIcons.mUnk_48[i];
        if (*p != 0) {
            func_0208f878(*p, b);
        }
        if (*p != 0) {
            func_0208f674(*p, b == 0);
        }
    }
}

void MenuCapture::ShowMenuCapturePokemon(s32 a, s32 b) {
    MenuCapture *t = this;
    t->mPendingPokemonId = a;
    t->mPendingSpecies = b;
    mUnk_0014.mCaptureSpeciesNo = b;
    mUnk_0014.mCaptureCharacterId = a;
}

enum Unk02076dd0A { Unk02076dd0A_0 };

void ShowCapturePokemon(MenuCapture *owner, u16 pokemonId, u16 species, u8 animated) {
    MenuCapture *menu = owner;
    u8 lineType;
    if (menu->mShownPokemonId == 0) {
        menu->mShownSpecies = species;
        menu->mShownPokemonId = pokemonId;
        if ((u16) (menu->mShownSpecies + 0xffe4) <= 1) {
            if (animated == 0) {
                func_02070418(data_020f4724, menu->mShownSpecies, "standObjDesc", 0);
                menu->mPictureState = 4;
            } else {
                func_02070418(data_020f4724, menu->mShownSpecies, "walk_standObjDesc", 1);
                menu->mPictureState = 3;
            }
            func_020701d0(data_020f4724, 78, 130 - menu->mPictureBobY);
        } else {
            func_02070578(data_020f4724, menu->mShownSpecies, 0);
            if (animated == 0) {
                func_020701d0(data_020f4724, 78, 130);
                menu->mPictureState = 4;
            } else {
                func_020701d0(data_020f4724, 144, 0);
                menu->mPictureState = 1;
            }
        }
        Unk02076dd0A tableIndex = (Unk02076dd0A) menu->mShownPokemonId;
        lineType = gPokemonDataTable->mEntries[tableIndex].mRecord->mCaptureParams->mLineType;
        menu->mNameWindow.func_020786ec(80, 20, 32, animated);
        menu->mTimeWindow.func_02078238(200, 127, 16, lineType, animated);
        menu->mExpWindow.func_02077f08(200, 47, 10, lineType, animated);
        LoadCaptureBgPalette(owner, lineType);
        LoadCaptureColorPalette(owner, lineType);
        menu->mPictureFrames = 0;
    }
}

void MenuCapture::HideMenuCapturePokemon() {
    MenuCapture *t = this;
    if ((u16) (t->mShownSpecies + 0xffe4) <= 1) {
        func_02070418(data_020f4724, t->mShownSpecies, "stand_walkObjDesc", 1);
        func_020701d0(data_020f4724, 78, 130 - t->mPictureBobY);
        t->mPictureState = 6;
    } else {
        t->mPictureState = 5;
        t->mPictureFrames = 0;
    }
    t->mNameWindow.func_020785e4(5, 80, -28);
    t->mTimeWindow.func_020785e4(5, 0x138, 127);
    t->mExpWindow.func_020785e4(5, 0x138, 47);
    LoadCaptureBgPalette(this, 0);
    LoadCaptureColorPalette(this, 0);
    if (t->mPendingPokemonId == 0) {
        mUnk_0014.mCaptureSpeciesNo = 0;
        mUnk_0014.mCaptureCharacterId = 0;
    }
}

void UpdateCapturePicture(MenuCapture *owner) {
    MenuCapture *menu = owner;
    s32 x;
    s32 y;
    switch (menu->mPictureState) {
        case 0:
            if (menu->mPendingPokemonId != 0) {
                ShowCapturePokemon(owner, menu->mPendingPokemonId, menu->mPendingSpecies, 1);
                menu->mPendingPokemonId = 0;
                menu->mPendingSpecies = 0;
                PrintCaptureNames(owner);
            }
            break;
        case 1:
            menu->mPictureFrames += 1;
            x = (s16) func_020701b8(data_020f4724);
            y = (s16) func_020701a0(data_020f4724);
            y = (s16) (y + menu->mPictureFrames / 3 * 2);
            func_020701d0(data_020f4724, (s16) (x - 4), y);
            if ((s16) (x - 4) <= 78) {
                menu->mPictureFrames = 0;
                menu->mPictureState = 2;
                func_020701d0(data_020f4724, 78, 130);
            }
            break;
        case 3:
            if (IsMenuPictureAnimDone(data_020f4724) != 0) {
                func_02070418(data_020f4724, menu->mShownSpecies, "standObjDesc", 1);
                menu->mPictureState = 4;
            }
            func_020701d0(data_020f4724, 78, 130 - menu->mPictureBobY);
            break;
        case 2: {
            menu->mPictureFrames += 1;
            if (menu->mPictureFrames < 5) {
                s32 hopOffsets[5] = {0, 3, 5, 4, 2};
                func_020701d0(data_020f4724, 78, 130 - hopOffsets[menu->mPictureFrames]);
            } else {
                func_020701d0(data_020f4724, 78, 130);
                menu->mPictureState = 4;
            }
            break;
        }
        case 4:
            func_020701d0(data_020f4724, 78, 130 - menu->mPictureBobY);
            if (menu->mPendingPokemonId != 0) {
                owner->HideMenuCapturePokemon();
            }
            break;
        case 5:
            menu->mPictureFrames += 1;
            x = (s16) func_020701b8(data_020f4724);
            y = (s16) func_020701a0(data_020f4724);
            y = (s16) (y - (4 - menu->mPictureFrames / 3));
            func_020701d0(data_020f4724, (s16) (x - 2), y);
            if ((s16) (x - 2) <= -8) {
                menu->mPictureState = 0;
                menu->mShownSpecies = 0;
                menu->mShownPokemonId = 0;
                func_0207018c(data_020f4724, 1);
            }
            break;
        case 6:
            func_020701d0(data_020f4724, 78, 130 - menu->mPictureBobY);
            if (IsMenuPictureAnimDone(data_020f4724) != 0) {
                menu->mPictureState = 0;
                menu->mShownSpecies = 0;
                menu->mShownPokemonId = 0;
                func_0207018c(data_020f4724, 1);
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
                      menu->mTimeWindow.mUnk_04->mCharsVram->mBlock->mStart + 0x1a0, menu->mTextPrinter.mPixelsSize);
    SetTextBuffer(&menu->mTextPrinter, 10, 2, menu->mTextPixels + 0x420);
    SetTextColors(&menu->mTextPrinter, 2, 3, 1);
    menu->mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    if (menu->mShownPokemonId != 0) {
        text = GetPokemonName(gMessageTextMgr, menu->mShownSpecies, 0);
    } else {
        text = data_020e8548;
    }
    ClearTextBuffer(&menu->mTextPrinter);
    PrintTextCentered(&menu->mTextPrinter, text);
    DC_FlushRange(menu->mTextPrinter.mPixels, menu->mTextPrinter.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) menu->mTextPrinter.mPixels,
                      menu->mNameWindow.mUnk_04->mCharsVram->mBlock->mStart + 0xc0, menu->mTextPrinter.mPixelsSize);
}

void MenuCapture::SetMenuWindowOffset(s32 *a) {
    MenuCapture *t = this;
    s32 b;
    s32 c;
    t->mWindowOffsetSet = 1;
    b = a[0] >> 8;
    c = a[2] >> 8;
    QueueCallTwoArgs(gCallQueue, 128, b, c);
    QueueCallTwoArgs(gCallQueue, 129, b, c);
    t->mNameWindow.mUnk_16 = b;
    t->mNameWindow.mUnk_18 = c;
    t->mTimeWindow.mUnk_16 = b;
    t->mTimeWindow.mUnk_18 = c;
    t->mExpWindow.mUnk_16 = b;
    t->mExpWindow.mUnk_18 = c;
}

void MenuCapture::ClearMenuWindowOffset() {
    MenuCapture *t = this;
    if (t->mWindowOffsetSet != 0) {
        t->mWindowOffsetSet = 0;
        QueueCallTwoArgs(gCallQueue, 128, 0, 0);
        QueueCallTwoArgs(gCallQueue, 129, 0, 0);
        t->mNameWindow.mUnk_16 = 0;
        t->mNameWindow.mUnk_18 = 0;
        t->mTimeWindow.mUnk_16 = 0;
        t->mTimeWindow.mUnk_18 = 0;
        t->mExpWindow.mUnk_16 = 0;
        t->mExpWindow.mUnk_18 = 0;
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

MenuContest::MenuContest(const Unk020737c8D &a)
    : MenuBase(a), mBgFile(0), mBg(0), mMenuIcons(0, 3), mYesNoIcons(0, 2), mChoice(-1), mStandObjDesc(0), mObjFile(0),
      mLabelObj(0), mShownTime(-1), mShownScore(-1), mShownRemovedCount(-1), mPendingAmount(0), mInputDisabled(0) {
    SetSubVisiblePlanes(this, 20);
    LoadContestBg(this);
    LoadContestObjs(this);
    PrintContestLabels(this);
    func_0208cc78(this, 10);
}

MenuContest::~MenuContest() {
    for (s32 i = 0; i < 4; i++) {
        Obj *p = mRemovedCountDigitObjs[i];
        if (p != 0) {
            delete p;
        }
    }
    for (s32 i = 0; i < 7; i++) {
        Obj *p = mScoreDigitObjs[i];
        if (p != 0) {
            delete p;
        }
    }
    for (s32 i = 0; i < 3; i++) {
        Obj *p = mTimeMarkObjs[i];
        if (p != 0) {
            delete p;
        }
    }
    for (s32 i = 0; i < 5; i++) {
        Obj *p = mTimeDigitObjs[i];
        if (p != 0) {
            delete p;
        }
    }
    {
        Obj *p = mLabelObj;
        if (p != 0) {
            delete p;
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
    s32 a;
    s32 b;
    func_0208ea0c(&mMenuIcons);
    func_0208ea0c(&mYesNoIcons);
    UpdateContestTimeDisplay();
    UpdateContestScoreDisplay();
    UpdateContestRemovedDisplay();
    if (mInputDisabled == 0) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            a = GetMenuPick(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            if (a == 18 || a == 22) {
                mInputDisabled = 1;
                func_0208e938(&mMenuIcons, (s8) (u8) a, 4, 4, 2, 10, 5);
                gModeMgr->RequestCaptureEnd(0);
            }
        }
        b = GetContestPick(this, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        switch (b) {
            case 14:
                mChoice = 0;
                mUnk_0004.Play(36);
                func_0208e938(&mYesNoIcons, (s8) (u8) b, 6, 6, 2, 10, 5);
                break;
            case 15:
                mChoice = 1;
                mUnk_0004.Play(37);
                func_0208e938(&mYesNoIcons, (s8) (u8) b, 6, 6, 2, 10, 5);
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

s32 MenuContest::GetMenuPick(s32 a, s32 b) {
    u8 r;
    if (func_0208e8e8(&mMenuIcons)) {
        r = func_0208ea70(&mMenuIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    if (func_0208e8e8(&mYesNoIcons)) {
        r = func_0208ea70(&mYesNoIcons, a, b);
        if (r != 0) {
            return r;
        }
    }
    return -1;
}

s32 GetContestPick(MenuContest *menu, s32 x, s32 y) {
    if (func_0208e8bc(&menu->mYesNoIcons)) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            u8 icon = func_0208ea70(&menu->mYesNoIcons, x, y);
            if (icon != 0) {
                return icon;
            }
        }
        if (gMenuKeysEnabled == 1 && menu->mYesNoIcons.mUnk_6c == 0) {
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

void MenuContest::OpenMenuIconSet(s32 a) {
    UnkStruct_0208fbf8 **t;
    s32 i;
    switch (a) {
        case 19:
            func_0208ee40(&mMenuIcons, 20, 0);
            i = func_0208eac8(&mMenuIcons, 22);
            t = &mMenuIcons.mUnk_48[i];
            if (mMenuIcons.mUnk_48[i] != 0) {
                func_0208fbcc(mMenuIcons.mUnk_48[i], -24, 214);
            }
            if (*t != 0) {
                func_0208f5ec(*t, -24, 214);
            }
            break;
        case 15:
            func_0208ee58(&mYesNoIcons, 15, 128, 96, 30, 0);
            mChoice = -1;
            break;
    }
}

void MenuContest::CloseMenuIconSet(s32 a) {
    switch (a) {
        case 19:
            func_0208e938(&mMenuIcons, 0, 6, 6, 2, 10, 5);
            break;
        case 15:
            func_0208e938(&mYesNoIcons, 0, 6, 6, 2, 10, 5);
            break;
    }
}

void MenuContest::SlideInMenuIcon(s32 a) {
    s32 i = func_0208eac8(&mMenuIcons, (signed char) a);
    UnkStruct_0208fbf8 **t;
    if (i == -1 && a == 18) {
        i = func_0208eac8(&mMenuIcons, 22);
    }
    if (i != -1) {
        UnkStruct_0208fbf8 *q;
        t = &mMenuIcons.mUnk_48[i];
        q = mMenuIcons.mUnk_48[i];
        if (q != 0 && q->mUnk_0cc1 == 1) {
            q->mUnk_0ca0 = 1;
        }
        if (*t != 0) {
            func_0208f7d4(*t, 8, 0);
        }
        if (*t != 0) {
            func_0208f878(*t, 0);
        }
    }
}

void MenuContest::SlideOutMenuIcon(s32 a) {
    s32 i = func_0208eac8(&mMenuIcons, (signed char) a);
    UnkStruct_0208fbf8 **t;
    if (i == -1 && a == 18) {
        i = func_0208eac8(&mMenuIcons, 22);
    }
    if (i != -1) {
        UnkStruct_0208fbf8 *q;
        t = &mMenuIcons.mUnk_48[i];
        q = mMenuIcons.mUnk_48[i];
        if (q != 0 && q->mUnk_0cc1 == 1) {
            q->mUnk_0ca0 = 4;
        }
        if (*t != 0) {
            func_0208f7d4(*t, 8, 0);
        }
    }
}

void MenuContest::SlideOutMenuEscapeIcons() {
    SlideOutMenuIcon(18);
}

void MenuContest::AddMenuContestAmount(s32 a) {
    mPendingAmount += a;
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
    u32 v;
    u32 a;
    u32 h;
    u32 m;
    u32 s;
    s32 i;

    a = mPendingAmount;
    if (a != 0) {
        if ((s32) a < 20) {
            gModeMgr->NopModeBase(0, a);
            mPendingAmount = 0;
        } else {
            gModeMgr->NopModeBase(0, 20);
            mPendingAmount = mPendingAmount - 20;
        }
    }
    v = gModeMgr->GetPlayerTrialTime(0);
    if (v >= 0x8ca0) {
        v = 0x8c9f;
    }
    if (mShownTime == v) {
        return;
    }
    if (mShownTime > 0x258 && v <= 0x258) {
        for (i = 0; i < 5; i++) {
            mTimeDigitObjs[i]->mPaletteOffset = 1;
        }
        for (i = 0; i < 3; i++) {
            mTimeMarkObjs[i]->mPaletteOffset = 1;
        }
    } else if (mShownTime <= 0x258 && v > 0x258) {
        for (i = 0; i < 5; i++) {
            mTimeDigitObjs[i]->mPaletteOffset = 0;
        }
        for (i = 0; i < 3; i++) {
            mTimeMarkObjs[i]->mPaletteOffset = 0;
        }
    }
    mShownTime = v;
    if (v < 0x8c9f) {
        h = v / 3600;
        m = (v - h * 3600) / 60;
        s = (v % 60) * 100 / 60;
    } else {
        h = 9;
        m = 59;
        s = 99;
    }
    SetObjAnim(mTimeDigitObjs[0], h + 20);
    SetObjAnim(mTimeDigitObjs[1], m / 10 + 20);
    SetObjAnim(mTimeDigitObjs[2], m % 10 + 20);
    SetObjAnim(mTimeDigitObjs[3], s / 10 + 20);
    SetObjAnim(mTimeDigitObjs[4], s % 10 + 20);
}

void MenuContest::UpdateContestScoreDisplay() {
    u32 v;
    s32 i;
    s32 f;

    v = gModeMgr->GetTrialScore(0);
    if (v >= 0x98967f) {
        v = 0x98967f;
    }
    if (mShownScore != v) {
        mShownScore = v;
        f = 1;
        for (i = 0; i < 7; i++) {
            if (f) {
                SetObjParked(mScoreDigitObjs[6 - i], 0);
                SetObjAnim(mScoreDigitObjs[6 - i], v % 10 + 10);
                v = v / 10;
                if (v == 0) {
                    f = 0;
                }
            } else {
                SetObjParked(mScoreDigitObjs[6 - i], 1);
            }
        }
    }
}

void MenuContest::UpdateContestRemovedDisplay() {
    u32 v;
    s32 i;
    s32 f;

    v = gModeMgr->GetTrialRemovedCount(0);
    if (v >= 0x270f) {
        v = 0x270f;
    }
    if (mShownRemovedCount != v) {
        mShownRemovedCount = v;
        f = 1;
        for (i = 0; i < 4; i++) {
            if (f) {
                SetObjParked(mRemovedCountDigitObjs[3 - i], 0);
                SetObjAnim(mRemovedCountDigitObjs[3 - i], v % 10);
                v = v / 10;
                if (v == 0) {
                    f = 0;
                }
            } else {
                SetObjParked(mRemovedCountDigitObjs[3 - i], 1);
            }
        }
    }
}

MenuClearChecker::MenuClearChecker(const Unk020737c8D &a)
    : MenuPlayerSub(a), mRecord1BgFile(0), mRecord2BgFile(0), mRecord1Bg(0), mRecord2Bg(0), mRecord2IconFile(0),
      mRecord1IconFile(0), mCloseButton(0), mScrollBar(3) {
    mScrollY = 0;
    mState = 0;
    mScrollState = 0;
    mScroll = 0;
    mRowsMoving = 0;
    SetBgHandleBg(*this, 2);
    LoadPlayerSub(this);
    PrintPlayerDataIfLoaded(this);
    func_0208e818(&mTitleIcon, data_020ea990[9].mUnk_00);
    SetObjPosition(&mTitleIcon.mUnk_0e00, 24, -32);
    SetObjParked(&mTitleIcon.mUnk_0e00, 0);
    mTitleIcon.mUnk_0e4c = 3;
    mTitleIcon.mUnk_0e50 = 8;
    mTitleIcon.mUnk_0e52 = 0;
}

MenuClearChecker::~MenuClearChecker() {
    s32 i;
    WhitePaletteCursorObj *p;

    p = mCloseButton;
    if (p != 0) {
        delete p;
    }
    for (i = 0; i < 4; i++) {
        p = mRowObjs[i];
        if (p != 0) {
            delete p;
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
    s32 a;
    s32 b;
    s32 v1;
    s32 e;
    s32 v2;
    s32 f1;
    s32 t1;
    s32 u1;
    s32 h1;
    s32 f2;
    s32 h2;
    s32 f3;
    s32 t3;
    s32 u3;
    s32 h3;
    s32 f4;
    s32 h4;
    s32 i;
    s32 r;
    s32 t2;
    s32 t4;
    u8 c;
    u8 d;

    func_0208e6f4(&mTitleIcon);
    UpdatePlayerSub(this);
    switch (mState) {
        case 0:
            LoadClearCheckerBg(this);
            LoadClearCheckerIcons(this);
            mState = 2;
            func_0208cc78(this, 10);
            break;
        case 2:
            if (IsMainScreenFadeDone(this) == 0) {
                break;
            }
            a = gInputMgr->mInput.mTouchX;
            b = gInputMgr->mInput.mTouchY;
            func_0208dc20(&mScrollBar, a, b);
            if (mRowsMoving == 1) {
                for (i = 0; i < 4; i++) {
                    if (mRowObjs[i]->mCursorObj.mUnk_7c != 0) {
                        break;
                    }
                    if (mRowObjs[i]->mCursorObj.mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 4) {
                    mRowsMoving = 0;
                }
            }
            if (mRowsMoving == 0) {
                c = mScrollBar.mUnk_15;
                d = mScroll;
                if (c != d) {
                    e = d + 3;
                    r = e % 4;
                    if (d < c) {
                        if (c - d > 1) {
                            mScroll = c - 1;
                            f1 = 0;
                            h1 = 0;
                            for (i = 0; i < 4; i++) {
                                v1 = mScroll + i;
                                PrintClearCheckerValue(this, v1 % 4, (signed char) v1);
                                func_0208e020(&mRowObjs[(mScroll + i) % 4]->mCursorObj, f1);
                                t1 = GetObjX(&mRowObjs[0]->mCursorObj);
                                func_0208e140(&mRowObjs[(mScroll + i) % 4]->mCursorObj, t1, i * 48 + 64);
                                u1 = GetObjX(&mRowObjs[i]->mCursorObj);
                                func_0208e468(&mRowObjs[(mScroll + i) % 4]->mCursorObj, u1, (i - 1) * 48 + 64, h1, 16);
                            }
                        } else {
                            PrintClearCheckerValue(this, r, (signed char) e);
                            t2 = GetObjX(&mRowObjs[0]->mCursorObj);
                            func_0208e140(&mRowObjs[r]->mCursorObj, (s16) t2, 0xd0);
                            f2 = 0;
                            h2 = 0;
                            for (i = 0; i < 4; i++) {
                                t2 = GetObjX(&mRowObjs[i]->mCursorObj);
                                func_0208e468(&mRowObjs[(mScroll + i) % 4]->mCursorObj, t2, (i - 1) * 48 + 64, f2, 16);
                                func_0208e020(&mRowObjs[(mScroll + i) % 4]->mCursorObj, h2);
                            }
                        }
                        StartClearCheckerScroll(this, 2);
                        mScroll = mScroll + 1;
                    } else {
                        if (d - c > 1) {
                            mScroll = c;
                            f3 = 0;
                            h3 = 0;
                            for (i = 0; i < 4; i++) {
                                v2 = mScroll + i;
                                PrintClearCheckerValue(this, v2 % 4, (signed char) v2);
                                func_0208e020(&mRowObjs[(mScroll + i) % 4]->mCursorObj, f3);
                                t3 = GetObjX(&mRowObjs[0]->mCursorObj);
                                func_0208e140(&mRowObjs[(mScroll + i) % 4]->mCursorObj, t3, (i - 1) * 48 + 64);
                                u3 = GetObjX(&mRowObjs[i]->mCursorObj);
                                func_0208e468(&mRowObjs[(mScroll + i) % 4]->mCursorObj, u3, i * 48 + 64, h3, 16);
                            }
                        } else {
                            PrintClearCheckerValue(this, r, (signed char) (d - 1));
                            t4 = GetObjX(&mRowObjs[0]->mCursorObj);
                            func_0208e140(&mRowObjs[r]->mCursorObj, (s16) t4, 16);
                            f4 = 0;
                            h4 = 0;
                            for (i = 0; i < 4; i++) {
                                t4 = GetObjX(&mRowObjs[i]->mCursorObj);
                                func_0208e468(&mRowObjs[(mScroll + i) % 4]->mCursorObj, t4, ((i + 1) % 4) * 48 + 64, f4,
                                              16);
                                func_0208e020(&mRowObjs[(mScroll + i) % 4]->mCursorObj, h4);
                            }
                            mScroll = mScroll - 1;
                        }
                        StartClearCheckerScroll(this, 1);
                    }
                    mRowsMoving = 1;
                    if (mScrollBar.mUnk_18 != 0) {
                        mUnk_0004.Play(0x25);
                    }
                }
            }
            if (IsClearCheckerCloseChosen(a, b)) {
                mUnk_0004.Play(0x20);
                func_0208df44(&mCloseButton->mCursorObj, 0, 1, 1, 0, 0);
                mTitleIcon.mUnk_0e4c = 4;
                mTitleIcon.mUnk_0e50 = 8;
                mTitleIcon.mUnk_0e52 = 0;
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
                mUnk_0014.mUnk_08 = 24;
                mUnk_0014.mUnk_0a = -32;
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

int MenuClearChecker::IsClearCheckerCloseChosen(int a, int b) {
    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
        if (IsPointInTouchArea(&mCloseButton->mCursorObj, a, b)) {
            return 1;
        }
    } else {
        if (GetPressedKeys(&gInputMgr->mInput) & 2) {
            return 1;
        }
        if (GetPressedKeys(&gInputMgr->mInput) & 8) {
            mUnk_0014.mCloseRequested = 1;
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
    DataFile u;
    CompressibleFile f;
    BgDesc *b;
    ClearDataFile(&u);
    InitFile(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    QueueCallThreeArgs(gCallQueue, 39, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 74, 1, 0, 1, 4);
    OpenCompressibleFile(&f, "menubg/menu_record2_R.dat");
    if (mRecord2BgFile == 0) {
        mRecord2BgFile = AllocBlock(GetClearCheckerBufferSize(&f, 1));
    }
    ReadFileData(&f, mRecord2BgFile, 0);
    DC_FlushRange(mRecord2BgFile, GetFileDataSize(&f));
    LoadDataFileData(&u, mRecord2BgFile, GetFileDataSize(&f));
    b = (BgDesc *) GetDataFileEntry(&u, 0);
    SetBgScreenEntryCount(&mRecord2Bg, 0x800);
    SetBgScreenMap(&mRecord2Bg, &mScreenMaps[0x800]);
    InitBg(&mRecord2Bg, 2, 0x2c00, 0x20, 0x800);
    SetupBg(&mRecord2Bg, b, 2, 0, 0);
    QueueCallTwoArgs(gCallQueue, 97, 0, 0);
    if (IsClearCheckerFileOpen(&f) != 0) {
        FS_CloseFile(&f);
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
        func_0208e074(&owner->mCloseButton->mCursorObj, desc, 0, 1, 2, 1, 1);
        func_0208e140(&owner->mCloseButton->mCursorObj, 204, 24);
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
        func_0208e074(&owner->mRowObjs[0]->mCursorObj, desc, 0, 0, 2, 1, 0);
        func_0208e140(&owner->mRowObjs[0]->mCursorObj, 112, 64);
        SetCursorObjAnim(&owner->mRowObjs[0]->mCursorObj, 0);
        SetCursorObjPriority(&owner->mRowObjs[0]->mCursorObj, 1, 1);
        PrintClearCheckerValue(owner, 0, 0);
        for (i = 1; i < 4; i++) {
            cursorCopy = new WhitePaletteCursorObj(owner->mRowObjs[0]->mCursorObj);
            owner->mRowObjs[i] = cursorCopy;
            func_0208e140(&owner->mRowObjs[i]->mCursorObj, 112, i * 48 + 64);
            SetCursorObjAnim(&owner->mRowObjs[i]->mCursorObj, i);
            PrintClearCheckerValue(owner, i, i);
        }
    }
    PrintClearCheckerButtonLabel(owner);
    owner->mScrollBar.func_v0();
    func_0208dc04(&owner->mScrollBar, 16, 0);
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
            gMessageTextMgr->mPokemonId1 = 180;
        } else {
            gMessageTextMgr->mPokemonId1 = 179;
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

MenuDictionary::MenuDictionary(const Unk020737c8D &a)
    : MenuBase(a), mTitleBgFile(0), mListBgFile(0), mEntryBgFile(0), mZitenBgFile(0), mPictureFile(0), mTitleBg(0),
      mViewBg(0), mZitenBg(0), mPictureBg(0), mRowButtonFile(0), mRowMarkFile(0), mCloseButtonFile(0),
      mArrowButtonFile(0), mUnk_7550(0), mUnk_7554(0), mRowButtonObjDesc(0), mRowMarkObjDesc(0), mCloseButtonObjDesc(0),
      mArrowButtonObjDesc(0), mUnk_7568(0), mUnk_756c(0), mCloseButton(0), mUnk_75ac(0), mUnk_75b0(0), mScrollBar(5) {
    s32 i;
    u8 *p;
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
    p = &mEntryCount;
    for (; i < 0x50; i++) {
        if (IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != 0 ||
            IsDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != 0) {
            u8 t = mEntryCount;
            *p = *p + 1;
            mListEntries[t] = i;
        }
    }
    LoadDictionaryData(this);
    LoadDictionaryZitenBg(this);
    LoadDictionaryBgs(this);
    LoadDictionaryIcons(this);
    mScroll = data_020f4724->mDictionaryScroll;
    SetDictionaryView(this, 0);
}

MenuDictionary::~MenuDictionary() {
    WhitePaletteCursorObj *p;
    data_020f4724->mDictionaryScroll = mScroll;
    DeleteDictionaryRowButtons(this);
    DeleteDictionaryArrows(this);
    p = mCloseButton;
    if (p != 0) {
        delete p;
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
    DataFile u;
    CompressibleFile f;
    ClearDataFile(&u);
    InitFile(&f);
    QueueCallThreeArgs(gCallQueue, 0x27, 1, 3, 1);
    QueueCallFourArgs(gCallQueue, 0x4a, 1, 0, 1, 4);
    SetBgScreenEntryCount(&mViewBg, 0x800);
    SetBgScreenMap(&mViewBg, mViewScreenMap);
    InitBg(&mViewBg, 2, 0x4000, 0x20, 0x800);
    if (IsDictionaryFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuDictionary::ReleaseBg() {
    QueueCallThreeArgs(gCallQueue, 0x27, 1, 5, 1);
    QueueCallFourArgs(gCallQueue, 0x4c, 2, 0, 1, 4);
}

s32 MenuDictionary::UpdateMenu() {
    u16 b = gInputMgr->mInput.mTouchX;
    u16 c = gInputMgr->mInput.mTouchY;
    if (mView == 0) {
        return UpdateDictionaryList(b, c);
    } else {
        return UpdateDictionaryEntry(this, b, c);
    }
}

void MenuDictionary::StartMenuClose() {
    FadeOutMenuScreens(this, 1, 1, 10, 0);
    mUnk_0014.mUnk_08 = 24;
    mUnk_0014.mUnk_0a = -32;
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
        func_0208e074(&menu->mCloseButton->mCursorObj, menu->mCloseButtonObjDesc, 0, 2, 2, 1, 1);
        func_0208e140(&menu->mCloseButton->mCursorObj, 0xd7, 0x14);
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
    menu->mScrollBar.func_v0();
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
        func_0208e074(&menu->mRowButtons[0]->mCursorObj, menu->mRowButtonObjDesc, 0, 0, 2, 1, 0);
        func_0208e140(&menu->mRowButtons[0]->mCursorObj, 0x73, 0x31);
        SetCursorObjAnim(&menu->mRowButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&menu->mRowButtons[0]->mCursorObj, 3, 1);
        SetTouchObjArea(&menu->mRowButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -100, -16, 100, 16);
        menu->mRowButtons[0]->mCursorObj.mTouchEnabled = 1;
    }
    for (i = 1; i < 6; i++) {
        if (menu->mRowButtons[i] == 0) {
            cursor = new WhitePaletteCursorObj(menu->mRowButtons[0]->mCursorObj);
            menu->mRowButtons[i] = cursor;
            func_0208e140(&menu->mRowButtons[i]->mCursorObj, 0x73, i * 30 + 0x31);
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
        func_0208e074(&menu->mArrowButtons[0]->mCursorObj, menu->mArrowButtonObjDesc, 0, 2, 2, 1, 0);
        func_0208df64(&menu->mArrowButtons[0]->mCursorObj, 0, 2, 1);
        func_0208e140(&menu->mArrowButtons[0]->mCursorObj, 234, 176);
        SetCursorObjAnim(&menu->mArrowButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&menu->mArrowButtons[0]->mCursorObj, 0, 1);
        SetTouchObjArea(&menu->mArrowButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -12, -8, 16, 8);
        menu->mArrowButtons[0]->mCursorObj.mTouchEnabled = 1;
    }
    if (menu->mArrowButtons[1] == 0) {
        cursor = new WhitePaletteCursorObj(menu->mArrowButtons[0]->mCursorObj);
        menu->mArrowButtons[1] = cursor;
        func_0208df64(&menu->mArrowButtons[1]->mCursorObj, 0, 2, 3);
        func_0208e140(&menu->mArrowButtons[1]->mCursorObj, 22, 176);
        SetCursorObjAnim(&menu->mArrowButtons[1]->mCursorObj, 2);
        SetCursorObjPriority(&menu->mArrowButtons[1]->mCursorObj, 0, 1);
        SetTouchObjArea(&menu->mArrowButtons[1]->mCursorObj, TOUCH_AREA_AT_OBJ, -12, -8, 16, 8);
        menu->mArrowButtons[1]->mCursorObj.mTouchEnabled = 1;
    }
    if (menu->mListIndex == 0) {
        func_0208e140(&menu->mArrowButtons[0]->mCursorObj, 234, 176);
        func_0208e140(&menu->mArrowButtons[1]->mCursorObj, 22, 200);
    } else if (menu->mListIndex >= menu->mEntryCount - 1) {
        func_0208e140(&menu->mArrowButtons[0]->mCursorObj, 234, 200);
        func_0208e140(&menu->mArrowButtons[1]->mCursorObj, 22, 176);
    }
    if (IsDictionaryPrintFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void DeleteDictionaryRowButtons(MenuDictionary *menu) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (menu->mRowButtons[i] != 0) {
            func_0208e448(&menu->mRowButtons[i]->mCursorObj, 0, 0, 0);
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
    (&menu->mTextPrinter)->mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 0, 3);
    SetTextSpacing((&menu->mTextPrinter), 0, 3);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintTextCentered((&menu->mTextPrinter), text);
    DC_FlushRange((&menu->mTextPrinter)->mPixels, (&menu->mTextPrinter)->mPixelsSize);
    pixels = (&menu->mTextPrinter)->mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&menu->mTitleBg)) + 0x400, (&menu->mTextPrinter)->mPixelsSize);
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
            (&menu->mTextPrinter)->mFlags &= ~2;
            SetTextStart((&menu->mTextPrinter), 14, 0);
            SetTextSpacing((&menu->mTextPrinter), 0, 3);
            ClearTextBuffer((&menu->mTextPrinter));
            PrintText((&menu->mTextPrinter), line);
            DC_FlushRange((&menu->mTextPrinter)->mPixels, (&menu->mTextPrinter)->mPixelsSize);
            pixels = (&menu->mTextPrinter)->mPixels;
            LoadBG2Char(pixels, k * 0x780 + GetBlockOffset(GetBgCharsBlock(&menu->mViewBg)),
                        (&menu->mTextPrinter)->mPixelsSize);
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
        (&menu->mTextPrinter)->mFlags &= ~2;
        SetTextStart((&menu->mTextPrinter), 0, 0);
        SetTextSpacing((&menu->mTextPrinter), 0, 3);
        ClearTextBuffer((&menu->mTextPrinter));
        PrintText((&menu->mTextPrinter), line);
        DC_FlushRange((&menu->mTextPrinter)->mPixels, (&menu->mTextPrinter)->mPixelsSize);
        pixels = (&menu->mTextPrinter)->mPixels;
        LoadBG2Char(pixels, k * 0x780 + GetBlockOffset(GetBgCharsBlock(&menu->mViewBg)),
                    (&menu->mTextPrinter)->mPixelsSize);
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
    (&menu->mTextPrinter)->mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 2, 0);
    SetTextSpacing((&menu->mTextPrinter), 0, 3);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintText((&menu->mTextPrinter), text);
    DC_FlushRange((&menu->mTextPrinter)->mPixels, (&menu->mTextPrinter)->mPixelsSize);
    pixels = (&menu->mTextPrinter)->mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&menu->mZitenBg)) + 32, (&menu->mTextPrinter)->mPixelsSize);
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
    (&menu->mTextPrinter)->mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 0, 0);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintText((&menu->mTextPrinter), GetKindText(gMessageTextMgr, 18, 0x00d80002));
    DC_FlushRange((&menu->mTextPrinter)->mPixels, (&menu->mTextPrinter)->mPixelsSize);
    QueueCallFourArgs(gCallQueue, 0x96, (s32) GX_LoadOBJ, (s32) (&menu->mTextPrinter)->mPixels,
                      menu->mCloseButton->mCursorObj.mCharsVram->mBlock->mStart + 0x400,
                      (&menu->mTextPrinter)->mPixelsSize);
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
    (&menu->mTextPrinter)->mFlags &= ~2;
    SetTextStart((&menu->mTextPrinter), 0, 0);
    ClearTextBuffer((&menu->mTextPrinter));
    PrintText((&menu->mTextPrinter), text);
    DC_FlushRange((&menu->mTextPrinter)->mPixels, (&menu->mTextPrinter)->mPixelsSize);
    if (row != 0) {
        row = row * 46 + 88;
        s32 rowOffset = row * 32;
        dest = rowOffset + menu->mRowButtons[0]->mCursorObj.mCharsVram->mBlock->mStart;
    } else {
        dest = menu->mRowButtons[0]->mCursorObj.mCharsVram->mBlock->mStart + 0x580;
    }
    QueueCallFourArgs(gCallQueue, 0x96, (s32) GX_LoadOBJ, (s32) (&menu->mTextPrinter)->mPixels, dest,
                      (&menu->mTextPrinter)->mPixelsSize);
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
            menu->mUnk_0014.mCloseRequested = 1;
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

s32 MenuDictionary::UpdateDictionaryList(u16 a, u16 b) {
    s32 i;
    s32 k;
    s32 m;
    s32 n;
    u8 v5;
    u8 v6;
    switch (mState) {
        case 0:
            CreateDictionaryRowButtons(this);
            PrintDictionaryTitle(this, GetKindText(gMessageTextMgr, 18, 0xd80001));
            k = mScroll % 6;
            for (i = 0; i < 6; i++) {
                m = (k + i) % 6;
                PrintDictionaryRow(this, m,
                                   GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[mScroll + i]].mTitleTextId));
                func_0208e020(&mRowButtons[m]->mCursorObj, 0);
                func_0208e140(&mRowButtons[m]->mCursorObj, GetObjX(&mRowButtons[0]->mCursorObj), i * 30 + 49);
                SetObjParked(mRowMarkObjs[m],
                             IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                     mListEntries[mScroll + i]) == 0);
                func_0208e448(&mRowButtons[m]->mCursorObj, mRowMarkObjs[m], -93, 0);
            }
            if (mEntryCount > 5) {
                func_0208dc04(&mScrollBar, mEntryCount - 5, mScroll);
            } else {
                func_0208dc04(&mScrollBar, 0, 0);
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
            func_0208dc20(&mScrollBar, a, b);
            if (mRowsMoving == 1) {
                for (i = 0; i < 6; i++) {
                    if (mRowButtons[i]->mCursorObj.mUnk_7c != 0) {
                        break;
                    }
                    if (mRowButtons[i]->mCursorObj.mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 6) {
                    mRowsMoving = 0;
                }
            }
            if (mRowsMoving == 0) {
                v5 = mScrollBar.mUnk_15;
                v6 = mScroll;
                if (v5 != v6) {
                    n = (v6 + 5) % 6;
                    if (v6 < v5) {
                        if (v5 - v6 > 1) {
                            mScroll = v5 - 1;
                            for (i = 0; i < 6; i++) {
                                m = (mScroll + i) % 6;
                                PrintDictionaryRow(
                                    this, m,
                                    GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[mScroll + i]].mTitleTextId));
                                func_0208e020(&mRowButtons[m]->mCursorObj, 0);
                                func_0208e140(&mRowButtons[m]->mCursorObj, GetObjX(&mRowButtons[0]->mCursorObj),
                                              i * 30 + 49);
                                func_0208e468(&mRowButtons[m]->mCursorObj, GetObjX(&mRowButtons[i]->mCursorObj),
                                              (i - 1) * 30 + 49, 0, 10);
                                SetObjParked(mRowMarkObjs[m],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mListEntries[mScroll + i]) == 0);
                                func_0208e448(&mRowButtons[m]->mCursorObj, mRowMarkObjs[m], -93, 0);
                            }
                        } else {
                            PrintDictionaryRow(
                                this, n, GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[v6 + 5]].mTitleTextId));
                            SetObjParked(
                                mRowMarkObjs[n],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mListEntries[mScroll + 5]) == 0);
                            func_0208e140(&mRowButtons[n]->mCursorObj, (s16) GetObjX(&mRowButtons[0]->mCursorObj), 199);
                            for (i = 0; i < 6; i++) {
                                m = (mScroll + i) % 6;
                                func_0208e468(&mRowButtons[m]->mCursorObj,
                                              GetDictionaryRowButtonX(&mRowButtons[i]->mCursorObj), (i - 1) * 30 + 49,
                                              0, 10);
                                func_0208e020(&mRowButtons[m]->mCursorObj, 0);
                                if (n != m) {
                                    SetObjParked(mRowMarkObjs[m],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mListEntries[mScroll + i]) == 0);
                                    func_0208e448(&mRowButtons[m]->mCursorObj, mRowMarkObjs[m], -93, 0);
                                }
                            }
                        }
                        mScroll++;
                    } else {
                        if (v6 - v5 > 1) {
                            mScroll = v5;
                            for (i = 0; i < 6; i++) {
                                m = (mScroll + i) % 6;
                                PrintDictionaryRow(
                                    this, m,
                                    GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[mScroll + i]].mTitleTextId));
                                func_0208e020(&mRowButtons[m]->mCursorObj, 0);
                                func_0208e140(&mRowButtons[m]->mCursorObj, GetObjX(&mRowButtons[0]->mCursorObj),
                                              (i - 1) * 30 + 49);
                                func_0208e468(&mRowButtons[m]->mCursorObj, GetObjX(&mRowButtons[i]->mCursorObj),
                                              i * 30 + 49, 0, 10);
                                SetObjParked(mRowMarkObjs[m],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mListEntries[mScroll + i]) == 0);
                                func_0208e448(&mRowButtons[m]->mCursorObj, mRowMarkObjs[m], -93, 0);
                            }
                        } else {
                            PrintDictionaryRow(
                                this, n, GetKindText(gMessageTextMgr, 18, mEntries[mListEntries[v6 - 1]].mTitleTextId));
                            func_0208e140(&mRowButtons[n]->mCursorObj,
                                          (s16) GetDictionaryRowButtonX(&mRowButtons[0]->mCursorObj), 19);
                            SetObjParked(
                                mRowMarkObjs[n],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mListEntries[mScroll - 1]) == 0
                                    ? 1
                                    : 0);
                            for (i = 0; i < 6; i++) {
                                m = (mScroll + i) % 6;
                                func_0208e468(&mRowButtons[m]->mCursorObj,
                                              GetDictionaryRowButtonX(&mRowButtons[i]->mCursorObj),
                                              ((i + 1) % 6) * 30 + 49, 0, 10);
                                func_0208e020(&mRowButtons[m]->mCursorObj, 0);
                                if (n != m) {
                                    SetObjParked(mRowMarkObjs[m],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mListEntries[mScroll + i]) == 0);
                                    func_0208e448(&mRowButtons[m]->mCursorObj, mRowMarkObjs[m], -93, 0);
                                }
                            }
                            mScroll--;
                        }
                    }
                    mRowsMoving = 1;
                    if (mScrollBar.mUnk_18 != 0) {
                        mDictionaryFgm.Play(37);
                    }
                } else {
                    mPickedRow = GetTouchedDictionaryRow(this, a, b);
                }
            }
            if (mPickedRow != -1) {
                mListIndex = mScroll + mPickedRow;
                mEntryIndex = mListEntries[mListIndex];
                SetDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                       mListEntries[mListIndex]);
                func_0208df44(&mRowButtons[mListIndex % 6]->mCursorObj, 0, 0, 1, 0, 0);
                mDictionaryFgm.Play(29);
                mState = 3;
            } else {
                if (IsDictionaryCloseChosen(this, a, b) != 0 || mUnk_0014.mCloseRequested == 1) {
                    func_0208df44(&mCloseButton->mCursorObj, 0, 2, 1, 0, 0);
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
                    mScrollBar.func_v1(1);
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
                func_0208df44(&menu->mCloseButton->mCursorObj, 0, 2, 1, 0, 0);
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
                        func_0208df44(&menu->mArrowButtons[arrow]->mCursorObj, 0, 2, 1, 0, 0);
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
                        func_0208df44(&menu->mArrowButtons[arrow]->mCursorObj, 0, 2, 1, 0, 0);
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
    : mUnk_004(0x22500), mUnk_09c(0), mUnk_0a0(0), mUnk_0a4(0), mUnk_0a8(0), mUnk_0ac(0), mUnk_0b0(0), mUnk_204(0) {
    HSN::HeapExpBase *volatile f;
    HSN::HeapExpBase *e;
    HSN::HeapExpBase *g;
    mUnk_2d0 = 0;
    mListKind = 1;
    mListFilter = 46;
    mYesChosen = 0;
    mDictionaryScroll = 0;
    data_020f4724 = this;
    ClearMenuYesChosen(this);
    SetLineScrollEnabled(gLineScrollMgr, 1);
    SetupLineScrollSplit(gLineScrollMgr, 16, 8, 7, 127);
    LoadHpGaugeFiles(&mUnk_0b4);
    func_0208ce24(&mUnk_208);
    func_02070750(this);
    ClearMenuParams(&mParams);
    mParams.mUnk_1f = 1;
    e = &mUnk_004;
    f = ExchangeWord(&gHeapMgr->mCurrentHeap, &e);
    if (mUnk_0a8 == 0) {
        mUnk_0a8 = new SubTextureObj();
    }
    g = f;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &g);
    reg_GXS_DB_DISPCNT |= 0x10000;
}

inline SubTextureObj::SubTextureObj() : Obj(0x60) {
    mUnk_54 = 0;
    mUnk_58 = 0x6400;
    mUnk_4c = AllocBlock(0x6400);
}

MenuMgr::~MenuMgr() {
    if (mUnk_0a8 != 0) {
        delete mUnk_0a8;
        mUnk_0a8 = 0;
    }
    if (mUnk_09c != 0) {
        delete mUnk_09c;
        mUnk_09c = 0;
    }
}

void func_02071104(MenuMgr *mgr) {
    HSN::HeapExpBase *volatile prevHeap;
    HSN::HeapExpBase *heap;
    HSN::HeapExpBase *restoredHeap;
    UpdateHpGauge(&mgr->mUnk_0b4);
    mgr->mUnk_208.func_v2();
    heap = &mgr->mUnk_004;
    prevHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &heap);
    if (mgr->mUnk_09c != 0) {
        s32 nextMenuId = mgr->mUnk_09c->UpdateMenu();
        if (nextMenuId != mgr->mUnk_0a0) {
            mgr->mUnk_0a4 = nextMenuId;
            mgr->mUnk_2d0 = 1;
        }
    }
    if (mgr->mUnk_2d0 != 0) {
        if (mgr->mUnk_09c != 0) {
            if (mgr->mUnk_09c->IsMenuCloseDone() != 0) {
                func_02070fc4(mgr, mgr->mUnk_0a4);
            }
        } else {
            func_02070fc4(mgr, mgr->mUnk_0a4);
        }
    }
    restoredHeap = prevHeap;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &restoredHeap);
}

void DrawMenuMgr(MenuMgr *mgr) {
    if (mgr->mUnk_09c != 0) {
        mgr->mUnk_09c->DrawMenu();
    }
}

void func_0207107c(MenuMgr *a, s32 b) {
    if (a->mUnk_09c != 0) {
        a->mUnk_09c->StartMenuClose();
    }
    if (b == 1 || b == 2) {
        if (IsItemObtained(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], 12) == 0) {
            a->mUnk_0a4 = 1;
        } else {
            a->mUnk_0a4 = 2;
        }
    } else {
        a->mUnk_0a4 = b;
    }
    a->mUnk_2d0 = 1;
}

void func_02070fc4(MenuMgr *mgr, s32 menuId) {
    Unk020737c8D params;
    if (mgr->mUnk_09c != 0) {
        mgr->mUnk_09c->func_v8(&params);
        delete mgr->mUnk_09c;
        mgr->mUnk_09c = 0;
        mgr->mParams.mUnk_1e = params.mUnk_1e;
        mgr->mParams.mUnk_1f = params.mUnk_1f;
        mgr->mParams.mUnk_08 = params.mUnk_08;
        mgr->mParams.mUnk_0a = params.mUnk_0a;
        mgr->mParams.mCloseRequested = params.mCloseRequested;
        mgr->mParams.mCaptureSpeciesNo = params.mCaptureSpeciesNo;
        mgr->mParams.mCaptureCharacterId = params.mCaptureCharacterId;
    }
    func_02070c90(mgr, menuId, mgr->mParams);
}

void func_02070c90(MenuMgr *mgr, s32 menuId, const Unk020737c8D &params) {
    switch (menuId) {
        case 1:
            mgr->mUnk_09c = new (::operator new(0x8e8)) MenuMiniMapFirst(params);
            break;
        case 2:
            if (gModeMgr->IsCompeRunning(0)) {
                mgr->mUnk_09c = new (::operator new(0x59b4)) MenuMiniMapCapture(params);
            } else {
                mgr->mUnk_09c = new (::operator new(0x59c0)) MenuMiniMapNormal(params);
            }
            break;
        case 3:
            mgr->mUnk_09c = new (::operator new(0x4dc0)) MenuPlayer(params);
            break;
        case 4:
            mgr->mUnk_09c = new (::operator new(0x4d48)) MenuPlayerNoMenu(params);
            break;
        case 5:
            mgr->mUnk_09c = new (::operator new(0x40a4)) MenuNote(params);
            break;
        case 6:
            mgr->mUnk_09c = new (::operator new(0x3368)) MenuNoteTap(params);
            break;
        case 7:
            mgr->mUnk_09c = new (::operator new(0x5500)) MenuMission(params);
            break;
        case 10:
            mgr->mUnk_09c = new (::operator new(0x81b4)) MenuFile(params);
            break;
        case 13:
            mgr->mUnk_09c = new (::operator new(0x60f0)) MenuPokemon(params, 13, 3);
            break;
        case 14:
            mgr->mUnk_09c = new (::operator new(0x5fe8)) MenuPokemonTap(params, 14);
            break;
        case 15:
            mgr->mUnk_09c = new (::operator new(0x60f0)) MenuPokemon(params, 15, 2);
            break;
        case 16:
            mgr->mUnk_09c = new (::operator new(0x60f0)) MenuPokemon(params, 16, 20);
            break;
        case 17:
            mgr->mUnk_09c = new (::operator new(0x5fe8)) MenuPokemonTap(params, 17);
            break;
        case 18:
            mgr->mUnk_09c = new (::operator new(0x5fd0)) MenuPokemonNewEntry(params);
            break;
        case 19:
            mgr->mUnk_09c = new (::operator new(0x5ff4)) MenuYakumono(params);
            break;
        case 20:
            mgr->mUnk_09c = new (::operator new(0x3dc8)) MenuCapture(params);
            break;
        case 21:
            mgr->mUnk_09c = new (::operator new(0x7d38)) MenuSetUp(params);
            break;
        case 27:
            mgr->mUnk_09c = new (::operator new(0xa318)) MenuClearChecker(params);
            break;
        case 28:
            mgr->mUnk_09c = new (::operator new(0x14a4)) MenuContest(params);
            break;
        case 22:
            mgr->mUnk_09c = new (::operator new(0x54f8)) MenuRangerTest(params);
            break;
        case 23:
            mgr->mUnk_09c = new (::operator new(0x54f8)) MenuCaptureCompe(params);
            break;
        case 24:
            mgr->mUnk_09c = new (::operator new(0x4814)) MenuRangerTestRanking(params);
            break;
        case 25:
            mgr->mUnk_09c = new (::operator new(0x4814)) MenuCaptureCompeRanking(params);
            break;
        case 29:
            mgr->mUnk_09c = new (::operator new(0x7650)) MenuDictionary(params);
            break;
    }
    mgr->mUnk_0a0 = menuId;
    mgr->mUnk_2d0 = 0;
}

void func_02070c74(MenuMgr *mgr, s32 mapId) {
    mgr->mParams.mMapId = mapId;
    mgr->mParams.mReturnMenuId = 0;
    func_0207107c(mgr, 2);
}

void func_02070c4c(MenuMgr *mgr, s32 mapId) {
    mgr->mParams.mMapId = mapId;
    mgr->mParams.mReturnMenuId = 0;
    func_02070aac(mgr, 15, 128, 96, 0);
}

void func_02070bfc(MenuMgr *mgr) {
    if (mgr->mUnk_0a0 != 3) {
        mgr->mParams.mUnk_08 = 24;
        mgr->mParams.mUnk_0a = -32;
        mgr->mParams.mDetailsHidden = 0;
        mgr->mParams.mPokeIconOnly = 0;
        mgr->mParams.mReturnMenuId = 0;
        mgr->mParams.mCloseRequested = 0;
        func_0207107c(mgr, 3);
    }
}

void func_02070aac(MenuMgr *a, s32 b, s32 c, s32 d, u8 pokeIconOnly) {
    if (a->mUnk_0a0 == 3) {
        return;
    }
    a->mParams.mUnk_04 = c;
    a->mParams.mUnk_06 = d;
    a->mParams.mUnk_08 = 24;
    a->mParams.mUnk_0a = -32;
    a->mParams.mDetailsHidden = 0;
    a->mParams.mPokeIconOnly = pokeIconOnly;
    a->mParams.mReturnMenuId = 0;
    a->mParams.mCloseRequested = 0;
    switch (b) {
        case 1:
            a->mFgm.Play(29);
            ClearMenuYesChosen(a);
            func_02070788(a);
            func_020707c8(a);
            func_0207107c(a, 3);
            break;
        case 2:
            func_0207107c(a, 4);
            break;
        case 8:
            if (a->mUnk_0a0 != 20) {
                func_0207107c(a, 20);
            }
            break;
        case 7:
            a->mUnk_09c->OpenMenuIconSet(15);
            break;
        case 9:
            a->mUnk_09c->OpenMenuIconSet(18);
            break;
        case 10:
            func_0207107c(a, 15);
            break;
        case 11:
            func_0207107c(a, 22);
            break;
        case 12:
            func_0207107c(a, 23);
            break;
        case 13:
            func_0207107c(a, 24);
            break;
        case 14:
            func_0207107c(a, 25);
            break;
        case 15:
            func_0207107c(a, 6);
            break;
        case 16:
            func_0207107c(a, 28);
            break;
        case 17:
            if (a->mUnk_0a0 == 2) {
                a->mUnk_09c->OpenMenuIconSet(29);
            } else {
                func_02070c74(a, a->mParams.mMapId);
                a->mParams.mReturnMenuId = 29;
            }
            break;
    }
}

void func_02070a8c(MenuMgr *mgr, s32 kind, s32 species, s32 entryNo, u8 detailsHidden) {
    if (mgr->mUnk_0a0 != 3 && mgr->mUnk_0a0 != 20) {
        func_020709e4(mgr, kind, species, entryNo, detailsHidden);
    }
}

void func_020709e4(MenuMgr *mgr, s32 kind, s32 species, s32 entryNo, u8 detailsHidden) {
    mgr->mParams.mSpecies = species;
    mgr->mParams.mEntryNo = entryNo;
    mgr->mParams.mDetailsHidden = detailsHidden;
    mgr->mParams.mPokeIconOnly = 0;
    mgr->mParams.mUnk_04 = 128;
    mgr->mParams.mUnk_06 = 96;
    mgr->mParams.mUnk_08 = 24;
    mgr->mParams.mUnk_0a = -32;
    mgr->mParams.mReturnMenuId = 0;
    mgr->mParams.mCloseRequested = 0;
    switch (kind) {
        case 3:
            func_0207107c(mgr, 14);
            break;
        case 4:
            func_0207107c(mgr, 17);
            break;
        case 5:
            func_0207107c(mgr, 19);
            break;
        case 6:
            func_0207107c(mgr, 18);
            break;
    }
}

void func_020709c4(MenuMgr *mgr, s32 trialIndex) {
    mgr->mParams.mTrialIndex = trialIndex;
    func_02070aac(mgr, 11, 128, 96, 0);
}

int func_02070968(MenuMgr *mgr) {
    s32 menuId = mgr->mUnk_0a0;
    if (mgr->mUnk_0a4 == menuId) {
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

void func_02070950(MenuMgr *mgr) {
    if (func_02070968(mgr)) {
        func_0207107c(mgr, 2);
    }
}

int IsNonDetailMenuOpen(MenuMgr *mgr) {
    if (mgr->mUnk_0a0 == mgr->mUnk_0a4) {
        if (func_020708f0(mgr)) {
            return 0;
        }
        if ((u32) mgr->mUnk_0a0 <= 2) {
            return 0;
        }
    }
    return 1;
}

int func_020708f0(MenuMgr *mgr) {
    if (mgr->mUnk_0a0 == 17 || mgr->mUnk_0a0 == 14 || mgr->mUnk_0a0 == 19) {
        return 1;
    }
    if (mgr->mUnk_0a4 == 17 || mgr->mUnk_0a4 == 14 || mgr->mUnk_0a4 == 19) {
        return 1;
    }
    return 0;
}

int func_020708cc(MenuMgr *mgr, s32 x, s32 y) {
    MenuBase *menu = mgr->mUnk_09c;
    if (menu != 0 && menu->GetMenuPick(x, y) != -1) {
        return 1;
    }
    return 0;
}

int IsMenuMgrChoiceOpen(MenuMgr *mgr) {
    MenuBase *menu = mgr->mUnk_09c;
    if (menu == 0) {
        return 0;
    }
    return menu->IsMenuChoiceOpen();
}

void func_0207089c(MenuMgr *mgr, s32 hitPoints, s32 hpMax) {
    mgr->mUnk_204 = hitPoints;
    SetHpGaugeHpNow(&mgr->mUnk_0b4, hitPoints, hpMax);
}

void func_02070884(MenuMgr *mgr, s32 hitPoints) {
    mgr->mUnk_204 = hitPoints;
    SetHpGaugeHp(&mgr->mUnk_0b4, mgr->mUnk_204);
}

void func_02070878(MenuMgr *mgr, s32 hpMax) {
    SetHpGaugeHpMax(&mgr->mUnk_0b4, hpMax);
}

void func_0207085c(MenuMgr *mgr) {
    if (mgr->mUnk_204 > 0) {
        mgr->mUnk_204 = mgr->mUnk_204 - 1;
    }
    DecrementHpGaugeHp(&mgr->mUnk_0b4);
}

void func_02070838(MenuMgr *mgr) {
    if (mgr->mUnk_204 < 90) {
        mgr->mUnk_204 = mgr->mUnk_204 + 1;
    }
    SetHpGaugeHp(&mgr->mUnk_0b4, mgr->mUnk_204);
}

void func_0207082c(MenuMgr *mgr, s32 value) {
    SetHpGaugePartnerValue(&mgr->mUnk_0b4, value);
}

void func_02070820(MenuMgr *mgr, s32 fraction) {
    SetHpGaugePartnerFraction(&mgr->mUnk_0b4, fraction);
}

void func_02070814(MenuMgr *mgr, s32 max) {
    SetHpGaugePartnerMax(&mgr->mUnk_0b4, max);
}

void func_02070808(MenuMgr *mgr, s32 amount) {
    AddHpGaugePartnerFraction(&mgr->mUnk_0b4, amount);
}

void func_020707e8(MenuMgr *mgr) {
    SetupHpGaugeObjs(&mgr->mUnk_0b4);
    SetHpGaugeParked(&mgr->mUnk_0b4, 0);
    UpdateHpGaugePositions(&mgr->mUnk_0b4);
}

static inline u32 GetMenuPictureBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsMenuPictureFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void func_020707c8(MenuMgr *mgr) {
    SetHpGaugeParked(OFFSET_PTR(InfoHpGauge, mgr, 0xb4), 1);
    PlaceHpGaugeOffScreen(&mgr->mUnk_0b4);
    ReleaseHpGaugeObjs(&mgr->mUnk_0b4);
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

void func_02070798(MenuMgr *mgr, s32 showMode) {
    if (gModeMgr->IsCompeRunning(0)) {
        func_0208cd80(&mgr->mUnk_208, showMode);
    }
}

void func_02070788(MenuMgr *mgr) {
    func_0208cd44(&mgr->mUnk_208);
}

void func_02070750(MenuMgr *mgr) {
    s32 zero = 0;
    s32 i;
    for (i = 0; i < 7; i++) {
        mgr->mUnk_270[i] = zero;
        mgr->mUnk_28c[i] = zero;
    }
    mgr->mUnk_2a8 = zero;
    mgr->mUnk_2aa = zero;
}

void func_02070700(MenuMgr *a, s32 b, s32 c) {
    s32 d;
    for (d = 6; d > 0; d--) {
        a->mUnk_270[d] = a->mUnk_270[d - 1];
        a->mUnk_28c[d] = a->mUnk_28c[d - 1];
    }
    a->mUnk_270[0] = b;
    a->mUnk_28c[0] = c;
    a->mUnk_2a8 = a->mUnk_2a8 + 1;
    a->mUnk_2aa = 1;
}

void ClearMenuYesChosen(MenuMgr *mgr) {
    mgr->mYesChosen = 0;
}

void func_02070578(MenuMgr *mgr, s32 pokemonPictureId, s32 reload) {
    DataFile data;
    CompressibleFile file;
    void *buffer;
    u8 *fileNames;
    if (pokemonPictureId == 0) {
        if (mgr->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(mgr->mUnk_0a8);
        }
        SetObjParked(mgr->mUnk_0a8, 1);
    } else {
        if (mgr->mUnk_0ac == pokemonPictureId && reload == 0) {
            if (mgr->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(mgr->mUnk_0a8);
            }
            func_0208de00(mgr->mUnk_0a8, 1);
        } else if (mgr->mUnk_0ac != 0 && mgr->mUnk_0ac == pokemonPictureId && reload == 0) {
        } else {
            if (mgr->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(mgr->mUnk_0a8);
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
                func_0208dea0(mgr->mUnk_0a8, ((char **) fileNames)[pokemonPictureId], "standObjDesc", 1);
            } else {
                func_0208de18(mgr->mUnk_0a8, ((char **) fileNames)[pokemonPictureId], 1);
            }
            FreeBlock(buffer);
            if (IsMenuPictureFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        }
        SetObjPosition(mgr->mUnk_0a8, -40, 220);
        RewindObjAnim(mgr->mUnk_0a8);
        SetObjParked(mgr->mUnk_0a8, 0);
        SetObjPriority(mgr->mUnk_0a8, 1);
        SetObjReverseParts(mgr->mUnk_0a8, 1);
    }
    mgr->mUnk_0ac = pokemonPictureId;
    mgr->mUnk_0b0 = 0;
}

void func_02070418(MenuMgr *mgr, s32 pokemonPictureId, const char *entryName, s32 reload) {
    DataFile data;
    CompressibleFile file;
    void *buffer;
    if (pokemonPictureId == 0) {
        if (mgr->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(mgr->mUnk_0a8);
        }
        SetObjParked(mgr->mUnk_0a8, 1);
    } else {
        if (mgr->mUnk_0ac == pokemonPictureId && reload == 0) {
            if (mgr->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(mgr->mUnk_0a8);
            }
            func_0208de00(mgr->mUnk_0a8, 1);
        } else if (mgr->mUnk_0ac != 0 && mgr->mUnk_0ac == pokemonPictureId && reload == 0) {
        } else {
            if (mgr->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(mgr->mUnk_0a8);
            }
            ClearDataFile(&data);
            InitFile(&file);
            OpenCompressibleFile(&file, "menu/pokemon_filename.dat");
            buffer = AllocBlock(GetMenuPictureBufferSize(&file, 1));
            ReadFileData(&file, buffer, 0);
            DC_FlushRange(buffer, GetFileDataSize(&file));
            LoadDataFileData(&data, buffer, GetFileDataSize(&file));
            func_0208dea0(mgr->mUnk_0a8, ((char **) FindDataFileEntry(&data, "pokemon_filename"))[pokemonPictureId],
                          entryName, 1);
            FreeBlock(buffer);
            if (IsMenuPictureFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        }
        SetObjPosition(mgr->mUnk_0a8, -40, 220);
        RewindObjAnim(mgr->mUnk_0a8);
        SetObjParked(mgr->mUnk_0a8, 0);
        SetObjPriority(mgr->mUnk_0a8, 1);
        SetObjReverseParts(mgr->mUnk_0a8, 1);
    }
    mgr->mUnk_0ac = pokemonPictureId;
    mgr->mUnk_0b0 = 0;
}

void func_02070318(MenuMgr *mgr, s32 deoxysIndex) {
    DataFile data;
    CompressibleFile file;
    void *buffer;
    if (mgr->mUnk_0a8->mUnk_54 != 0) {
        func_0208ddd4(mgr->mUnk_0a8);
    }
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "menu/pokemon_filename.dat");
    buffer = AllocBlock(GetMenuPictureBufferSize(&file, 1));
    ReadFileData(&file, buffer, 0);
    DC_FlushRange(buffer, GetFileDataSize(&file));
    LoadDataFileData(&data, buffer, GetFileDataSize(&file));
    func_0208de18(mgr->mUnk_0a8, ((char **) FindDataFileEntry(&data, "pokemon_deoxys_filename"))[deoxysIndex], 1);
    FreeBlock(buffer);
    if (IsMenuPictureFileOpen(&file)) {
        FS_CloseFile(&file);
    }
    SetObjPosition(mgr->mUnk_0a8, -40, 220);
    RewindObjAnim(mgr->mUnk_0a8);
    SetObjParked(mgr->mUnk_0a8, 0);
    SetObjPriority(mgr->mUnk_0a8, 1);
    SetObjReverseParts(mgr->mUnk_0a8, 1);
    mgr->mUnk_0ac = 213;
    mgr->mUnk_0b0 = 0;
}

void func_02070208(MenuMgr *mgr, s32 yakumonoPictureId, s32 reload) {
    if (yakumonoPictureId == 0) {
        if (mgr->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(mgr->mUnk_0a8);
        }
        SetObjParked(mgr->mUnk_0a8, 1);
    } else {
        if (mgr->mUnk_0b0 == yakumonoPictureId && reload == 0) {
            if (mgr->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(mgr->mUnk_0a8);
            }
            func_0208de00(mgr->mUnk_0a8, 3);
        } else if (mgr->mUnk_0b0 != 0 && mgr->mUnk_0b0 == yakumonoPictureId && reload == 0) {
        } else if (mgr->mParams.mEntryNo == 46) {
            func_0208de18(mgr->mUnk_0a8, "pz/haganeil_z.dat", 1);
        } else {
            const char *fileName = GetMenuYakumonoPictureFileName(gYakumonoCsv, yakumonoPictureId);
            func_0208dea0(mgr->mUnk_0a8, fileName, "standObjDesc", 3);
        }
        SetObjPosition(mgr->mUnk_0a8, -40, 220);
        RewindObjAnim(mgr->mUnk_0a8);
        SetObjParked(mgr->mUnk_0a8, 0);
        SetObjPriority(mgr->mUnk_0a8, 1);
        SetObjReverseParts(mgr->mUnk_0a8, 1);
    }
    mgr->mUnk_0b0 = yakumonoPictureId;
    mgr->mUnk_0ac = 0;
}

void func_020701e4(MenuMgr *mgr) {
    if (mgr->mUnk_0a8 != 0) {
        RewindObjAnim(mgr->mUnk_0a8);
        if (mgr->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(mgr->mUnk_0a8);
        }
    }
}

void func_020701d0(MenuMgr *mgr, s32 x, s32 y) {
    if (mgr->mUnk_0a8 != 0) {
        SetObjPosition(mgr->mUnk_0a8, x, y);
    }
}

s32 func_020701b8(MenuMgr *mgr) {
    if (mgr->mUnk_0a8 != 0) {
        return GetObjX(mgr->mUnk_0a8);
    }
    return 0;
}

s32 func_020701a0(MenuMgr *mgr) {
    if (mgr->mUnk_0a8 != 0) {
        return GetObjY(mgr->mUnk_0a8);
    }
    return 0;
}

void func_0207018c(MenuMgr *mgr, s32 parked) {
    if (mgr->mUnk_0a8 != 0) {
        SetObjParked(mgr->mUnk_0a8, parked);
    }
}

s32 IsMenuPictureAnimDone(MenuMgr *mgr) {
    if (mgr->mUnk_0a8 != 0) {
        return IsObjAnimFinished(mgr->mUnk_0a8);
    }
    return 1;
}
