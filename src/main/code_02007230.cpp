#include "main/code_02007230.h"
#include "registers.h"

#pragma thumb off

// non-matching: sched: orr r2, r4, r2 at +0xbc and orr r0, r2, ip, lsl #6 at +0xc4 vs orr r2, r2, ip, lsl #6 and
// orr r0, r4, r2; 2 words differ (first +0xbc)
void func_02007230(Unk02007230 *a, Unk02007230 *b, u32 c) {
    if (b->mUnk_00 != 0) {
        u32 d = a->mUnk_18 = b->mUnk_18;
        u32 e = a->mUnk_14 = b->mUnk_14;
        u32 f = a->mUnk_10 = c;
        u32 g = a->mUnk_0c = b->mUnk_0c;
        u32 h = a->mUnk_08 = b->mUnk_08;
        u32 i = a->mUnk_04 = b->mUnk_04;
        *(vu32 *) 0x040004a4 = d | (i | (h << 4) | (g << 6)) | (f << 24) | (e << 16);
        a->mUnk_00 = 1;
    } else if (a->mUnk_00 != 0) {
        u32 d = a->mUnk_18;
        u32 e = a->mUnk_14;
        a->mUnk_10 = c;
        u32 g;
        u32 h = a->mUnk_08;
        u32 i = a->mUnk_04;
        g = a->mUnk_0c;
        u32 f = a->mUnk_10;
        *(vu32 *) 0x040004a4 = d | (i | (h << 4)) | (g << 6) | (f << 24) | (e << 16);
    } else {
        a->mUnk_10 = c;
        *(vu32 *) 0x040004a4 = 0x1e00c0 | (a->mUnk_10 << 24);
    }
}
