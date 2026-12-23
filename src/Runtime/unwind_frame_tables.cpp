#include "Runtime/unwind_frame_tables.h"
#include "Runtime/packed_read_and_swi_stream.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" UnwindEntry __exception_table_start__;
extern "C" UnwindEntry __exception_table_end__;

u32 UnwindFrame(ThrowState *state, UnwindInfo *info) {
    s32 frameSize;
    u32 *stack;
    s32 reg;
    frameSize = state->mFrame.mFrameSize;
    reg = 15;
    stack = (u32 *) (state->mFramePointer + frameSize - ((state->mFrame.mHasSavedArgs != 0) ? (16) : (0)));
    do {
        if (state->mFrame.mSavedRegisters & 1 << reg) {
            state->mFrame.mRegisters[reg] = *(--stack);
        }
    } while (--reg >= 0);
    state->mStackPointer = state->mFramePointer + frameSize;
    return state->mFrame.mRegisters[14];
}

// Unpacks the frame header; without a frame pointer register the stack pointer serves as one.
void ReadFrameHeader(ThrowState *state, UnwindInfo *info) {
    u8 *cursor;
    u32 flags;
    u32 hasFramePointer;
    u32 frameInLowReg;

    cursor = info->mFrameHeader;
    flags = *cursor;
    hasFramePointer = flags & 0x40;
    state->mFrame.mHasFramePointer = hasFramePointer != 0;
    state->mFrame.mHasSavedArgs = (flags & 0x20) != 0;
    frameInLowReg = flags & 0x80;
    state->mFrame.mFrameInLowRegister = frameInLowReg != 0;
    state->mFrame.mSavedRegisters = cursor[1] << 4;
    state->mFrame.mSavedRegisters |= 0x4000;
    cursor = ReadPackedUnsigned(cursor + 2, &state->mFrame.mFrameSize);
    if (hasFramePointer != 0) {
        ReadPackedUnsigned(cursor, &state->mFrame.mFramePointerOffset);
    }
    if (hasFramePointer != 0) {
        if (frameInLowReg != 0) {
            state->mFramePointer = (u8 *) state->mFrame.mRegisters[7];
        } else {
            state->mFramePointer = (u8 *) state->mFrame.mRegisters[11];
        }
    } else {
        state->mFramePointer = state->mStackPointer;
    }
}

extern "C" s32 __FindExceptionTable(UnwindInfo *info, u32 address) {
    info->mTableStart = &__exception_table_start__;
    info->mTableEnd = &__exception_table_end__;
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
