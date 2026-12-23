#pragma once

#include "types.h"

struct Unk0201cf30 {
    /* 0x00 */ s32 mStart;
    /* 0x04 */ s32 mEnd;
    /* 0x08 */ s32 mHead;
    /* 0x0c */ s32 mTail;
};

void ConstructRange(Unk0201cf30 *range);
