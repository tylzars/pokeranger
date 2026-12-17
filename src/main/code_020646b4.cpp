#include "main/code_020646b4.h"
#include "main/code_02001afc.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"

#pragma thumb on

static inline s32 func_020646b4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_020646b4(Unk0206450c *a, const void *b) {
    FSFile f;
    if (a->mUnk_44 != 0) {
        func_020cbe2c(&f);
        if (func_020b45b8(&f, (const u8 *) b) != 0) {
            func_020b44a0(&f, a->mUnk_44, 0);
            DC_FlushRange(a->mUnk_44, func_020b4554(&f));
            func_020b5148(&a->mUnk_08, a->mUnk_44, func_020b4554(&f));
            a->mUnk_48 = (const u8 *) b;
            if (func_020646b4_inline(&f)) {
                FS_CloseFile(&f);
            }
        } else if (func_020646b4_inline(&f)) {
            FS_CloseFile(&f);
        }
    }
}

// non-matching: regs, order: the value of (b >> 2) + 1 shifted left by 2 is kept in r4 and stored at +0x4c, where the
// value before the shift is kept in r4 and the shift is repeated after the call (lsls r0, r4, #2 at +0x2e); 3 words
// differ
Unk0206450c *func_0206473c(Unk0206450c *a, u32 b, s32 c) {
    u32 d;
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    func_020b5124(&a->mUnk_08);
    a->mUnk_44 = 0;
    a->mUnk_48 = 0;
    a->mUnk_4c = 0;
    a->mUnk_50 = 1;
    a->mUnk_52 = c;
    d = (b >> 2) + 1;
    a->mUnk_44 = func_020b20e8(d << 2);
    a->mUnk_4c = d << 2;
    return a;
}

Unk0206450c *func_0206477c(Unk0206450c *a, const u8 *b) {
    FSFile f;
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    func_020b5124(&a->mUnk_08);
    a->mUnk_44 = 0;
    a->mUnk_48 = b;
    a->mUnk_4c = 0;
    a->mUnk_50 = 1;
    a->mUnk_52 = 0;
    func_020cbe2c(&f);
    if (func_020b45b8(&f, b) != 0) {
        a->mUnk_44 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
        a->mUnk_4c = ((func_020b4554(&f) >> 2) + 1) << 2;
        func_020b44a0(&f, a->mUnk_44, 0);
        DC_FlushRange(a->mUnk_44, func_020b4554(&f));
        func_020b5148(&a->mUnk_08, a->mUnk_44, func_020b4554(&f));
    }
    if (func_020646b4_inline(&f)) {
        FS_CloseFile(&f);
    }
    return a;
}

#pragma thumb off
