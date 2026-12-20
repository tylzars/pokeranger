#include "ov013/code_02104e0c.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a088.h"
#include "main/code_0208d6bc.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208fdcc.h"
#include "main/code_0208cca4.h"
#include "main/code_02074ad4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0206facc.h"
#include "ov013/code_02104df8.h"
#include "ov013/code_02104588.h"
#include "ov013/code_02105420.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_020fa598.h"

static inline u32 func_ov013_02104e70_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_ov013_02104e70_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void UnkStruct_02105420::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            mUnk_15 = func_0208db44((UnkStruct_0208d59c *) this, b, 42, 115);
            if (mUnk_14 != 0) {
                if ((u32) b < 50) {
                    func_02029f10(mUnk_20[0], 240, 50);
                } else if ((u32) b > 123) {
                    func_02029f10(mUnk_20[0], 240, 123);
                } else {
                    func_02029f10(mUnk_20[0], 240, b);
                }
            }
            break;
        case 1:
            ((UnkStruct_021073c4 *) mUnk_20[1])->func_ov013_021054b0();
            break;
        case 2:
            ((UnkStruct_021073c4 *) mUnk_20[2])->func_ov013_021054b0();
            break;
    }
}

void UnkStruct_02105420::func_v0() {
    Unk020b4f84 c;
    FSFile d;
    Unk0208fc40 *p;
    Unk0208fc40 *q;
    u8 *r;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, data_ov013_02108100);
    if (mUnk_1c == 0) {
        mUnk_1c = func_020b20e8(func_ov013_02104e70_inline(&d, 1));
    }
    func_020b44a0(&d, mUnk_1c, 0);
    DC_FlushRange(mUnk_1c, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c, func_020b4554(&d));
    r = func_020b4f84(&c, 0);
    if (mUnk_20[0] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x74);
        if (p != 0) {
            func_02090068(p, 0);
            *(void **) p = data_020e9008;
            p->mUnk_6c = 0;
            *(void **) p = data_ov013_021073c4;
            *OFFSET_PTR(s32, p, 0x70) = 0;
        }
        mUnk_20[0] = p;
        func_0202a088(mUnk_20[0], (s32) r, 2, 1);
        func_02029f10(mUnk_20[0], 240, 50);
        func_0208db1c(mUnk_20[0], 1);
        func_0208fdb4(mUnk_20[0], 1, -12, -8, 6, 8);
        *OFFSET_PTR(u8, mUnk_20[0], 0x69) = 1;
        func_0208fdcc(mUnk_20[0], 1);
        func_02029ee4(mUnk_20[0], 2);
    }
    if (mUnk_20[1] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x74);
        if (p != 0) {
            q = mUnk_20[0];
            func_0208fec8(p, q);
            *(void **) p = data_020e9008;
            p->mUnk_6c = q->mUnk_6c;
            *(void **) p = data_ov013_021073c4;
            *OFFSET_PTR(s32, p, 0x70) = *OFFSET_PTR(s32, q, 0x70);
        }
        mUnk_20[1] = p;
        func_0208db1c(mUnk_20[1], 3);
        func_02029f10(mUnk_20[1], 240, 36);
        func_0208fdb4(mUnk_20[1], 1, -12, -8, 6, 8);
    }
    if (mUnk_20[2] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x74);
        if (p != 0) {
            q = mUnk_20[0];
            func_0208fec8(p, q);
            *(void **) p = data_020e9008;
            p->mUnk_6c = q->mUnk_6c;
            *(void **) p = data_ov013_021073c4;
            *OFFSET_PTR(s32, p, 0x70) = *OFFSET_PTR(s32, q, 0x70);
        }
        mUnk_20[2] = p;
        func_0208db1c(mUnk_20[2], 4);
        func_02029f10(mUnk_20[2], 240, 138);
        func_0208fdb4(mUnk_20[2], 1, -12, -8, 6, 8);
    }
    if (mUnk_20[3] == 0) {
        p = (Unk0208fc40 *) func_020b2118(0x74);
        if (p != 0) {
            q = mUnk_20[0];
            func_0208fec8(p, q);
            *(void **) p = data_020e9008;
            p->mUnk_6c = q->mUnk_6c;
            *(void **) p = data_ov013_021073c4;
            *OFFSET_PTR(s32, p, 0x70) = *OFFSET_PTR(s32, q, 0x70);
        }
        mUnk_20[3] = p;
        func_0208db1c(mUnk_20[3], 0);
        func_02029f10(mUnk_20[3], 231, 29);
        func_0208fdb4(mUnk_20[3], 2, 227, 42, 243, 131);
        func_02029ee4(mUnk_20[3], 3);
    }
    if (func_ov013_02104e70_inline2(&d) != 0) {
        FS_CloseFile(&d);
    }
}

void UnkStruct_02105420::func_v1(s32 a) {
    func_0208fdcc(mUnk_20[0], a);
    if (a == 1) {
        func_0208fdcc(mUnk_20[1], a);
        func_0208fdcc(mUnk_20[2], a);
    }
    func_0208fdcc(mUnk_20[3], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void UnkStruct_02105420::func_v3() {
    func_02029f10(mUnk_20[0], 240, mUnk_15 * 73 / mUnk_14 + 50);
}

s32 UnkStruct_02105420::func_v4(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_20[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (func_0208fd3c(mUnk_20[i], a, b) != 0) {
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

s32 UnkStruct_02105420::func_v5(s32 a, s32 b) {
    if ((mUnk_1b == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        if (func_0208fd3c(mUnk_20[3], a, b) != 0) {
            mUnk_1b = 1;
            return func_0208db44((UnkStruct_0208d59c *) this, b, 42, 115);
        }
        mUnk_1b = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

UnkStruct_021048b0::UnkStruct_021048b0(u8 a) {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = a;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov013_021080c0);
    mUnk_20 = func_020b20e8(func_ov013_02104e70_inline(&f, 1));
    func_020b44a0(&f, mUnk_20, 0);
    DC_FlushRange(mUnk_20, func_020b4554(&f));
    func_020b5148(&u, mUnk_20, func_020b4554(&f));
    q = func_020b4fb0(&u, data_ov013_0210711c);
    mUnk_10 = new UnkStruct_02104a6c((Unk02007048B *) q);
    func_020b45b8(&f, data_ov013_021080e0);
    mUnk_24 = func_020b20e8(func_ov013_02104e70_inline(&f, 1));
    func_020b44a0(&f, mUnk_24, 0);
    DC_FlushRange(mUnk_24, func_020b4554(&f));
    func_020b5148(&u, mUnk_24, func_020b4554(&f));
    q = func_020b4fb0(&u, data_ov013_0210711c);
    mUnk_14 = new UnkStruct_021048e0(q);
    mUnk_18 = new UnkStruct_021048e0(q);
    func_02029ee4(mUnk_18, 1);
    mUnk_1c = new UnkStruct_021048e0(q);
    func_ov013_02104df8();
    mUnk_2a = 0;
    if (func_ov013_02104e70_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_021048b0::~UnkStruct_021048b0() {
    if (mUnk_10 != 0) {
        delete mUnk_10;
    }
    if (mUnk_14 != 0) {
        if (mUnk_14 != 0) {
            mUnk_14->vfunc_04();
        }
    }
    if (mUnk_18 != 0) {
        if (mUnk_18 != 0) {
            mUnk_18->vfunc_04();
        }
    }
    if (mUnk_1c != 0) {
        if (mUnk_1c != 0) {
            mUnk_1c->vfunc_04();
        }
    }
    if (mUnk_20 != 0) {
        func_020b20b0(mUnk_20);
    }
    if (mUnk_24 != 0) {
        func_020b20b0(mUnk_24);
    }
}
