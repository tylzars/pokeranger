#pragma once

#include "types.h"

struct Unk02006fc8 {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ u16 mColor;
};

void SetBillboardColor(void *billboard, u16 color);
