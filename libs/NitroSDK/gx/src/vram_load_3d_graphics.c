#include "vram_load_3d_graphics.h"
#include "code_020c2540.h"

extern u32 gTexturePaletteLoadBankMask;
extern u32 sTexPltt;
extern u16 gTexturePaletteBaseTable[];

void GX_BeginLoadTexPltt(void) {
    s32 r = GX_ResetBankForTexPltt();

    gTexturePaletteLoadBankMask = r;
    sTexPltt = gTexturePaletteBaseTable[r >> 4] << 12;
}
