#include "main/code_0209a0ac.h"
#include "main/code_02098ad4.h"
#include "main/code_02099ea4.h"
#include "main/code_0209aaf8.h"
#include "main/code_0209ab3c.h"
#include "main/code_020ad118.h"
#include "main/code_0201cf50.h"
#include "main/code_0201cf54.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b447c.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_0201cff4.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_0209a0ac_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0209a0ac(UnkStruct_0209a610 *a) {
    UnkStruct_020ad118 g;
    FSFile f;
    s32 c;
    u32 r;

    func_020cbe2c(&f);
    if (a->mUnk_70 == 0) {
        if (func_0209a0ac_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
        return;
    }
    if (func_020b45b8(&f, data_020eda80[a->mUnk_70 * 4])) {
        if (a->mUnk_74 != 0) {
            func_020b20b0(a->mUnk_74);
        }
        r = func_020b4554(&f);
        a->mUnk_74 = func_020b20e8(r);
        func_020b44a0(&f, a->mUnk_74, 0);
        DC_FlushRange(a->mUnk_74, r);
        if (a->mUnk_80 == 0) {
            a->mUnk_80 = func_0209ab3c(a->mUnk_4e, r);
        }
        c = a->mUnk_4e;
        data_020eda44[c * 2](a->mUnk_74, func_0201cf50((Unk0201cf50 *) a->mUnk_80), r);
    }
    if (func_020b45b8(&f, data_020eda84[a->mUnk_70 * 4])) {
        if (a->mUnk_78 != 0) {
            func_020b20b0(a->mUnk_78);
        }
        a->mUnk_78 = func_020b20e8(0x20);
        func_020b447c(&f, data_020eda8c[a->mUnk_70 * 4] << 5);
        func_020b44a0(&f, a->mUnk_78, 0x20);
        if (a->mUnk_84 == 0) {
            Unk0201cf54 *h = data_020f18c0;
            a->mUnk_84 = func_0201cf80(h, 0x20, func_0209ab90(a->mUnk_4e));
        }
    }
    if (func_020b45b8(&f, data_020eda88[a->mUnk_70 * 4])) {
        if (a->mUnk_7c != 0) {
            func_020b20b0(a->mUnk_7c);
        }
        a->mUnk_7c = func_020b20e8(0x20);
        func_020b447c(&f, data_020eda8c[a->mUnk_70 * 4] << 5);
        func_020b44a0(&f, a->mUnk_7c, 0x20);
        if (a->mUnk_84 == 0) {
            Unk0201cf54 *h = data_020f18c0;
            a->mUnk_84 = func_0201cf80(h, 0x20, func_0209ab90(a->mUnk_4e));
        }
    }
    func_0209a054(a, 1);
    if (func_0209a0ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

#pragma thumb off
