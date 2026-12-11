#pragma once

#include "registers.h"
#include "types.h"
#include "code_020c2678.h"

#ifdef __cplusplus
extern "C" {
#endif

void GX_SetBankForSubBGExtPltt(s32 subBgExtPltt);
void GX_SetBankForSubOBJ(s32 subObj);
void GX_SetBankForSubBG(s32 subBg);
void GX_SetBankForLCDC(u32 lcdc);

#ifdef __cplusplus
}
#endif
