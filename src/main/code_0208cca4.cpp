#include "main/code_0208cca4.h"
#include "main/code_020201f0.h"
#include "main/code_0208d6bc.h"
#include "main/code_02074ad4.h"
#include "main/code_0200140c.h"
#include "main/code_0207107c.h"
#include "main/code_02006e80.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_020346f0.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_020878ac.h"
#include "main/code_020701e4.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208fdcc.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020020d4.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_020b2690.h"
#include "main/code_02063534.h"
#include "main/code_02000b88.h"
#include "main/code_0208d6bc.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline u32 func_0208cca4_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0208cca4_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0208ccec(Unk0208ccecB *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_06 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0a = 0;
    a->mUnk_0c = 0;
    a->mUnk_10 = 0;
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_1e = 0;
    a->mUnk_1f = 0;
    a->mUnk_20 = 0;
    a->mUnk_21 = 0;
    a->mUnk_22 = 0;
}

void func_0208cd18(UnkStruct_0208d038 *a) {
    s32 i;
    for (i = 0; i < 7; i++) {
        func_02029f10(a->mUnk_44[i], a->mUnk_62 + (i * 16 + 140), a->mUnk_64 + 164);
    }
}

void func_0208cd44(UnkStruct_0208d038 *a) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (a->mUnk_44[i] != 0) {
            func_02029f5c(a->mUnk_44[i], 1);
            if (a->mUnk_44[i] != 0) {
                ((Unk020f4724C *) a->mUnk_44[i])->vfunc_1();
            }
            a->mUnk_44[i] = 0;
        }
    }
    a->mUnk_60 = -1;
}

void func_0208cd80(UnkStruct_0208d038 *a, s32 b) {
    u32 v[3];
    s32 i;
    a->mUnk_60 = b;
    v[1] = (u32) OFFSET_PTR(u8, a, 4);
    v[0] = func_0200140c((u32 *) data_020f1864, &v[1]);
    if (a->mUnk_44[0] == 0) {
        a->mUnk_44[0] = new Unk020295fc(0);
        func_0202a088(a->mUnk_44[0], (s32) a->mUnk_40, 1, 1);
        func_02029ee4(a->mUnk_44[0], 2);
        func_02029f5c(a->mUnk_44[0], 0);
        for (i = 1; i < 7; i++) {
            a->mUnk_44[i] = new Unk020295fc(*a->mUnk_44[0]);
        }
    }
    func_0208cf98(a, data_020f18c8->vfunc_23(0));
    func_0208cd18(a);
    v[2] = v[0];
    func_0200140c((u32 *) data_020f1864, &v[2]);
}

void func_0208ce24(UnkStruct_0208d038 *a) {
    u32 v[3];
    Unk020b4f84 f;
    FSFile g;
    v[1] = (u32) OFFSET_PTR(u8, a, 4);
    v[0] = func_0200140c((u32 *) data_020f1864, &v[1]);
    if (a->mUnk_3c == 0) {
        func_020b5124(&f);
        func_020cbe2c(&g);
        func_020b45b8(&g, data_020eb760);
        a->mUnk_3c = func_020b20e8(func_0208cca4_inline(&g, 1));
        func_020b44a0(&g, a->mUnk_3c, 0);
        DC_FlushRange(a->mUnk_3c, func_020b4554(&g));
        func_020b5148(&f, a->mUnk_3c, func_020b4554(&g));
        a->mUnk_40 = func_020b4fb0(&f, data_020ead1c);
        if (func_0208cca4_inline2(&g)) {
            FS_CloseFile(&g);
        }
    }
    v[2] = v[0];
    func_0200140c((u32 *) data_020f1864, &v[2]);
}

void UnkStruct_0208d038::func_v2() {
    if (mUnk_44[0] != 0) {
        func_0208cf98(this, data_020f18c8->vfunc_23(0));
        switch (mUnk_61) {
            case 0:
                mUnk_64 = 0;
                mUnk_62 = mUnk_64;
                break;
            case 1:
                if (mUnk_64 > 0) {
                    mUnk_64 = mUnk_64 - 3;
                    mUnk_62 = mUnk_62 - 3;
                } else {
                    mUnk_64 = 0;
                    mUnk_62 = 0;
                    mUnk_61 = 0;
                }
                break;
            case 2:
                break;
            case 3:
                if (mUnk_64 < 30) {
                    mUnk_64 = mUnk_64 + 3;
                    mUnk_62 = mUnk_62 + 3;
                } else {
                    mUnk_64 = 30;
                    mUnk_62 = 30;
                    mUnk_61 = 2;
                }
                break;
        }
        func_0208cd18(this);
    }
}

void func_0208cf98(UnkStruct_0208d038 *a, s32 b) {
    s32 c;
    s32 d;
    s32 e;
    Unk020295fc *p = a->mUnk_44[0];
    if (p != 0) {
        c = b % 60;
        d = c * 100 / 60;
        b = b - c;
        e = b % 3600 / 60;
        func_0202a148(p, b / 3600);
        func_0202a148(a->mUnk_44[1], 11);
        func_0202a148(a->mUnk_44[2], e / 10);
        func_0202a148(a->mUnk_44[3], e % 10);
        func_0202a148(a->mUnk_44[4], 10);
        func_0202a148(a->mUnk_44[5], d / 10);
        func_0202a148(a->mUnk_44[6], d % 10);
    }
}

inline UnkStruct_020636ac::UnkStruct_020636ac(u32 a) : UnkStruct_020aee8cB(a), UnkStruct_02000dd8((u32 *) mUnk_00, a) {}

inline UnkStruct_020636ac::~UnkStruct_020636ac() {}

inline UnkStruct_02000dd8::~UnkStruct_02000dd8() {}

inline UnkStruct_02000ef0::~UnkStruct_02000ef0() {}

inline UnkStruct_02000d88::~UnkStruct_02000d88() {}

inline UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_v8();
}

inline UnkStruct_02000dc8::~UnkStruct_02000dc8() {}

UnkStruct_0208d038::~UnkStruct_0208d038() {
    func_0208cd44(this);
    if (mUnk_3c != 0) {
        func_020b20b0(mUnk_3c);
    }
}

UnkStruct_0208d038::UnkStruct_0208d038() : mUnk_04(0xf80) {
    s32 i;
    mUnk_3c = 0;
    mUnk_60 = -1;
    mUnk_61 = 0;
    mUnk_62 = 0;
    mUnk_64 = 0;
    for (i = 0; i < 7; i++) {
        mUnk_44[i] = 0;
    }
}

s32 UnkStruct_0208d59c::func_v5(u32 a, u32 b) {
    if ((mUnk_1b == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        if (b >= 57 && b <= 160 && a >= mUnk_30 - 12 && a <= mUnk_30 + 12) {
            mUnk_1b = 1;
            return func_0208db44(this, b, 57, 160);
        }
        mUnk_1b = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

s32 UnkStruct_0208d59c::func_v4(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c((Unk0208fc40 *) mUnk_24[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (func_0208fd3c((Unk0208fc40 *) mUnk_24[i], a, b) != 0) {
                mUnk_1a = 1;
                return i;
            }
        }
        mUnk_1a = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1a = 0;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x40) != 0) {
        return 1;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x80) != 0) {
        return 2;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x20) != 0) {
        return 3;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x10) != 0) {
        return 4;
    }
    return -1;
}

void UnkStruct_0208d59c::func_v3() {
    func_02029f10(mUnk_24[0], mUnk_30, mUnk_15 * 87 / mUnk_14 + 65);
}

void UnkStruct_0208d59c::func_v1(s32 a) {
    func_0208fdcc((Unk0208fc40 *) mUnk_24[0], a);
    func_0208fdcc((Unk0208fc40 *) mUnk_24[1], a);
    func_0208fdcc((Unk0208fc40 *) mUnk_24[2], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void UnkStruct_0208d59c::func_v0() {
    Unk020b4f84 c;
    FSFile d;
    Unk0208fc40 *p;
    Unk0208fc40 *q;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_1c == 0) {
        func_020b45b8(&d, data_020eb778);
        mUnk_1c = func_020b20e8(func_0208cca4_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        mUnk_20 = func_020b4fb0(&c, data_020ead1c);
    }
    if (mUnk_24[0] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x70);
        if (p != 0) {
            func_02090068(p, 0);
            *(void **) p = data_020e9008;
            *OFFSET_PTR(s32, p, 0x6c) = 0;
        }
        mUnk_24[0] = p;
        func_0202a088(mUnk_24[0], (s32) mUnk_20, 2, 1);
        func_0208db1c((Unk0208fc40 *) mUnk_24[0], 0);
        func_02029f10(mUnk_24[0], mUnk_30, 65);
        func_0208fdb4((Unk0208fc40 *) mUnk_24[0], 1, -12, -8, 12, 8);
        *OFFSET_PTR(u8, mUnk_24[0], 0x69) = 1;
        func_0208fdcc((Unk0208fc40 *) mUnk_24[0], 1);
        func_02029ee4(mUnk_24[0], 0);
    }
    if (mUnk_24[1] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x70);
        if (p != 0) {
            q = (Unk0208fc40 *) mUnk_24[0];
            func_0208fec8(p, q);
            *(void **) p = data_020e9008;
            *OFFSET_PTR(s32, p, 0x6c) = *OFFSET_PTR(s32, q, 0x6c);
        }
        mUnk_24[1] = p;
        func_0208db1c((Unk0208fc40 *) mUnk_24[1], 1);
        func_02029f10(mUnk_24[1], mUnk_30, 46);
        func_0208fdb4((Unk0208fc40 *) mUnk_24[1], 1, -12, -8, 12, 8);
    }
    if (mUnk_24[2] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x70);
        if (p != 0) {
            q = (Unk0208fc40 *) mUnk_24[0];
            func_0208fec8(p, q);
            *(void **) p = data_020e9008;
            *OFFSET_PTR(s32, p, 0x6c) = *OFFSET_PTR(s32, q, 0x6c);
        }
        mUnk_24[2] = p;
        func_0208db1c((Unk0208fc40 *) mUnk_24[2], 2);
        func_02029f10(mUnk_24[2], mUnk_30, 171);
        func_0208fdb4((Unk0208fc40 *) mUnk_24[2], 1, -12, -8, 12, 8);
    }
    if (func_0208cca4_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void UnkStruct_0208d59c::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            mUnk_15 = func_0208db44(this, b, 65, 152);
            if (mUnk_14 != 0) {
                if ((u32) b < 65) {
                    func_02029f10(mUnk_24[0], mUnk_30, 65);
                } else if ((u32) b > 152) {
                    func_02029f10(mUnk_24[0], mUnk_30, 152);
                } else {
                    func_02029f10(mUnk_24[0], mUnk_30, b);
                }
            }
            break;
        case 1:
            func_0208daf4((Unk0208fc40 *) mUnk_24[1], 3, 0, -2);
            break;
        case 2:
            func_0208daf4((Unk0208fc40 *) mUnk_24[2], 4, 0, 2);
            break;
    }
}

UnkStruct_0208d59c::~UnkStruct_0208d59c() {
    s32 i;
    for (i = 2; i >= 0; i--) {
        if (mUnk_24[i] != 0) {
            if (mUnk_24[i] != 0) {
                ((Unk020f4724C *) mUnk_24[i])->vfunc_1();
            }
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

UnkStruct_0208d59c::UnkStruct_0208d59c(s32 a) : UnkStruct_020eb828(a) {
    s32 i;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_30 = 236;
    for (i = 0; i < 3; i++) {
        mUnk_24[i] = 0;
    }
}

s32 UnkStruct_0208da60::func_v5(u32 b, u32 c) {
    if ((mUnk_1b == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        if (c >= 65 && c <= 158 && b >= mUnk_30 - 12 && b <= mUnk_30 + 12) {
            mUnk_1b = 1;
            return func_0208db44(this, c, 65, 158);
        }
        mUnk_1b = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

void func_0208cca4(void *a, int b, int c, int d, int e) {
    Unk0208cca4A *p = (Unk0208cca4A *) a;
    p->mUnk_32 = b;
    p->mUnk_33 = c;
    p->mUnk_38 = e;
    p->mUnk_3c = d;
    if (p->mUnk_38 == 0) {
        if (p->mUnk_32 != 0) {
            func_02020214(a, d);
        }
        if (p->mUnk_33 != 0) {
            func_020201f0(a, d);
        }
    }
}
