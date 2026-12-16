#include "main/code_020b45b8.h"
#include "flush_memcmp_raise_and_string_copy.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020d5758.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"

#pragma thumb on

static inline s32 func_020b45b8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: size, frame: params are copied to r5 and r6 with push {r4, r5, r6, r7, lr}, not read from [sp, #16]
// and [sp, #20] with push {r4, r5, lr}; the result is in r7, not [sp, #0]; no movs r1, #1 and muls after the +5; 44
// bytes smaller
u32 func_020b45b8(FSFile *a, const u8 *b, ...) {
    u8 *c;
    u8 *d;
    u32 e;

    if (func_020b45b8_inline(a) != 0) {
        FS_CloseFile(a);
    }
    c = (u8 *) func_020b20e8((strlen(b) + 5) * 1);
    func_020d59ac(c, b);
    d = func_020d5758(c, 46);
    if (d == 0) {
        d = c + strlen(c);
    }
    if (d[0] == 0) {
        func_020d59ac(d, data_020f1134);
        e = FS_OpenFile(a, c);
        if (e != 0) {
            ((Unk020b45b8 *) a)->mUnk_44_0 = 1;
        } else {
            func_020d59ac(d, data_020f113c);
            e = FS_OpenFile(a, c);
            if (e != 0) {
                ((Unk020b45b8 *) a)->mUnk_44_0 = 0;
            }
        }
    } else {
        if (func_020d580c(d, data_020f1134) == 0 || func_020d580c(d, data_020f1144) == 0) {
            ((Unk020b45b8 *) a)->mUnk_44_0 = 1;
        } else {
            ((Unk020b45b8 *) a)->mUnk_44_0 = 0;
        }
        e = FS_OpenFile(a, c);
    }
    func_020b20b0(c);
    return e != 0 ? 1 : 0;
}
