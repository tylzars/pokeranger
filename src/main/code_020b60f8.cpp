#include "main/code_020b60f8.h"
#include "main/code_020b6714.h"
#include "main/code_02074ad4.h"
#include "code_020c5678.h"
#include "code_020c833c.h"

#pragma thumb off

// non-matching: size: b to the shared epilogue at +0x104 vs add sp, sp, #4 and pop {r4, r5, r6, r7, r8, r9, pc} at
// +0x104; 4 bytes smaller
void func_020b60f8(Unk020b60f8 *a, Unk020b60f8C *b, s32 c, s32 d, u32 e, Unk020b60f8B *f, s32 g) {
    u32 h = b->mUnk_04->mUnk_00;
    if (!(a->mUnk_00 & 0x10)) {
        func_020b6750(data_020f5008, 0x84);
        if (c == 5) {
            func_020b6674(data_020f5008, 0x85, d, h, e);
            func_020b6674(data_020f5008, 0x85, (s32) f, (h >> 1) + 0x20000, g);
        } else if (f != 0) {
            do {
                func_020b6674(data_020f5008, 0x85, f->mUnk_00, h + f->mUnk_06, f->mUnk_04);
                if (f->mUnk_04 + f->mUnk_06 >= e) {
                    break;
                }
                f++;
            } while (1);
        } else {
            func_020b6674(data_020f5008, 0x85, d, h, e);
        }
        func_020b6750(data_020f5008, 0x86);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTex();
        if (c == 5) {
            GX_LoadTex((const void *) d, h, e);
            GX_LoadTex(f, (h >> 1) + 0x20000, g);
        } else if (f != 0) {
            do {
                GX_LoadTex((const void *) f->mUnk_00, h + f->mUnk_06, f->mUnk_04);
                if (f->mUnk_04 + f->mUnk_06 >= e) {
                    break;
                }
                f++;
            } while (1);
        } else {
            GX_LoadTex((const void *) d, h, e);
        }
        GX_EndLoadTex();
        a->mUnk_00 |= 4;
    }
}
