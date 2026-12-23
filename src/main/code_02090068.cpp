#include "main/code_02090068.h"
#include "fixed_vector_math.h"
#include "main/code_0206fd84.h"
#include "main/code_02097f4c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020d93b4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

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

#pragma thumb on

s32 AppendMenuMessageAt(s32 pos, u16 *dest, u32 messageId, BOOL addsTerminator) {
    return AppendTextAt(pos, dest, GetKindText(gMessageTextMgr, 22, messageId), addsTerminator);
}

#pragma thumb on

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

#pragma thumb on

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
