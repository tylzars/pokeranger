#include "main/code_020af688.h"
#include "main/code_02002e90.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020b447c.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46fc.h"
#include "main/code_020d93b4.h"
#include "main/code_020d59ac.h"
#include "code_020d3510.h"
#include "main/code_0200568c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eb08.h"
#include "main/code_0206e888.h"
#include "main/code_0206e858.h"
#include "main/code_0206ec18.h"
#include "main/code_0206b158.h"
#include "main/code_020077e0.h"
#include "main/code_02007818.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020058f0.h"
#include "main/code_020567c4.h"
#include "main/code_02046d9c.h"
#include "main/code_020053c8.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02004768.h"
#include "main/code_02020478.h"
#include "main/code_02017b34.h"
#include "main/code_02019288.h"
#include "main/code_0201950c.h"
#include "main/code_02070808.h"
#include "main/code_020b132c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0201a654.h"
#include "main/code_020b0820.h"
#include "main/code_020b0a74.h"
#include "main/code_02003e88.h"

#pragma thumb on

static inline s32 func_020b0838_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020b0838_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

UnkStruct_020b0a74::UnkStruct_020b0a74(s32 a) {
    data_020f4fcc = this;
    mUnk_058 = mUnk_05c = mUnk_060 = 0;
    mUnk_064 = mUnk_068 = 0;
    mUnk_06c = mUnk_070 = 0;
    mUnk_044 = -1;
    mUnk_040 = (u8 *) func_020b20e8(a);
}

UnkStruct_020b0a74::~UnkStruct_020b0a74() {
    data_020f4fcc = 0;
    func_020b20b0(mUnk_040);
}

// non-matching: regs, order: from +0x1c the data_020f18b4 pointer in r0 and the value minus 0x1000 in r1 vs r1 and r0;
// the multiply by 100 at +0x32: r0 and r1 vs r1 and r0; 7 words differ
u8 *func_020b090c(UnkStruct_020b0a74 *a, s32 b, s32 c) {
    Unk020f18b4 *q;
    u8 d[64];
    FSFile f;
    Unk020af688A h;
    u8 *e;
    s32 g;
    s32 j;
    s32 s;
    if (c == -1) {
        c = b >> 16;
        if (c == 0) {
            q = data_020f18b4;
            c = q->mUnk_000;
            if (c >= 0x1000) {
                g = c - 0x1000;
                if (g < 0) {
                    g = 0;
                }
                c = *(u16 *) (q->mUnk_144 + g * 100 + 0x2a);
            }
        }
    }
    func_020d93b4(d, 0x40);
    if (c >= 1 && c <= 20) {
        sprintf((char *) d, (const char *) data_020f001c, c);
    } else if (c >= 0x385 && c < 0x3d3) {
        sprintf((char *) d, (const char *) data_020f003c, c - 0x384);
    } else {
        for (j = 0; data_020df260[j * 2] != 0; j++) {
            if (c == data_020df260[j * 2]) {
                func_020d59ac(d, data_020df264[j * 2]);
                break;
            }
        }
    }
    a->mUnk_040[1] = 0;
    a->mUnk_040[0] = a->mUnk_040[1];
    func_020cbe2c(&f);
    h.mUnk_000 = 0;
    if (func_020b45b8(&f, d) != 0) {
        func_020b44a0(&f, &h.mUnk_000, 4);
        func_020b44a0(&f, h.mUnk_004, h.mUnk_000);
        s = 1;
    } else {
        s = 0;
    }
    if (s != 0) {
        e = a->mUnk_040;
        b &= 0xffff;
        j = (h.mUnk_004[b + 1] - h.mUnk_004[b]) << 2;
        func_020b447c(&f, h.mUnk_000 + (h.mUnk_004[b] << 2) + 4);
        func_020b44a0(&f, e, j);
    }
    e = a->mUnk_040;
    h.mUnk_000 = 0;
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return e;
}

Unk020f4fc8 *func_020b0838(Unk020f4fc8 *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 n;
    u8 *p;
    a->mUnk_10 = 0;
    data_020f4fc8 = a;
    func_020b46d8(&f, data_020ef7c4);
    a->mUnk_08 = func_020b20e8(func_020b0838_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_08, 0);
    DC_FlushRange(a->mUnk_08, func_020b4554(&f));
    n = func_020b4554(&f);
    p = (u8 *) a->mUnk_08;
    func_020b5124(&u);
    func_020b5148(&u, p, n);
    a->mUnk_0c = (Unk020f4fc8C *) func_020b4fb0(&u, data_020ef7d8);
    a->mUnk_10 = (Unk020f4fc8B *) func_020b4fb0(&u, data_020ef7e4);
    a->mUnk_00 = *(s32 *) func_020b4fb0(&u, data_020ef7ec);
    a->mUnk_04 = 0;
    for (i = 1; i < a->mUnk_00; i++) {
        if (a->mUnk_10[i].mUnk_13 != 0) {
            a->mUnk_04++;
        }
    }
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk020f4fc8 *func_020b0820(Unk020f4fc8 *a) {
    data_020f4fc8 = 0;
    func_020b20b0(a->mUnk_08);
    return a;
}
