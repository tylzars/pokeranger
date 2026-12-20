#include "ov005/code_020fcac8.h"
#include "main/code_02001af4.h"
#include "main/code_02007010.h"
#include "main/code_01ff8000.h"
#include "main/code_020070c8.h"
#include "main/code_02002274.h"
#include "main/code_020020d4.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_02097f74.h"
#include "main/code_02074ad4.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "ov005/code_020fb75c.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

extern u8 data_ov005_020fdd84[];
extern u8 data_ov005_020fdef8[];
extern u8 data_ov005_020fdf18[];
extern u8 data_ov005_020fdf24[];
extern u8 data_ov005_020fdf34[];
extern u8 data_ov005_020fdf44[];
extern u8 data_ov005_020fdf50[];
extern u8 data_ov005_020fdf60[];
extern u8 data_ov005_020fdf78[];
extern u32 data_ov005_020fd6c0[];
extern u16 data_ov005_020fd760[];

struct Unk020fd6e4 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
};
extern Unk020fd6e4 data_ov005_020fd6e4[];
extern Unk020fd6e4 data_ov005_020fd8f4[];
extern Unk020fd6e4 data_ov005_020fd8f8[];
extern Unk020fd6e4 data_ov005_020fd6e8[];

#pragma thumb on

static inline s32 func_020fcac8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020fcac8_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Unk02007048::Unk02007048(Unk02007048B *b) {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
    func_020070c8(this, b);
}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

inline UnkStruct_020fd1fc::UnkStruct_020fd1fc(Unk02007048B *a) : Unk02007048(a) {}

s32 func_ov005_020fcac8(UnkStruct_020fcf18 *a, u16 *b) {
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 k;
    u16 w;
    u16 *p;
    u16 *q;
    u16 *r;
    UnkStruct_020f1878 *s;
    a->mUnk_10->func_ov005_020fc9a4();
    a->mUnk_14->func_ov005_020fc9a4();
    a->mUnk_18->func_ov005_020fc9a4();
    a->mUnk_24 = 0;
    a->mUnk_25 = 0;
    a->mUnk_14->func_ov005_020fc8f0(8, 97 + a->mUnk_21 * 11, 150, 0x400, -1);
    i = a->mUnk_21;
    if (i == a->mUnk_20 - 1 && b[i] != 0) {
        a->mUnk_18->func_ov005_020fc8f0(7, 96, 150, 0x800, -1);
    } else {
        a->mUnk_18->func_ov005_020fc8f0(i, 96, 150, 0x800, -1);
    }
    if (a->mUnk_23 == 0) {
        return 0;
    }
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        s = data_020f1878;
        x = (u32) (s->mUnk_1c.mUnk_02 - 12) / 13;
        y = (u32) (s->mUnk_1c.mUnk_04 - 99) / 15;
        if (x >= 0 && x < 18 && y >= 0 && y < 5) {
            if (x >= 14 && x <= 17) {
                if (y == 4) {
                    a->mUnk_10->func_ov005_020fc8f0(9, 195, 106 - (y + 1) * 15, 0x400, 15);
                    i = a->mUnk_21;
                    if (i != 0) {
                        for (j = i; j >= 0; j--) {
                            if (b[j] != 0 && b[j] != 32) {
                                break;
                            }
                        }
                        if (j < 0) {
                            for (; i >= 0; i--) {
                                b[i] = 0;
                            }
                            a->mUnk_21 = 0;
                            a->mUnk_24 = 1;
                        }
                    } else {
                        a->mUnk_24 = 1;
                    }
                    a->mUnk_00.func_v2(34);
                    return 1;
                }
                if (y == 3) {
                    a->mUnk_10->func_ov005_020fc8f0(9, 195, 106 - (y + 1) * 15, 0x400, 15);
                    a->mUnk_24 = 1;
                    i = a->mUnk_21;
                    if (i == a->mUnk_20 - 1 && b[i] != 0) {
                        b[i] = 0;
                    } else {
                        if (i != 0) {
                            a->mUnk_21--;
                        }
                        b[a->mUnk_21] = 0;
                    }
                    a->mUnk_00.func_v2(32);
                    return 0;
                }
            }
            if (x >= 6 && x <= 9) {
                a->mUnk_10->func_ov005_020fc8f0(9, 90, 106 - (y + 1) * 15, 0x400, 15);
                if (y == 4) {
                    b[a->mUnk_21] = 32;
                    if (a->mUnk_21 < a->mUnk_20 - 1) {
                        a->mUnk_21 = a->mUnk_21 + 1;
                    }
                    a->mUnk_00.func_v2(34);
                    a->mUnk_24 = 1;
                    return 0;
                }
            }
            p = func_02097f74(data_020f474c, 21, data_ov005_020fd6c0[a->mUnk_22]);
            if (data_020f18ac->mUnk_0003 == 1 && a->mUnk_22 == 2) {
                for (k = 0; k < data_ov005_020fd760[k]; k++) {
                    p[k + 57] = data_ov005_020fd760[k];
                }
            }
            q = &p[x + y * 18];
            w = *q;
            a->mUnk_10->func_ov005_020fc8f0(8, x * 13 + 14, 105 - (y + 1) * 15, 0x400, 15);
            if ((u16) (w + 0xfebc) <= 1) {
                i = a->mUnk_21;
                if (i != 0) {
                    if (i != a->mUnk_20 - 1 || b[i] == 0) {
                        i--;
                    }
                    if (w == 0x144) {
                        j = 0;
                        r = &b[i];
                        for (; j < 6; j++) {
                            u16 v = *r;
                            if (data_ov005_020fd8f4[j].mUnk_00 <= v && v <= data_ov005_020fd8f4[j].mUnk_02) {
                                s32 m = (v - data_ov005_020fd8f4[j].mUnk_00) % data_ov005_020fd8f8[j].mUnk_00;
                                if (m < data_ov005_020fd8f8[j].mUnk_00) {
                                    *r += 1 - m;
                                }
                                break;
                            }
                        }
                        if (*r == 230) {
                            *r = 0x134;
                        }
                    } else {
                        j = 0;
                        r = &b[i];
                        for (; j < 2; j++) {
                            u16 v = *r;
                            if (data_ov005_020fd6e4[j].mUnk_00 <= v && v <= data_ov005_020fd6e4[j].mUnk_02) {
                                s32 m = (v - data_ov005_020fd6e4[j].mUnk_00) % data_ov005_020fd6e8[j].mUnk_00;
                                if (m < data_ov005_020fd6e8[j].mUnk_00) {
                                    *r += 2 - m;
                                }
                                break;
                            }
                        }
                    }
                }
            } else {
                b[a->mUnk_21] = *q;
                if (a->mUnk_21 < a->mUnk_20 - 1) {
                    a->mUnk_21 = a->mUnk_21 + 1;
                }
            }
            a->mUnk_00.func_v2(34);
            a->mUnk_24 = 1;
        }
    }
    return 0;
}

void UnkStruct_020fcf18::func_ov005_020fcea0(s32 a) {
    mUnk_20 = a;
    mUnk_21 = 0;
    mUnk_22 = 0;
    mUnk_24 = 0;
    mUnk_25 = 0;
    mUnk_10->func_ov005_020fc8f0(8, 0, 0, 0x400, 0);
    mUnk_14->func_ov005_020fc8f0(8, 0, 0, 0x400, 0);
    mUnk_18->func_ov005_020fc8f0(1, 0, 0, 0x800, 0);
    mUnk_18->mUnk_2b2 = 31;
    mUnk_23 = 0;
}

UnkStruct_020fcf18::~UnkStruct_020fcf18() {
    if (mUnk_10 != 0) {
        delete mUnk_10;
    }
    if (mUnk_14 != 0) {
        delete mUnk_14;
    }
    if (mUnk_18 != 0) {
        delete mUnk_18;
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

UnkStruct_020fcf18::UnkStruct_020fcf18(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk02007048B *t;
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov005_020fdef8);
    mUnk_1c = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1c, 0);
    DC_FlushRange(mUnk_1c, func_020b4554(&f));
    func_020b5148(&u, mUnk_1c, func_020b4554(&f));
    t = (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_10 = new UnkStruct_020fca30(t);
    mUnk_14 = new UnkStruct_020fca30(t);
    mUnk_18 = new UnkStruct_020fca30(t);
    func_ov005_020fcea0(a);
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_ov005_020fd03c(UnkStruct_020fd1fc *a) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    a->vfunc_0c();
}

void func_ov005_020fd08c(UnkStruct_020fd230 *a, s32 b) {
    UnkStruct_020fd1fc *p;
    a->mUnk_2cc = b;
    func_020070c8(a, a->mUnk_2d0[a->mUnk_2cc]);
    if (b == 2) {
        if (a->mUnk_2c8 == 0) {
            a->mUnk_2cd = 150;
        } else {
            a->mUnk_2cd = 135;
        }
        if (a->mUnk_2d0[3] != 0) {
            p = new UnkStruct_020fd1fc(a->mUnk_2d0[3]);
            a->mUnk_2b4 = p;
            func_0200702c(a->mUnk_2b4, (Vec3 *) a->vfunc_08());
        }
    }
}

void func_ov005_020fd148(UnkStruct_020fd230 *a) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    a->vfunc_0c();
    if (a->mUnk_2b4 != 0) {
        func_ov005_020fd03c(a->mUnk_2b4);
    }
}

void func_ov005_020fd190(UnkStruct_020fd230 *a) {
    func_01ff8b04(a);
    if (a->mUnk_2cd != 0) {
        a->mUnk_2cd--;
        if (a->mUnk_2cd == 0) {
            a->mUnk_2b8.func_v2(18);
        }
    }
    if (a->mUnk_2b4 != 0) {
        func_01ff8b04(a->mUnk_2b4);
        if (func_020020d4(&a->mUnk_2b4->mUnk_2a0, a->mUnk_2b4->mUnk_30) != 0) {
            delete a->mUnk_2b4;
            a->mUnk_2b4 = 0;
        }
    }
}

UnkStruct_020fd1fc::~UnkStruct_020fd1fc() {}

UnkStruct_020fd230::~UnkStruct_020fd230() {
    if (mUnk_2b4 != 0) {
        delete mUnk_2b4;
        mUnk_2b4 = 0;
    }
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

UnkStruct_020fd230::UnkStruct_020fd230(u8 a) : mUnk_2b0(0), mUnk_2b4(0), mUnk_2c8(a), mUnk_2cc(0), mUnk_2cd(0) {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_2c8 == 0) {
        func_020b45b8(&f, data_ov005_020fdf18);
    } else {
        func_020b45b8(&f, data_ov005_020fdf24);
    }
    mUnk_2b0 = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_2b0, 0);
    DC_FlushRange(mUnk_2b0, func_020b4554(&f));
    func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
    mUnk_2d0[0] = (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_2d0[1] = (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdf34);
    mUnk_2d0[2] = (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdf44);
    mUnk_2d0[3] = (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdf50);
    func_ov005_020fd08c(this, 0);
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_ov005_020fd468(UnkStruct_020fd4a8 *a) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    a->vfunc_0c();
}

void func_ov005_020fd4a0(UnkStruct_020fd4a8 *a) {
    func_01ff8b04(a);
}

UnkStruct_020fd4a8::~UnkStruct_020fd4a8() {
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

UnkStruct_020fd4a8::UnkStruct_020fd4a8(u8 a) : mUnk_2b0(0) {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a == 0) {
        func_020b45b8(&f, data_ov005_020fdf60);
    } else {
        func_020b45b8(&f, data_ov005_020fdf78);
    }
    mUnk_2b0 = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_2b0, 0);
    DC_FlushRange(mUnk_2b0, func_020b4554(&f));
    func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
    func_020070c8(this, (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdd84));
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_020fc698::~UnkStruct_020fc698() {}
