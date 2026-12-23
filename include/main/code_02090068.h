#pragma once

#include "types.h"
#include "main/code_0208fc40.h"

#define APPEND_TEXT_LIMIT 100
s32 AppendUnpaddedNumberAt(s32 pos, u16 *dest, s32 value, u8 addsTerminator);
s32 AppendTwoSpacePaddedNumberAt(s32 pos, u16 *dest, s32 value, s32 digitCount, u8 keepsZeros, u8 addsTerminator);

s32 AppendNumberAt(s32 pos, u16 *dest, s32 value, s32 digitCount, u8 keepsZeros, u8 addsTerminator);

s32 AppendMenuMessageAt(s32 pos, u16 *dest, u32 messageId, BOOL addsTerminator);

s32 AppendTextAt(s32 pos, u16 *dest, u16 *text, BOOL addsTerminator);
s16 ComputeNextTowardTarget(s32 current, s32 target, s32 framesRemaining);
