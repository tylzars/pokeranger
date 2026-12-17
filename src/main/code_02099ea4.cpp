#include "main/code_02099ea4.h"
#include "main/code_020878ac.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020b20e8.h"
#include "main/code_02098ad4.h"
#include "code_020cbe2c.h"
#include "main/code_0209a000.h"
#include "main/unk_020ed000.h"

#pragma thumb on

void func_0209a054(UnkStruct_0209a610 *a, s32 b) {
    if (b != 0) {
        DC_FlushRange(a->mUnk_78, 32);
        func_0209aaa0(a->mUnk_4e, a->mUnk_78, (*a->mUnk_84)->mUnk_00, 32);
    } else {
        DC_FlushRange(a->mUnk_7c, 32);
        func_0209aaa0(a->mUnk_4e, a->mUnk_7c, (*a->mUnk_84)->mUnk_00, 32);
    }
    a->mUnk_59 = b;
}

static inline s32 func_02099ea4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02099ea4_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_02099f88(UnkStruct_0209a610 *a, s32 b) {
    Unk020b4f84 c;
    FSFile f;
    func_020cbe2c(&f);
    func_020b5124(&c);
    switch (b) {
        case 1:
        case 2:
            if (func_02099ea4_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
            break;
        default:
            if (a->mUnk_5c != 0) {
                if (func_02099ea4_inline(&f) != 0) {
                    FS_CloseFile(&f);
                }
            } else {
                func_020b45b8(&f, data_020edbc8);
                a->mUnk_5c = func_020b20e8(func_02099ea4_inline2(&f, 1));
                func_020b44a0(&f, a->mUnk_5c, 0);
                DC_FlushRange(a->mUnk_5c, func_020b4554(&f));
                func_020b5148(&c, a->mUnk_5c, func_020b4554(&f));
                a->mUnk_60 = func_020b4f84(&c, 0);
                if (func_02099ea4_inline(&f) != 0) {
                    FS_CloseFile(&f);
                }
            }
            break;
    }
}

UnkStruct_02099e88 *func_02099f18(UnkStruct_0209a610 *a, s32 b, s32 c, s32 d) {
    UnkStruct_02099e88 *e;
    if ((u32) (b - 1) <= 1) {
        e = (UnkStruct_02099e88 *) func_020b2118(0x60);
        if (e != 0) {
            e = func_0209a910(e, b, c, d, a->mUnk_60);
        }
    } else if (a->mUnk_ec != 0) {
        e = (UnkStruct_02099e88 *) func_020b2118(0x60);
        if (e != 0) {
            e = func_0209a8cc(e, a->mUnk_ec, b, c, d);
        }
    } else {
        e = (UnkStruct_02099e88 *) func_020b2118(0x60);
        if (e != 0) {
            e = func_0209a910(e, b, c, d, a->mUnk_60);
        }
        a->mUnk_ec = e;
    }
    return e;
}

void func_02099ea4(UnkStruct_0209a610 *a, s32 b, s32 c, s32 d, s32 e) {
    void *f;
    if (e == 1) {
        f = func_0209a818(a->mUnk_e8);
        if (f != 0) {
            func_0209a830(f, c, d);
            return;
        }
    }
    func_02099f88(a, b);
    if (a->mUnk_e8 == 0) {
        a->mUnk_e8 = func_02099f18(a, b, c, d);
        a->mUnk_e8->mUnk_4c = 0;
    } else {
        UnkStruct_02099e88 *g = func_02099f18(a, b, c, d);
        g->mUnk_4c = a->mUnk_e8;
        a->mUnk_e8 = g;
    }
}

#pragma thumb off
