#include "vram_load_3d_graphics.h"

extern u32 gTexturePaletteLoadBankMask;
u32 func_020c25e0(void);
extern u32 sTexPltt;
extern u16 gTexturePaletteBaseTable[];

void GX_BeginLoadTexPltt(void) {
    s32 r = func_020c25e0();

    gTexturePaletteLoadBankMask = r;
    sTexPltt = gTexturePaletteBaseTable[r >> 4] << 12;
}
