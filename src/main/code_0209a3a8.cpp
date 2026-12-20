#include "main/code_0209a3a8.h"
#include "main/code_02098ad4.h"
#include "main/code_02097e70.h"
#include "main/code_02097e5c.h"
#include "main/code_02003260.h"
#include "main/code_02096248.h"
#include "main/code_0201c21c.h"
#include "main/code_020b2bd4.h"
#include "main/code_0209a2b0.h"
#include "main/code_0209a350.h"
#include "main/code_020b46d8.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "cpu_copy_fill_2.h"
#include "main/code_020147d4.h"
#include "main/code_02088c34.h"
#include "main/code_0207208c.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_02001afc.h"
#include "main/code_02085d20.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_0209a3a8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: size, frame: before the call to func_02097ea4 the second and third arguments each get lsls r, #24; lsrs
// r, #24 (their ldr words are passed as they are); 8 bytes larger
void func_0209a3a8(UnkStruct_0209a610 *a, Unk0209a3a8 *b) {
    FSFile f;
    Unk02003260A *c;
    s32 i;
    Unk020f4fd0 *g;
    s32 h;
    Unk0209a3a8B *e;
    Unk02096248B *r;
    s32 n;
    const u8 *u;
    const u8 *s;

    a->mUnk_4e = b->mUnk_00;
    func_02098e70(data_020f4754, a, 0);
    c = data_020f18b8;
    if (c != 0) {
        func_0201c324(c, 0x001000d4, func_020b2bd4(&data_020f44bc->mUnk_04, 12));
    }
    a->mUnk_51 = b->mUnk_04;
    a->mUnk_52 = b->mUnk_08;
    a->mUnk_53 = b->mUnk_0c;
    a->mUnk_55 = a->mUnk_53;
    a->mUnk_54 = b->mUnk_10;
    a->mUnk_56 = a->mUnk_54;
    a->mUnk_4f = 0;
    a->mUnk_50 = 0;
    a->mUnk_57 = 0;
    a->mUnk_58 = 0;
    a->mUnk_5a = 0;
    a->mUnk_5b = 0;
    a->mUnk_5c = 0;
    a->mUnk_60 = 0;
    a->mUnk_ec = 0;
    a->mUnk_e8 = 0;
    a->mUnk_88 = 0;
    a->mUnk_8c = 0;
    a->mUnk_8e = 3 - data_020f18ac->mUnk_0000;
    a->mUnk_90 = 7;
    a->mUnk_92 = 0;
    a->mUnk_94.mUnk_00 = b->mUnk_14.mUnk_00;
    a->mUnk_94.mUnk_04 = b->mUnk_14.mUnk_04;
    a->mUnk_94.mUnk_08 = b->mUnk_14.mUnk_08;
    a->mUnk_a0.mUnk_00 = b->mUnk_20.mUnk_00;
    a->mUnk_a0.mUnk_04 = b->mUnk_20.mUnk_04;
    a->mUnk_a0.mUnk_08 = b->mUnk_20.mUnk_08;
    a->mUnk_48 = (u16 *) func_020b20e8(0x1000);
    a->mUnk_6c = func_020b20e8(0x20);
    for (i = 0; i < 32; i++) {
        ((u8 *) a->mUnk_6c)[i] = 0;
    }
    func_02097ea4(a, b->mUnk_0c, b->mUnk_10, 0);
    g = data_020f4fd0;
    h = b->mUnk_2c;
    if (g[h].mUnk_00 == 0) {
        e = data_020ed664;
        for (i = 0; i < 1; i++) {
            if (h == data_020ed664[i].mUnk_00) {
                e = &data_020ed664[i];
                break;
            }
        }
        r = func_020b2118(12);
        if (r != 0) {
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = d;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_0209a3a8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g[h].mUnk_00 = r;
    }
    a->mUnk_18 = g[h].mUnk_00;
    func_02097e5c(a, b->mUnk_14);
    a->func_v0();
    func_0209a350((Unk0209a350 *) a);
    func_0209a2b0((Unk0209a2b0 *) a, 0);
    MI_CpuFill8(&a->mUnk_70, 0, 24);
    a->mUnk_70 = b->mUnk_30;
    a->mUnk_59 = 1;
    a->mUnk_dd = 0;
    a->mUnk_f8.func_v2(31);
    a->mUnk_f4 = 0x22;
    a->mUnk_f6 = 0x20;
}

#pragma thumb off
