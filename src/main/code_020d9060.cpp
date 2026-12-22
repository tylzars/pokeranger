#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"

#pragma thumb off
#pragma optimize_for_size off

extern "C" Unk020da588 __exception_table_start__;
extern "C" Unk020da588 __exception_table_end__;

u32 UnwindFrame(Unk020da588D *state, Unk020da588B *info) {
    s32 frameSize;
    u32 *stack;
    s32 reg;
    frameSize = state->mUnk_1c.mUnk_44;
    reg = 15;
    stack = (u32 *) (state->mUnk_18 + frameSize - ((state->mUnk_1c.mUnk_4e != 0) ? (16) : (0)));
    do {
        if (state->mUnk_1c.mUnk_4c & 1 << reg) {
            state->mUnk_1c.mUnk_00[reg] = *(--stack);
        }
    } while (--reg >= 0);
    state->mUnk_14 = state->mUnk_18 + frameSize;
    return state->mUnk_1c.mUnk_00[14];
}

void ReadFrameHeader(Unk020da588D *state, Unk020da588B *info) {
    u8 *cursor;
    u32 flags;
    u32 hasFramePointer;
    u32 frameInLowReg;

    cursor = info->mUnk_04;
    flags = *cursor;
    hasFramePointer = flags & 0x40;
    state->mUnk_1c.mUnk_4f = hasFramePointer != 0;
    state->mUnk_1c.mUnk_4e = (flags & 0x20) != 0;
    frameInLowReg = flags & 0x80;
    state->mUnk_1c.mUnk_50 = frameInLowReg != 0;
    state->mUnk_1c.mUnk_4c = cursor[1] << 4;
    state->mUnk_1c.mUnk_4c |= 0x4000;
    cursor = ReadPackedUnsigned(cursor + 2, &state->mUnk_1c.mUnk_44);
    if (hasFramePointer != 0) {
        ReadPackedUnsigned(cursor, &state->mUnk_1c.mUnk_48);
    }
    if (hasFramePointer != 0) {
        if (frameInLowReg != 0) {
            state->mUnk_18 = (u8 *) state->mUnk_1c.mUnk_00[7];
        } else {
            state->mUnk_18 = (u8 *) state->mUnk_1c.mUnk_00[11];
        }
    } else {
        state->mUnk_18 = state->mUnk_14;
    }
}

extern "C" s32 __FindExceptionTable(Unk020da588B *info, u32 address) {
    info->mUnk_0c = &__exception_table_start__;
    info->mUnk_10 = &__exception_table_end__;
    return TRUE;
}

u8 *SkipFrameHeader(u8 *data) {
    u8 flags;
    u32 value;

    flags = *data;
    data = ReadPackedUnsigned(data + 2, &value);
    if (flags & 0x40) {
        data = ReadPackedUnsigned(data, &value);
    }
    return data;
}
