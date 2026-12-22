#include "main/code_020a5c54.h"
#include "main/code_02016f20.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b44a0.h"
#include "main/code_020346f0.h"
#include "code_020cbe2c.h"
#include "code_020be190.h"
#include "code_020be510.h"
#include "code_020bd28c.h"
#include "code_020bd20c.h"
#include "code_020bf474.h"
#include "code_020c0f94.h"
#include "code_020bdf8c.h"
#include "main/code_020b7ccc.h"
#include "main/code_020a604c.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02001184.h"
#include "code_020bdd10.h"
#include "code_020be1a8.h"
#include "code_020bf404.h"
#include "code_020c0d88.h"
#include "code_020c1004.h"
#include "code_020bd298.h"
#include "code_020bf3cc.h"

#pragma thumb on

s32 func_020a6038() {
    if (data_020f398c != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_020a5df4(Unk020a5c54 *a) {
    s32 i;
    s32 l1 = 0;
    s32 l2 = 0;
    s32 l3 = 0;
    for (i = 0; i < 2; i++) {
        NNSSndArc *arc;
        a->mUnk_0c[i] = func_020b20e8(0x6f00);
        a->mUnk_14[i] = NNS_SndHeapCreate((void *) (((u32) a->mUnk_0c[i] + 31) & ~31), 0x6ee0);
        arc = (NNSSndArc *) a->mUnk_1c[i];
        func_020be3c4((Unk020f5a6c *) arc, (const u8 *) data_020ef1a8, a->mUnk_14[i], l1);
        NNS_SndArcSetCurrent(arc);
        NNS_SndArcPlayerSetup(a->mUnk_14[i]);
        func_020be1a8((Unk020f5a6c *) arc, a->mUnk_14[i], l2);
        func_020bf404(l3, a->mUnk_14[i]);
        func_020bd28c(&a->mUnk_134[i]);
        a->mUnk_13c[i] = NNS_SndHeapSaveState(a->mUnk_14[i]);
    }
    a->mUnk_04 = 0;
    a->mUnk_00 = 0;
}

Unk020a5c54 *func_020a5e8c(Unk020a5c54 *a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndHandleReleaseSeq(&a->mUnk_134[i]);
        func_020b20b0(a->mUnk_0c[i]);
    }
    func_020b20b0(a->mUnk_08);
    data_020f4fb8 = 0;
    return a;
}

static inline s32 func_020a5ec8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020a5ec8_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

Unk020a5c54 *func_020a5ec8(Unk020a5c54 *a) {
    FSFile f;
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020ef1b4);
    a->mUnk_08 = (u8 *) func_020b20e8(func_020a5ec8_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_08, 0);
    a->mUnk_14c = 0x7f;
    a->mUnk_150 = 0;
    data_020f4fb8 = a;
    func_020a5df4(a);
    if (func_020a5ec8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return a;
}

void func_020a5f3c(Unk020f4fb4 *a, s32 b) {
    if (b < 0) {
        b = 0;
    }
    if (b > 127) {
        b = 127;
    }
    a->mUnk_14 = b;
    func_020c0fb8((NNSSndStrmPlayer **) a, a->mUnk_14, 0);
}

void func_020a5f58(Unk020f4fb4 *a, s32 b) {
    if (a->mUnk_0c != -1) {
        func_020b7ccc((s32) data_020f500c);
        func_020c1004(b);
    }
}

s32 func_020a5f7c(Unk020f4fb4 *a) {
    if (a->mUnk_0c != -1) {
        func_020b7ccc((s32) data_020f500c);
        if (func_020c0f48((NNSSndStrmPlayer **) a) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

void func_020a5fa8(Unk020f4fb4 *a, s32 b, s32 c) {
    if (func_020a6038() != 0) {
        if (a->mUnk_0c == -1) {
            func_020a604c(a);
        }
        if (c == 0) {
            b = data_020f398c->mUnk_00[b].mUnk_00->mUnk_22 - 1;
        }
        func_020b7ccc((s32) data_020f500c);
        if (((u8 *) func_020bdf8c(b))[6] == 2) {
            func_020c104c((NNSSndStrmPlayer **) a, -1, -1, b, 0);
        } else {
            func_020c104c((NNSSndStrmPlayer **) a, a->mUnk_10, -1, b, 0);
            if (a->mUnk_10 == 0) {
                a->mUnk_10 = 1;
            } else {
                a->mUnk_10 = 0;
            }
            func_020c0fb8((NNSSndStrmPlayer **) a, a->mUnk_14, 0);
        }
    }
}

#pragma thumb on

s32 func_020a5d50(Unk020a5c54 *a, u32 b, s32 c) {
    s32 i = a->mUnk_04;
    a->mUnk_04 = i + 1;
    if (a->mUnk_04 == 2) {
        a->mUnk_04 = 0;
    }
    a->mUnk_00++;
    if (a->mUnk_00 == 0) {
        a->mUnk_00 = 1;
    }
    NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
    NNSSndSeqPlayer **h = &a->mUnk_134[i];
    NNS_SndPlayerStopSeq(h, 0);
    NNS_SndHeapLoadState(a->mUnk_14[i], a->mUnk_13c[i]);
    b &= 0xff;
    func_020bf3cc(a->mUnk_08[b], a->mUnk_14[i]);
    NNS_SndArcPlayerStartSeqArcEx(h, i + 10, -1, -1, 0, b);
    NNS_SndPlayerSetVolume(h, c);
    a->mUnk_144[i] = a->mUnk_00;
    return a->mUnk_00;
}

#pragma thumb on

s32 func_020a5d28(Unk020a5c54 *a, s32 b) {
    if (a->mUnk_150 != 0) {
        return func_020a5d50(a, b, 0x7f);
    } else {
        return func_020a5d50(a, b, a->mUnk_14c);
    }
}

#pragma thumb on

void func_020a5ce0(Unk020a5c54 *a, s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (b == a->mUnk_144[i]) {
            a->mUnk_144[i] = 0;
            NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
            NNS_SndPlayerStopSeq(&a->mUnk_134[i], 0);
            return;
        }
    }
}

#pragma thumb on

void func_020a5cac(Unk020a5c54 *a, s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
        NNS_SndPlayerStopSeq(&a->mUnk_134[i], b);
    }
}

#pragma thumb on

s32 func_020a5c54(Unk020a5c54 *a) {
    s32 i;
    s32 z = 0;
    for (i = 0; i < 2; i++) {
        if (a->mUnk_144[i] == 0) {
            return 1;
        }
        NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
        s32 r = (a->mUnk_134[i] != 0) ? 1 : z;
        if (r == 0) {
            return 1;
        }
    }
    return 0;
}
