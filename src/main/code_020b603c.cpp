#include "main/code_020b603c.h"
#include "main/code_02062280.h"
#include "main/code_020b6714.h"
#include "code_020c833c.h"
#include "vram_load_3d_graphics.h"
#include "code_020c54f0.h"

#pragma thumb off

// non-matching: size: the first branch ends with its own add sp, sp, #4 / pop at +0x74, here a b.n to the shared
// epilogue; 4 bytes smaller
void func_020b603c(Unk020b603c *a, Unk020b60f8C *b, s32 c, u32 d) {
    u32 e;
    if ((a->mUnk_00 & 0x20) == 0) {
        if (d > 0x80) {
            d = 0x80;
        }
    }
    e = b->mUnk_04->mUnk_00;
    if ((a->mUnk_00 & 0x10) == 0) {
        func_020b6750(data_020f5008, 0x88);
        func_020b6674(data_020f5008, 0x89, c, e, d);
        func_020b6750(data_020f5008, 0x8a);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTexPltt();
        func_020c5548((const void *) c, e, d);
        func_020c54f0();
        a->mUnk_00 |= 8;
    }
}
