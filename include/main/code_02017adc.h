#pragma once

#include "types.h"

struct Unk02017adc {
    /* 0x000 */ u8 pad_000[0x9e8];
    /* 0x9e8 */ u32 mUnk_9e8;
};

void ClampStillFrames(Unk02017adc *party);
