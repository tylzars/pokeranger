#include "ov013/code_02104588.h"
#include "main/code_02007010.h"
#include "ov013/code_02105664.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_02006e80.h"
#include "main/code_0208cca4.h"
#include "main/code_0208d6bc.h"
#include "main/code_0208fdcc.h"
#include "main/code_020020d4.h"
#include "main/code_020b7ac8.h"
#include "main/code_0206facc.h"
#include "ov013/code_02102fd0.h"
#include "ov013/code_020faff0.h"
#include "main/code_020b20b0.h"
#include "main/code_0208fc40.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a088.h"
#include "main/code_0208fcd0.h"
#include "main/code_02073eb8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "ov013/code_020fa598.h"
#include "main/code_0201f034.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_020b5504.h"
#include "main/code_020b494c.h"
#include "code_020cc1b8.h"
#include "main/code_02097f74.h"
#include "main/code_020b6714.h"
#include "main/code_020b1064.h"
#include "main/code_02064824.h"
#include "main/code_020519cc.h"
#include "main/code_020021e8.h"
#include "main/code_020070c8.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020b132c.h"
#include "main/code_02029f5c.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "registers.h"
#include "main/code_0201f150.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0201cf54.h"
#include "main/code_0204efa8.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_020b567c.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "ov013/code_02106eb8.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"

void UnkStruct_02105784::func_ov013_02105618(s32 a) {
    Vec3 v;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    if (a == 0) {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x200;
    } else {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x400;
    }
    func_0200702c(mUnk_0c[a], &v);
}

void func_ov013_021055fc(UnkStruct_02105784 *a, s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        a->func_ov013_02105500(b, i);
    }
}

void UnkStruct_02105784::func_ov013_02105500(s32 a, s32 b) {
    mUnk_16[b] = mUnk_14[b];
    mUnk_14[b] = a;
    switch (mUnk_14[b]) {
        case 0:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->mUnk_305 = 0;
            break;
        case 1:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105a88(0x200);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 2:
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 3:
            mUnk_0c[b]->func_ov013_021059c8(1);
            break;
        case 4:
            mUnk_0c[b]->func_ov013_021059c8(2);
            break;
        case 5:
            mUnk_0c[b]->func_ov013_021059c8(3);
            break;
        case 6:
            mUnk_0c[b]->func_ov013_021059c8(4);
            break;
        case 7:
            if (b == 0) {
                mUnk_0c[b]->func_ov013_02105aac(mUnk_04[1]);
            }
            mUnk_0c[b]->func_ov013_021059c8(5);
            break;
        case 8:
            mUnk_0c[b]->func_ov013_02105a88(-0xe00);
            break;
        case 9:
            break;
    }
}

void UnkStruct_02105784::func_ov013_021054e4(s32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_021059c8(a);
    }
}

void UnkStruct_021073c4::vfunc_08() {
    UnkStruct_0206fe3c::vfunc_08();
    if (mUnk_70 != 0) {
        mUnk_70 -= 1;
        if (mUnk_70 == 0) {
            func_0208fdcc(this, 1);
        }
    }
}

void UnkStruct_021073c4::func_ov013_021054b0() {
    mUnk_70 = 10;
    func_0208fdcc(this, 0);
}

CommuScrollBarCtrl::CommuScrollBarCtrl(s32 a) : UnkStruct_020eb828(a) {
    s32 i;
    mUnk_1c = 0;
    for (i = 0; i < 4; i++) {
        mUnk_20[i] = 0;
    }
}

CommuScrollBarCtrl::~CommuScrollBarCtrl() {
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (mUnk_20[i] != 0) {
            if (mUnk_20[i] != 0) {
                mUnk_20[i]->vfunc_04();
            }
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

static inline u32 func_ov013_02104e70_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_ov013_02104e70_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void CommuScrollBarCtrl::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            mUnk_15 = func_0208db44(this, b, 42, 115);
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

void CommuScrollBarCtrl::func_v0() {
    Unk020b4f84 c;
    FSFile d;
    UnkStruct_021073c4 *p;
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
        p = new UnkStruct_021073c4(0);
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
        p = new UnkStruct_021073c4(*mUnk_20[0]);
        mUnk_20[1] = p;
        func_0208db1c(mUnk_20[1], 3);
        func_02029f10(mUnk_20[1], 240, 36);
        func_0208fdb4(mUnk_20[1], 1, -12, -8, 6, 8);
    }
    if (mUnk_20[2] == 0) {
        p = new UnkStruct_021073c4(*mUnk_20[0]);
        mUnk_20[2] = p;
        func_0208db1c(mUnk_20[2], 4);
        func_02029f10(mUnk_20[2], 240, 138);
        func_0208fdb4(mUnk_20[2], 1, -12, -8, 6, 8);
    }
    if (mUnk_20[3] == 0) {
        p = new UnkStruct_021073c4(*mUnk_20[0]);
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

void CommuScrollBarCtrl::func_v1(s32 a) {
    func_0208fdcc(mUnk_20[0], a);
    if (a == 1) {
        func_0208fdcc(mUnk_20[1], a);
        func_0208fdcc(mUnk_20[2], a);
    }
    func_0208fdcc(mUnk_20[3], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void CommuScrollBarCtrl::func_v3() {
    func_02029f10(mUnk_20[0], 240, mUnk_15 * 73 / mUnk_14 + 50);
}

s32 CommuScrollBarCtrl::func_v4(s32 a, s32 b) {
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

s32 CommuScrollBarCtrl::func_v5(u32 a, u32 b) {
    if ((mUnk_1b == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        if (func_0208fd3c(mUnk_20[3], a, b) != 0) {
            mUnk_1b = 1;
            return func_0208db44(this, b, 42, 115);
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

void UnkStruct_021048b0::func_ov013_02104df8() {
    *OFFSET_PTR(u8, this, 0x29) = 0;
    *OFFSET_PTR(u8, this, 0x2b) = 0;
    *OFFSET_PTR(u8, this, 0x2c) = 0;
}

static inline Unk020519ccH *func_ov013_02104588_inline(void *p) {
    return new (p) Unk020519ccH(0x2e, 14, 0x19000, 0);
}

inline Billboard::Billboard() {
    func_020b6494(&mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

s32 UnkStruct_021048b0::func_ov013_02104b70(u16 *a, s32 b, s32 c) {
    UnkStruct_020f1878 *s;
    s32 x;
    s32 y;
    s32 i;
    mUnk_10->func_ov013_021049ec(b);
    mUnk_2b = 0;
    mUnk_2c = 0;
    i = mUnk_29;
    if (i == mUnk_28 - 1 && a[i] != 0) {
        func_ov013_02104890(mUnk_18, 12, 128 - c, 82);
    } else {
        func_ov013_02104890(mUnk_18, i, 128 - c, 82);
    }
    i = mUnk_29;
    if (i < 4) {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 57 - c, 66);
    } else if (i < 8) {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 66 - c, 66);
    } else {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 75 - c, 66);
    }
    func_ov013_02104890(mUnk_1c, 15, 136 - c, 81);
    if (mUnk_2a == 0) {
        return 0;
    }
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        s = data_020f1878;
        x = (u32) (s->mUnk_1c.mUnk_02 - 12) / 13;
        y = (u32) (s->mUnk_1c.mUnk_04 - 47) / 15;
        if (x >= 0 && x < 18 && y >= 0 && y < 5) {
            if (x >= 14 && x <= 17) {
                if (y == 4) {
                    mUnk_10->func_ov013_02104918(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    i = mUnk_29;
                    if (i != 0) {
                        s32 k = i;
                        while (k >= 0) {
                            if (a[k] != 0 && a[k] != 32) {
                                break;
                            }
                            k--;
                        }
                        if (k < 0) {
                            for (; i >= 0; i--) {
                                a[i] = 0;
                            }
                            mUnk_29 = 0;
                            mUnk_2b = 1;
                        }
                    } else {
                        mUnk_2b = 1;
                    }
                    mUnk_00.func_v2(34);
                    return 1;
                } else if (y == 3) {
                    mUnk_10->func_ov013_02104918(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    mUnk_2b = 1;
                    i = mUnk_29;
                    if (i == mUnk_28 - 1 && a[i] != 0) {
                        a[i] = 0;
                    } else {
                        if (i != 0) {
                            mUnk_29--;
                        }
                        a[mUnk_29] = 0;
                    }
                    mUnk_00.func_v2(32);
                    return 0;
                }
            }
            {
                u32 v;
                u16 *p = func_02097f74(data_020f474c, 17, 0xd50051) + (x + y * 18);
                v = *p;
                mUnk_10->func_ov013_02104918(8, x * 13 + 14, 157 - (y + 1) * 15, 0x400, 15);
                if (v != 0x144 && v != 0x145) {
                    a[mUnk_29] = *p;
                    if (mUnk_29 < mUnk_28 - 1) {
                        mUnk_29 = mUnk_29 + 1;
                    }
                }
                mUnk_00.func_v2(34);
                mUnk_2b = 1;
            }
        }
    }
    return 0;
}

void UnkStruct_021048b0::func_ov013_02104b64() {
    mUnk_10->func_ov013_021049b0();
}

UnkStruct_02104a6c::UnkStruct_02104a6c(Unk02007048B *a) {
    mUnk_2b0 = 0;
    mUnk_2b2 = 0;
    mUnk_2b4 = 0;
    mUnk_2b6 = 0;
    mUnk_2b8 = 15;
    func_020070c8(this, a);
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, 0);
    mUnk_84 |= 1;
}

UnkStruct_02104a6c::~UnkStruct_02104a6c() {}

void UnkStruct_02104a6c::func_ov013_021049ec(s32 a) {
    s16 b;
    Vec3 v;
    if (mUnk_2b7 > 0) {
        mUnk_2b7 = mUnk_2b7 - 1;
        if (mUnk_2b7 == 0) {
            mUnk_84 |= 1;
        }
    }
    b = mUnk_2b2 + a;
    if (b > 0x200) {
        b -= 0x200;
    } else if (b < 0) {
        b += 0x200;
    }
    func_020b1468(&v, (mUnk_2b0 - 128) << 5, (b - 96) << 5, mUnk_2b4);
    func_0200702c(this, &v);
}

void UnkStruct_02104a6c::func_ov013_021049b0() {
    if (mUnk_2b8 != 0) {
        func_020071f8(this, 0, 0, 3, 21, mUnk_2b8, 0);
        func_02007484(this, vfunc_08()->z, 3);
    }
}

void UnkStruct_02104a6c::func_ov013_02104918(u8 a, s32 b, s32 c, s32 d, s8 e) {
    Vec3 v;
    mUnk_2b0 = b;
    mUnk_2b2 = c;
    mUnk_2b4 = d;
    mUnk_2b6 = a;
    mUnk_2b7 = e;
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_2b6);
    if (mUnk_2b7 == 0) {
        mUnk_84 |= 1;
    } else {
        mUnk_84 &= ~1;
    }
    func_020b1468(&v, (mUnk_2b0 - 128) << 5, (mUnk_2b2 - 96) << 5, mUnk_2b4);
    func_0200702c(this, &v);
}

UnkStruct_021048e0::UnkStruct_021048e0(u8 *a) : Obj(32) {
    func_0202a088(this, (s32) a, 0, 1);
    func_0202a148(this, 0);
    func_02029f5c(this, 1);
}

UnkStruct_021048e0::~UnkStruct_021048e0() {}

void func_ov013_02104890(Obj *a, s8 b, s32 c, s32 d) {
    func_0202a148(a, b);
    func_02029f5c(a, 0);
    func_02029f10(a, c, d);
}

void func_ov013_02104878() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

ModeCommuInit::ModeCommuInit() {
    Unk020519ccH *p;
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f0b4(&(Unk0201f034 &) *this, 3);
    func_0201f074(&(Unk0201f034 &) *this, 4);
    func_0201f114(&(Unk0201f034 &) *this, 8);
    func_0201f094(&(Unk0201f034 &) *this, 0x10);
    func_0201f0f4(&(Unk0201f034 &) *this, 0x60);
    func_0201f054(&(Unk0201f034 &) *this, 0x100);
    func_020b6674(data_020f5008, 0x27, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x8008;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x410;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT &= ~3;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x518;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG0CNT &= ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4208;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x40c;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x510;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    func_020b5600((Unk020b5504 *) data_020f5004, 0x20000, 0x10000);
    func_0201ca90(data_020f18bc, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0x4000, 0x8000,
                  0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    func_0201cff4(data_020f18c0);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e584(&data_020f18c8->mUnk_08, 3);
    func_0201e584(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 0x46);
    func_020b1074(1, func_ov013_02104878);
    p = func_ov013_02104588_inline(::operator new(0x2c));
    data_ov013_021083e4 = p;
    func_020648bc(p->mUnk_0024.mUnk_04, data_ov013_021080ac);
}
