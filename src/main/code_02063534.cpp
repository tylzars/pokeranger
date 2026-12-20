#include "main/code_02063534.h"
#include "main/code_02062970.h"
#include "main/code_02001afc.h"
#include "main/code_02006e80.h"
#include "main/code_02062d9c.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_020b7ac8.h"
#include "code_020cbe2c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_02063534_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_02063534(Unk02063384 *a) {
    FSFile f;
    Unk020b4f84 g;
    func_020cbe2c(&f);
    func_020b5124(&g);
    func_020b45b8(&f, data_020e7dc8);
    a->mUnk_048 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_048, 0);
    DC_FlushRange(a->mUnk_048, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_048, func_020b4554(&f));
    a->mUnk_038 = (s32) func_020b4f84(&g, 0);
    func_020b45b8(&f, data_020e7dd8);
    a->mUnk_04c = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_04c, 0);
    DC_FlushRange(a->mUnk_04c, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_04c, func_020b4554(&f));
    a->mUnk_03c = (s32) func_020b4f84(&g, 0);
    func_020b45b8(&f, data_020e7de8);
    a->mUnk_050 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_050, 0);
    DC_FlushRange(a->mUnk_050, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_050, func_020b4554(&f));
    a->mUnk_040 = (s32) func_020b4f84(&g, 0);
    ((Unk02063534B *) a->mUnk_040)->mUnk_0c->mUnk_04 = 0x60;
    func_020b45b8(&f, data_020e7df8);
    a->mUnk_054 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, a->mUnk_054, 0);
    DC_FlushRange(a->mUnk_054, func_020b4554(&f));
    func_020b5148(&g, a->mUnk_054, func_020b4554(&f));
    a->mUnk_044 = (s32) func_020b4f84(&g, 0);
    if (func_02063534_inline(&f)) {
        FS_CloseFile(&f);
    }
}

Unk02063384 *func_020636ac(Unk02063384 *a) {
    func_02062d9c(a);
    func_020b20b0(a->mUnk_054);
    func_020b20b0(a->mUnk_050);
    func_020b20b0(a->mUnk_04c);
    func_020b20b0(a->mUnk_048);
    a->mUnk_134[0].UnkStruct_020b7ac8::~UnkStruct_020b7ac8();
    *(void **) a = data_020e7e2c;
    *(void **) a = data_020e3fa8;
    *(void **) a = data_020e401c;
    *(void **) a = data_020e4094;
    a->mUnk_10 = data_020e40f8;
    *(void **) a = data_020e4134;
    a->vfunc_20();
    func_020b20cc(a->mUnk_034);
    return a;
}

// non-matching: size: a cmp r0, #0 / beq.n precedes the call to the constructor at the member at +0x134; 4 bytes larger
Unk02063384 *func_0206371c(Unk02063384 *a) {
    void *b = func_020b20e8(0xf00);
    a->mUnk_034 = b;
    void *c = a->mUnk_034;
    func_020b2760(a, (u32) c, 0xf00);
    *(void **) a = data_020e401c;
    a->mUnk_020 = 4;
    a->mUnk_021 = 0;
    a->mUnk_022 = 1;
    a->mUnk_023 = 0;
    *(void **) a = data_020e3fa8;
    func_020b2624(&a->mUnk_024, (u32 *) c, 0xf00);
    a->mUnk_02c = c;
    a->mUnk_030 = 0xf00;
    *(void **) a = data_020e7e2c;
    a->mUnk_038 = 0;
    a->mUnk_03c = 0;
    a->mUnk_040 = 0;
    a->mUnk_044 = 0;
    a->mUnk_048 = 0;
    a->mUnk_04c = 0;
    a->mUnk_050 = 0;
    a->mUnk_054 = 0;
    a->mUnk_058 = 0;
    a->mUnk_05c = 0;
    a->mUnk_070 = 0;
    a->mUnk_100 = 0;
    a->mUnk_102 = -1;
    a->mUnk_104 = 0;
    a->mUnk_106 = 0;
    a->mUnk_108 = 0;
    a->mUnk_109 = 0;
    a->mUnk_10a = 0;
    a->mUnk_10b = 0;
    a->mUnk_10c = 0;
    a->mUnk_10d = -1;
    a->mUnk_10e = 0;
    a->mUnk_110 = 0;
    a->mUnk_118 = 0;
    a->mUnk_11a = 0;
    a->mUnk_11c = 0;
    a->mUnk_11e = 0;
    a->mUnk_120 = 0;
    a->mUnk_124 = 0;
    a->mUnk_128 = 0;
    a->mUnk_12c = 0;
    a->mUnk_130 = 0;
    new (a->mUnk_134) UnkStruct_020b7ac8();
    a->mUnk_144 = 0;
    a->mUnk_148 = 0;
    a->mUnk_149 = 8;
    a->mUnk_14a = 0;
    a->mUnk_14b = 0;
    a->mUnk_14c = 0;
    a->mUnk_14d = 0;
    a->mUnk_14e = 1;
    a->mUnk_14f = 0;
    s32 i;
    for (i = 0; i < 2; i++) {
        a->mUnk_060[i] = 0;
        a->mUnk_068[i] = 0;
    }
    for (i = 0; i < 15; i++) {
        a->mUnk_074[i] = 0;
        a->mUnk_0b0[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        a->mUnk_0ec[i] = 0;
        a->mUnk_112[i] = 0;
    }
    return a;
}

Unk02063384 *func_020638e0(Unk02063384 *a) {
    *(void **) a = data_020e7e2c;
    *(void **) a = data_020e3fa8;
    *(void **) a = data_020e401c;
    *(void **) a = data_020e4094;
    a->mUnk_10 = data_020e40f8;
    *(void **) a = data_020e4134;
    a->vfunc_20();
    func_020b20cc(a->mUnk_034);
    return a;
}

#pragma thumb off
