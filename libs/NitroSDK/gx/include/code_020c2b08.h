#pragma once

#include "registers.h"
#include "types.h"
#include "code_020c2678.h"

typedef enum { BGMODE_ID_0, BGMODE_ID_1, BGMODE_ID_2, BGMODE_ID_3, BGMODE_ID_4, BGMODE_ID_5, BGMODE_ID_6 } GXBGMode;

enum {
    VRAM_BANK_BIT_NONE = 0,
    VRAM_BANK_BIT_A = 0x1,
    VRAM_BANK_BIT_B = 0x2,
    VRAM_BANK_BIT_C = 0x4,
    VRAM_BANK_BIT_D = 0x8,
    VRAM_BANK_BIT_E = 0x10,
    VRAM_BANK_BIT_F = 0x20,
    VRAM_BANK_BIT_G = 0x40,
    VRAM_BANK_BIT_H = 0x80,
    VRAM_BANK_BIT_I = 0x100
};

#ifdef __cplusplus
extern "C" {
#endif

void GX_SetBankForTexPltt(s32 texPltt);
void GX_SetBankForTex(s32 tex);
void GX_SetBankForOBJExtPltt(s32 objExtPltt);
void GX_SetBankForBGExtPltt(s32 bgExtPltt);
void GX_SetBankForOBJ(s32 obj);
void GX_SetBankForBG(s32 bg);
void GX_VRAMCNT_SetLCDC_(u32 lcdc);
void *G2S_GetBG3CharPtr(void);
void *G2_GetBG3CharPtr(void);
void *G2S_GetBG2CharPtr(void);
void *G2_GetBG2CharPtr(void);
void *G2S_GetBG1CharPtr(void);
void *G2_GetBG1CharPtr(void);
void *G2S_GetBG0CharPtr(void);
void *G2_GetBG0CharPtr(void);
void *G2S_GetBG3ScrPtr(void);
void *G2_GetBG3ScrPtr(void);
void *G2S_GetBG2ScrPtr(void);
void *G2_GetBG2ScrPtr(void);
void *G2S_GetBG1ScrPtr(void);
void *G2_GetBG1ScrPtr(void);
void *G2S_GetBG0ScrPtr(void);
void *G2_GetBG0ScrPtr(void);

#ifdef __cplusplus
}
#endif
