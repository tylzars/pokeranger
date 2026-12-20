#include "ov000/code_020ff30c.h"
#include "ov000/code_020fda54.h"
#include "ov000/code_02100b68.h"
#include "ov000/code_02100f6c.h"
#include "ov000/code_02100f84.h"
#include "ov000/code_02100fa0.h"
#include "main/code_020b46fc.h"
#include "registers.h"
#include "code_020c1718.h"
#include "code_020c1734.h"
#include "code_020c39b8.h"

// non-matching: regs, order: the word at +0xa4 is loaded through r3 after the lsrs #3 and the two shifts, not through
// r0 before them, and is loaded a second time before the compare of the word at +0xb4, not inside the branch; 10 words
// differ
void UnkStruct_021017fc::func_ov000_020ff5d8(s32 a, s32 b, s32 c, s32 d) {
    s32 f = func_020c1718(c * 8 + 0x1000);
    s32 e = (s32) (((s64) f * d + 0x800) >> 12);
    func_ov000_020fdf3c_inline(mUnk_a4.mUnk_00, func_ov000_02100fa0(mUnk_a4.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_a4.mUnk_08 - 1) - 2, mUnk_a4.mUnk_0c, 0xf);
    if (mUnk_a4.mUnk_10 != -1) {
        s32 z = 0;
        if (mUnk_a4.mUnk_00 == 2) {
            z = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_a4.mUnk_10 >> (4 - z);
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100b68(&mUnk_a4, (s32) (((s64) a * e + 0x800) >> 12) + 0x28000,
                        (s32) (((s64) b * e + 0x800) >> 12) + 0x28000, -2, e);
    reg_G3_END_VTXS = 0;
}

// non-matching: regs, sched: the word at +0xe0 (and the one at +0xcc) is loaded through r3 after the lsrs #3 and the
// two shifts, not through r0 before them; the orrs use other registers; 18 words differ
void UnkStruct_021017fc::func_ov000_020ff448(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    if (c > 0x400) {
        return;
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    if (a == 0) {
        func_ov000_020fdf3c_inline(mUnk_e0.mUnk_00, func_ov000_02100fa0(mUnk_e0.mUnk_04 - 1) - 2,
                                   func_ov000_02100fa0(mUnk_e0.mUnk_08 - 1) - 2, mUnk_e0.mUnk_0c, 0xc);
        if (mUnk_e0.mUnk_10 != -1) {
            s32 z = 0;
            if (mUnk_e0.mUnk_00 == 2) {
                z = 1;
            }
            reg_G3_TEXPLTT_BASE = mUnk_e0.mUnk_10 >> (4 - z);
        }
    } else {
        func_ov000_020fdf3c_inline(mUnk_cc.mUnk_00, func_ov000_02100fa0(mUnk_cc.mUnk_04 - 1) - 2,
                                   func_ov000_02100fa0(mUnk_cc.mUnk_08 - 1) - 2, mUnk_cc.mUnk_0c, 0xc);
        if (mUnk_cc.mUnk_10 != -1) {
            s32 z = 0;
            if (mUnk_cc.mUnk_00 == 2) {
                z = 1;
            }
            reg_G3_TEXPLTT_BASE = mUnk_cc.mUnk_10 >> (4 - z);
        }
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = b;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f84(f), func_ov000_02100f6c(f));
    reg_G3_BEGIN_VTXS = 1;
    if (a == 0) {
        func_ov000_02100b68(&mUnk_e0, 0x80000, 0x60000, d, e);
    } else {
        func_ov000_02100b68(&mUnk_cc, 0x80000, 0x60000, d, e);
    }
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// non-matching: frame, regs, order: the first parameter is held in r6, not r7, and the second in r7, not [sp,#0]; the
// copy of the stack parameter at [sp,#40] is stored at [sp,#8], not held in r6; the third and fourth parameters are
// stored at [sp,#0] and [sp,#4], not [sp,#4] and [sp,#8]; 43 words differ from +0x4
void func_ov000_020ff30c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 *f, s32 *g, s32 *h) {
    s32 i = e;
    s32 j = func_020c1734((e & 0xfff) - 0x200, 0xc00);
    s32 *k = &data_ov000_021017a4;
    if (*k >= j) {
        k = &j;
    }
    s32 *l = &data_ov000_02101788;
    if (*k >= *l) {
        l = k;
    }
    e = (e & 0xfffff000) | *l;
    *f = a + (s32) (((s64) (c - a) * i + 0x800) >> 12);
    s32 m = i & 0xfff;
    *g = b +
         (((s32) (((s64) (m * 4) * (m - 0x1000) + 0x800) >> 12)) / 0x100 + (s32) (((s64) (d - b) * i + 0x800) >> 12));
    e &= 0xfff;
    if (e < 0x55) {
        *h = 0;
    } else if (e < 0xaa) {
        *h = 1;
    } else if (e < 0x100) {
        *h = 2;
    } else if (e < 0xf00) {
        *h = 3;
    } else if (e < 0xf56) {
        *h = 4;
    } else if (e < 0xfab) {
        *h = 5;
    } else {
        *h = 6;
    }
}
