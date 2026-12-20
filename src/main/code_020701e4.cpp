#include "main/code_020701e4.h"
#include "main/code_02062970.h"
#include "main/code_0208cca4.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0208de00.h"
#include "main/code_02062718.h"
#include "main/code_02063260.h"
#include "main/code_02062d9c.h"
#include "main/code_02062244.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020878ac.h"
#include "main/code_02001afc.h"
#include "main/code_020346f0.h"
#include "file_archive_access_7.h"
#include "main/code_0207018c.h"
#include "main/code_02090c28.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"

#pragma thumb on

static inline u32 func_02070318_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02070318_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_020701e4(Unk020f4724 *a) {
    if (a->mUnk_0a8 != 0) {
        func_02029eb4(a->mUnk_0a8);
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
    }
}

// non-matching: regs, sched: at +0x80 the word at +4 of data_020f4734 is loaded with `ldr r2, [r0, #4]` before the
// multiply by 0x50, not `ldr r0, [r2, #4]` after it; the add at +0x8a uses r2, r1 not r0, r1 (3 words)
void func_02070208(Unk020f4724 *a, s32 b, s32 c) {
    if (b == 0) {
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
        func_02029f5c(a->mUnk_0a8, 1);
    } else {
        if (a->mUnk_0b0 == b && c == 0) {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_0208de00(a->mUnk_0a8, 3);
        } else if (a->mUnk_0b0 != 0 && a->mUnk_0b0 == b && c == 0) {
        } else if (a->mUnk_2b8 == 46) {
            func_0208de18(a->mUnk_0a8, data_020ead08, 1);
        } else {
            Unk020f4734B *e = b + data_020f4734->mUnk_04;
            void *f;
            if (e->mUnk_08 != 0) {
                f = *e->mUnk_08;
            } else if (e->mUnk_10 != 0) {
                f = *(void **) e->mUnk_10;
            } else {
                f = 0;
            }
            func_0208dea0(a->mUnk_0a8, (u8 *) f, data_020ead1c, 3);
        }
        func_02029f10(a->mUnk_0a8, -40, 220);
        func_02029eb4(a->mUnk_0a8);
        func_02029f5c(a->mUnk_0a8, 0);
        func_02029ee4(a->mUnk_0a8, 1);
        func_02029f1c(a->mUnk_0a8, 1);
    }
    a->mUnk_0b0 = b;
    a->mUnk_0ac = 0;
}

void func_02070318(Unk020f4724 *a, s32 b) {
    Unk020b4f84 c;
    FSFile d;
    void *e;
    if (a->mUnk_0a8->mUnk_54 != 0) {
        func_0208ddd4(a->mUnk_0a8);
    }
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_020ead2c);
    e = func_020b20e8(func_02070318_inline(&d, 1));
    func_020b44a0(&d, e, 0);
    DC_FlushRange(e, func_020b4554(&d));
    func_020b5148(&c, e, func_020b4554(&d));
    func_0208de18(a->mUnk_0a8, ((u8 **) func_020b4fb0(&c, data_020ead48))[b], 1);
    func_020b20b0(e);
    if (func_02070318_inline2(&d)) {
        FS_CloseFile(&d);
    }
    func_02029f10(a->mUnk_0a8, -40, 220);
    func_02029eb4(a->mUnk_0a8);
    func_02029f5c(a->mUnk_0a8, 0);
    func_02029ee4(a->mUnk_0a8, 1);
    func_02029f1c(a->mUnk_0a8, 1);
    a->mUnk_0ac = 213;
    a->mUnk_0b0 = 0;
}

void func_02070418(Unk020f4724 *a, s32 b, const u8 *c, s32 d) {
    Unk020b4f84 e;
    FSFile f;
    void *g;
    if (b == 0) {
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
        func_02029f5c(a->mUnk_0a8, 1);
    } else {
        if (a->mUnk_0ac == b && d == 0) {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_0208de00(a->mUnk_0a8, 1);
        } else if (a->mUnk_0ac != 0 && a->mUnk_0ac == b && d == 0) {
        } else {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_020b5124(&e);
            func_020cbe2c(&f);
            func_020b45b8(&f, data_020ead2c);
            g = func_020b20e8(func_02070318_inline(&f, 1));
            func_020b44a0(&f, g, 0);
            DC_FlushRange(g, func_020b4554(&f));
            func_020b5148(&e, g, func_020b4554(&f));
            func_0208dea0(a->mUnk_0a8, ((u8 **) func_020b4fb0(&e, data_020ead60))[b], c, 1);
            func_020b20b0(g);
            if (func_02070318_inline2(&f)) {
                FS_CloseFile(&f);
            }
        }
        func_02029f10(a->mUnk_0a8, -40, 220);
        func_02029eb4(a->mUnk_0a8);
        func_02029f5c(a->mUnk_0a8, 0);
        func_02029ee4(a->mUnk_0a8, 1);
        func_02029f1c(a->mUnk_0a8, 1);
    }
    a->mUnk_0ac = b;
    a->mUnk_0b0 = 0;
}

void func_02070578(Unk020f4724 *a, s32 b, s32 c) {
    Unk020b4f84 d;
    FSFile e;
    void *f;
    u8 *g;
    if (b == 0) {
        if (a->mUnk_0a8->mUnk_54 != 0) {
            func_0208ddd4(a->mUnk_0a8);
        }
        func_02029f5c(a->mUnk_0a8, 1);
    } else {
        if (a->mUnk_0ac == b && c == 0) {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_0208de00(a->mUnk_0a8, 1);
        } else if (a->mUnk_0ac != 0 && a->mUnk_0ac == b && c == 0) {
        } else {
            if (a->mUnk_0a8->mUnk_54 != 0) {
                func_0208ddd4(a->mUnk_0a8);
            }
            func_020b5124(&d);
            func_020cbe2c(&e);
            func_020b45b8(&e, data_020ead2c);
            f = func_020b20e8(func_02070318_inline(&e, 1));
            func_020b44a0(&e, f, 0);
            DC_FlushRange(f, func_020b4554(&e));
            func_020b5148(&d, f, func_020b4554(&e));
            g = func_020b4fb0(&d, data_020ead60);
            if ((u32) (b - 28) <= 1) {
                func_0208dea0(a->mUnk_0a8, ((u8 **) g)[b], data_020ead1c, 1);
            } else {
                func_0208de18(a->mUnk_0a8, ((u8 **) g)[b], 1);
            }
            func_020b20b0(f);
            if (func_02070318_inline2(&e)) {
                FS_CloseFile(&e);
            }
        }
        func_02029f10(a->mUnk_0a8, -40, 220);
        func_02029eb4(a->mUnk_0a8);
        func_02029f5c(a->mUnk_0a8, 0);
        func_02029ee4(a->mUnk_0a8, 1);
        func_02029f1c(a->mUnk_0a8, 1);
    }
    a->mUnk_0ac = b;
    a->mUnk_0b0 = 0;
}

void func_020706f4(Unk020f4724 *a) {
    a->mUnk_2dc = 0;
}

void func_02070700(Unk020f4724 *a, s32 b, s32 c) {
    s32 d;
    for (d = 6; d > 0; d--) {
        a->mUnk_270[d] = a->mUnk_270[d - 1];
        a->mUnk_28c[d] = a->mUnk_28c[d - 1];
    }
    a->mUnk_270[0] = b;
    a->mUnk_28c[0] = c;
    a->mUnk_2a8 = a->mUnk_2a8 + 1;
    a->mUnk_2aa = 1;
}

void func_02070750(Unk020f4724 *a) {
    s32 b = 0;
    s32 c;
    for (c = 0; c < 7; c++) {
        a->mUnk_270[c] = b;
        a->mUnk_28c[c] = b;
    }
    a->mUnk_2a8 = b;
    a->mUnk_2aa = b;
}

void func_02070788(Unk020f4724 *a) {
    func_0208cd44(OFFSET_PTR(UnkStruct_0208d038, a, 0x208));
}

void func_02070798(Unk020f4724 *a, s32 b) {
    if (data_020f18c8->vfunc_21(0)) {
        func_0208cd80(OFFSET_PTR(UnkStruct_0208d038, a, 0x208), b);
    }
}

void func_020707c8(Unk020f4724 *a) {
    func_02062718(OFFSET_PTR(Unk02062244, a, 0xb4), 1);
    func_02063260(OFFSET_PTR(Unk02063384, a, 0xb4));
    func_02062d9c(OFFSET_PTR(Unk02063384, a, 0xb4));
}

#pragma thumb off
