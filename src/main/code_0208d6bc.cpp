#include "main/code_0208d6bc.h"
#include "main/code_0208cca4.h"
#include "main/code_02074ad4.h"
#include "main/code_0200140c.h"
#include "main/code_02006e80.h"
#include "main/code_0207107c.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_020b44a0.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a088.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208fdcc.h"
#include "main/code_0208fde8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020020d4.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_020b7ac8.h"
#include "main/code_020701e4.h"

#pragma thumb on

static inline u32 func_0208d814_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0208d814_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s32 UnkStruct_0208da60::func_v4(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_24[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (func_0208fd3c(mUnk_24[i], a, b) != 0) {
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

void UnkStruct_0208da60::func_v3() {
    func_02029f10(mUnk_24[0], mUnk_30, mUnk_15 * 77 / mUnk_14 + 73);
}

void UnkStruct_0208da60::func_v1(s32 a) {
    func_0208fdcc(mUnk_24[0], a);
    func_0208fdcc(mUnk_24[1], a);
    func_0208fdcc(mUnk_24[2], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void UnkStruct_0208da60::func_v0() {
    Unk020b4f84 c;
    FSFile d;
    Unk0208fc40 *p;
    Unk0208fc40 *q;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_1c == 0) {
        func_020b45b8(&d, data_020eb798);
        mUnk_1c = func_020b20e8(func_0208d814_inline(&d, 1));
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
            p->mUnk_6c = 0;
        }
        mUnk_24[0] = p;
        func_0202a088(mUnk_24[0], (s32) mUnk_20, 3, 1);
        func_0208db1c(mUnk_24[0], 4);
        func_02029f10(mUnk_24[0], mUnk_30, 73);
        func_0208fdb4(mUnk_24[0], 1, -12, -8, 12, 8);
        *OFFSET_PTR(u8, mUnk_24[0], 0x69) = 1;
        func_0208fdcc(mUnk_24[0], 1);
        func_02029ee4(mUnk_24[0], 0);
    }
    if (mUnk_24[1] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x70);
        if (p != 0) {
            q = mUnk_24[0];
            func_0208fec8(p, q);
            *(void **) p = data_020e9008;
            p->mUnk_6c = q->mUnk_6c;
        }
        mUnk_24[1] = p;
        func_0208db1c(mUnk_24[1], 0);
        func_02029f10(mUnk_24[1], mUnk_30, 53);
        func_0208fdb4(mUnk_24[1], 1, -12, -8, 12, 8);
    }
    if (mUnk_24[2] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x70);
        if (p != 0) {
            q = mUnk_24[0];
            func_0208fec8(p, q);
            *(void **) p = data_020e9008;
            p->mUnk_6c = q->mUnk_6c;
        }
        mUnk_24[2] = p;
        func_0208db1c(mUnk_24[2], 2);
        func_02029f10(mUnk_24[2], mUnk_30, 171);
        func_0208fdb4(mUnk_24[2], 1, -12, -8, 12, 8);
    }
    if (func_0208d814_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void UnkStruct_0208da60::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
                func_0208db1c(mUnk_24[0], 4);
            } else {
                mUnk_15 = func_0208db44((UnkStruct_0208d59c *) this, b, 73, 150);
                if (mUnk_14 != 0) {
                    if ((u32) b < 73) {
                        func_02029f10(mUnk_24[0], mUnk_30, 73);
                    } else if ((u32) b > 150) {
                        func_02029f10(mUnk_24[0], mUnk_30, 150);
                    } else {
                        func_02029f10(mUnk_24[0], mUnk_30, b);
                    }
                }
                func_0208db1c(mUnk_24[0], 5);
            }
            break;
        case 1:
            func_0208daf4(mUnk_24[1], 1, 0, 0);
            break;
        case 2:
            func_0208daf4(mUnk_24[2], 3, 0, 0);
            break;
    }
}

UnkStruct_0208da60 *func_0208da60(UnkStruct_0208da60 *a) {
    s32 i;
    *(void **) a = data_020e91bc;
    for (i = 2; i >= 0; i--) {
        if (a->mUnk_24[i] != 0) {
            if (a->mUnk_24[i] != 0) {
                ((Unk020f4724C *) a->mUnk_24[i])->vfunc_1();
            }
        }
    }
    if (a->mUnk_1c != 0) {
        func_020b20b0(a->mUnk_1c);
    }
    *(void **) a = data_020eb828;
    OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->UnkStruct_020b7ac8::~UnkStruct_020b7ac8();
    return a;
}

// non-matching: size: the constructor call at +0x12 is preceded by cmp r0, #0 / beq.n; 4 bytes larger
UnkStruct_0208da60 *func_0208daa8(UnkStruct_0208da60 *a, s32 b) {
    s32 i;
    *(void **) a = data_020eb828;
    new (OFFSET_PTR(UnkStruct_020b7ac8, a, 4)) UnkStruct_020b7ac8();
    a->mUnk_14 = 0;
    a->mUnk_15 = 0;
    a->mUnk_16 = b;
    a->mUnk_17 = 0;
    a->mUnk_18 = 0;
    a->mUnk_19 = 0;
    a->mUnk_1a = 0;
    a->mUnk_1b = 0;
    *(void **) a = data_020e91bc;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_30 = 236;
    for (i = 0; i < 3; i++) {
        a->mUnk_24[i] = 0;
    }
    return a;
}

void func_0208daf4(Unk0208fc40 *a, s32 b, s32 c, s32 d) {
    func_0202a148(a, b);
    func_0208fcd0(a, c, d, 10, 5, 0);
}

void func_0208db1c(Unk0208fc40 *a, s32 b) {
    a->mUnk_6c = b;
    func_0202a148(a, a->mUnk_6c);
}

void func_0208db28(Unk0208fc40 *a) {
    func_0208fde8(a);
    if (a->mUnk_64 == 0) {
        func_0202a148(a, a->mUnk_6c);
    }
}

u8 func_0208db44(UnkStruct_0208d59c *a, u32 b, s32 c, s32 d) {
    s32 e;
    s32 f;
    if (b <= c) {
        return 0;
    }
    if (b >= d) {
        return a->mUnk_14;
    }
    e = a->mUnk_14;
    if (e != 0) {
        f = (s32) ((float) e * ((float) (b - c) / (float) (d - c)));
        if (e >= f) {
            return f;
        }
        return e;
    }
    return 0;
}

s32 func_0208dba8(UnkStruct_0208d59c *a, s32 b) {
    if (a->mUnk_15 > 0) {
        a->mUnk_15 = a->mUnk_15 - b;
        if (a->mUnk_15 < 0) {
            a->mUnk_15 = 0;
        }
        a->func_v3();
        return 1;
    }
    return 0;
}

s32 func_0208dbd4(UnkStruct_0208d59c *a, s32 b) {
    if (a->mUnk_15 < a->mUnk_14) {
        a->mUnk_15 = a->mUnk_15 + b;
        if (a->mUnk_15 > a->mUnk_14) {
            a->mUnk_15 = a->mUnk_14;
        }
        a->func_v3();
        return 1;
    }
    return 0;
}

void func_0208dc04(UnkStruct_0208d59c *a, u8 b, u8 c) {
    a->mUnk_14 = b;
    a->mUnk_15 = c;
    a->func_v3();
    a->func_v1(0);
}

void func_0208dc20(UnkStruct_0208d59c *a, s32 b, s32 c) {
    s32 d;
    s32 e;
    if (a->mUnk_19 != 0) {
        if (a->mUnk_18 != 0) {
            if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
                a->mUnk_18 = 0;
            }
            a->func_v2(0, c);
        } else {
            d = a->func_v4(b, c);
            switch (d) {
                case 0:
                    a->mUnk_18 = 1;
                    a->func_v2(d, c);
                    break;
                case 1:
                    if (func_0208dba8(a, 1) != 0) {
                        a->func_v2(d, c);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(34);
                    }
                    break;
                case 2:
                    if (func_0208dbd4(a, 1) != 0) {
                        a->func_v2(d, c);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(34);
                    }
                    break;
                case 3:
                    if (func_0208dba8(a, a->mUnk_16) != 0) {
                        a->func_v2(d, c);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(34);
                    }
                    break;
                case 4:
                    if (func_0208dbd4(a, a->mUnk_16) != 0) {
                        a->func_v2(d, c);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(34);
                    }
                    break;
            }
            e = a->func_v5(b, c);
            if (e != -1) {
                if (a->mUnk_17 == 0) {
                    if (e > a->mUnk_15) {
                        func_0208dbd4(a, 1);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(37);
                        a->mUnk_17 = 2;
                    } else if (e < a->mUnk_15) {
                        func_0208dba8(a, 1);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(37);
                        a->mUnk_17 = 1;
                    }
                } else if (a->mUnk_17 == 2) {
                    if (e > a->mUnk_15) {
                        func_0208dbd4(a, 1);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(37);
                    }
                } else if (a->mUnk_17 == 1) {
                    if (e < a->mUnk_15) {
                        func_0208dba8(a, 1);
                        OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->func_v2(37);
                    }
                }
            }
        }
        if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
            a->mUnk_17 = 0;
        }
    }
}
