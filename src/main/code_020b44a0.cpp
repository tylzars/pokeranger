#include "main/code_020b44a0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "code_020cb968.h"

#pragma thumb on
#pragma optimization_level 0

static inline s32 func_020b4554_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

u32 func_020b4554(FSFile *a) {
    u32 b;
    if (func_020b4554_inline(a) != 0) {
        if (((Unk020b45b8 *) a)->mUnk_44_0 == 0) {
            b = a->mProp.w.mUnk_08 - a->mProp.w.mUnk_04;
        } else {
            Unk020b4554 c = *(Unk020b4554 *) a;
            func_020cb968((FSFile *) &c, &data_020f4fec, 4);
            DC_FlushRange(&data_020f4fec, 4);
            b = (u32) data_020f4fec >> 8;
        }
    } else {
        b = 0;
    }
    return b;
}

s32 func_020b44a0(FSFile *a, void *b, s32 c, ...) {
    s32 d;
    u8 *e;
    s32 f;
    s32 g;
    MIUncompContextLZ h;
    if (((Unk020b45b8 *) a)->mUnk_44_0 == 0) {
        if (c == 0) {
            c = 0x7fffffff;
        }
        d = func_020cb968(a, b, c);
    } else {
        e = (u8 *) func_020b20e8(0x200);
        func_020cb968(a, &data_020f4fec, 4);
        DC_FlushRange(&data_020f4fec, 4);
        d = (u32) data_020f4fec >> 8;
        f = data_020f4fec & 0xf0;
        if (f == 0x10) {
            MI_InitUncompContextLZ(&h, (u8 *) b, (const MICompressionHeader *) &data_020f4fec);
            for (;;) {
                g = func_020cb968(a, e, 0x200);
                if (MI_ReadUncompLZ8(&h, e, g) == 0) {
                    break;
                }
            }
        } else if (f == 0x20) {
            d = 0;
        } else if (f == 0x30) {
            d = 0;
        } else {
            d = 0;
        }
        func_020b20b0(e);
    }
    if (d >= 0) {
        return 1;
    }
    return 0;
}
