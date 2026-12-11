#pragma once

#include "registers.h"
#include "types.h"

enum {
    VRAM_BANK_NONE = 0,
    VRAM_BANK_A = 0x1,
    VRAM_BANK_B = 0x2,
    VRAM_BANK_C = 0x4,
    VRAM_BANK_D = 0x8,
    VRAM_BANK_E = 0x10,
    VRAM_BANK_F = 0x20,
    VRAM_BANK_G = 0x40,
    VRAM_BANK_H = 0x80,
    VRAM_BANK_I = 0x100
};

#ifdef __cplusplus
extern "C" {
#endif

void GX_SetBankForARM7(s32 arm7);
void GX_SetBankForClearImage(u32 clrImg);

#ifdef __cplusplus
}
#endif
