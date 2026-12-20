#include "main/code_020878ac.h"
#include "main/code_020b46d8.h"
#include "main/code_02003260.h"
#include "main/code_02001af4.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_02029ee4.h"
#include "main/code_0202b680.h"
#include "main/code_0202b6cc.h"
#include "main/code_0207208c.h"
#include "main/code_0208e8bc.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b708.h"
#include "main/code_0208ea70.h"
#include "main/code_0208eac8.h"
#include "main/code_0208eb20.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_02096610.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"

UnkStruct_0208802c::~UnkStruct_0208802c() {
    for (s32 i = 0; i < 22; i++) {
        if (mUnk_1c88[i] != 0) {
            delete mUnk_1c88[i];
            mUnk_1c88[i] = 0;
        }
    }
    if (mUnk_1c84 != 0) {
        func_020b20b0(mUnk_1c84);
    }
    if (mUnk_1c28 != 0) {
        func_020b20b0(mUnk_1c28);
    }
    if (mUnk_1c2c != 0) {
        func_020b20b0(mUnk_1c2c);
    }
}

static inline s32 func_0208802c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void UnkStruct_0208802c::func_0208802c() {
    s32 s;
    UnkStruct_0208802cC *p = (UnkStruct_0208802cC *) *(void **) ((u8 *) data_020f44bc + 0x6f38) + mUnk_14;
    FSFile f;
    u32 n;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    func_02096610(&mUnk_0404, 14, 2, mUnk_44);
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = func_020b2118(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (u8 *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_0208802c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    func_02096468(&mUnk_0404, g->mUnk_00);
    func_02096608(&mUnk_0404, 3, 2, 1);
    mUnk_0404.mUnk_00 &= ~2;
    u16 *t = func_02097f74(data_020f474c, 5, p->mUnk_04);
    func_020965f8(&mUnk_0404, 0, 0);
    func_020965e8(&mUnk_0404, 0, 3);
    func_02096524(&mUnk_0404);
    func_02096594(&mUnk_0404, t);
    DC_FlushRange(mUnk_0404.mUnk_04, mUnk_0404.mUnk_08);
    void *w = mUnk_0404.mUnk_04;
    u16 z = mUnk_0404.mUnk_08;
    func_0202b680((Unk0202b680 *) &mUnk_1c30);
    u32 q = func_0201cf50() + 0xfa0;
    func_020b6674(data_020f5008, 0x70, (s32) w, q, z);
}

static inline u32 func_02087dbc_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

UnkStruct_02087a38::UnkStruct_02087a38(s32 *param_1) : UnkStruct_0208802c(param_1), mUnk_24e4(0), mUnk_2510(0, 3) {
    Unk020b4f84 a;
    FSFile f;
    Unk0202ba08B *b;
    mUnk_40a1 = 0;
    mUnk_40a2 = 0;
    func_020b5124(&a);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_020eb550);
    mUnk_24e4 = func_020b20e8(func_02087dbc_inline(&f, 1));
    func_020b44a0(&f, mUnk_24e4, 0);
    DC_FlushRange(mUnk_24e4, func_020b4554(&f));
    func_020b5148(&a, mUnk_24e4, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&a, data_020eb568);
    func_0202b6f4(&mUnk_24e8, 0x400);
    func_0202b688(&mUnk_24e8, &mUnk_1ce0[2]);
    func_0202b5c8(&mUnk_24e8, 1, 0x2c00, 0x20, 0x400);
    func_0202b708(&mUnk_24e8, b, 1, 0, 0);
    if (func_0208802c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    func_0208e818(&mUnk_2580, data_020ea990.mUnk_18);
    func_02029f10(&mUnk_2580.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_2580.mUnk_0e00, 0);
    mUnk_2580.mUnk_0e4c = 3;
    mUnk_2580.mUnk_0e50 = 8;
    mUnk_2580.mUnk_0e52 = 0;
    func_0208e6e0(&mUnk_2580, 22, 21);
    func_0208ee58(&mUnk_2510, 9, mUnk_18, mUnk_1a, 0, 0);
}

UnkStruct_02087a38::~UnkStruct_02087a38() {
    if (mUnk_24e4 != 0) {
        func_020b20b0(mUnk_24e4);
    }
}

s32 UnkStruct_02087a38::func_02087a7c() {
    s32 r5;
    UnkStruct_0208802cD **r6;
    s16 t;
    func_0208e6f4(&mUnk_2580);
    func_0208ea0c(&mUnk_2510);
    switch (mUnk_40a2) {
        case 0:
            if (func_0202025c() != 0) {
                if (func_0208e8bc(&mUnk_2510) != 0) {
                    mUnk_40a2 = 2;
                    mUnk_40a1 = 0;
                }
            }
            break;
        case 2:
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                mUnk_40a1 = func_0208ea70(&mUnk_2510, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0) {
                mUnk_36 = 1;
                mUnk_40a1 = 6;
            } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                mUnk_40a1 = 6;
            }
            if (mUnk_40a1 != 0) {
                r5 = func_0208eac8(&mUnk_2510, (signed char) mUnk_40a1);
                mUnk_40a2 = 3;
                switch (mUnk_40a1) {
                    case 8:
                        mUnk_04.func_v2(31);
                        func_0208cca4(this, 1, 1, 10, 0);
                        r6 = &mUnk_2510.mUnk_48[r5];
                        if (*r6 != 0) {
                            r5 = (s16) func_02029eec((Unk020295fc *) &(*r6)->mUnk_0c24);
                        } else {
                            r5 = 0;
                        }
                        if (*r6 != 0) {
                            t = (s16) func_02029ef4(&(*r6)->mUnk_0c24);
                        } else {
                            t = 0;
                        }
                        mUnk_1c = t;
                        mUnk_1e = r5;
                        func_0208e938(&mUnk_2510, (signed char) mUnk_40a1, 6, 6, 2, 10, 5);
                        break;
                    case 7:
                        func_0208cca4(this, 0, 1, 10, 0);
                    case 9:
                        mUnk_04.func_v2(31);
                        r6 = &mUnk_2510.mUnk_48[r5];
                        if (*r6 != 0) {
                            r5 = (s16) func_02029eec((Unk020295fc *) &(*r6)->mUnk_0c24);
                        } else {
                            r5 = 0;
                        }
                        if (*r6 != 0) {
                            t = (s16) func_02029ef4(&(*r6)->mUnk_0c24);
                        } else {
                            t = 0;
                        }
                        mUnk_1c = t;
                        mUnk_1e = r5;
                        func_0208e938(&mUnk_2510, (signed char) mUnk_40a1, 7, 6, 2, 10, 5);
                        mUnk_2580.mUnk_0e4c = 4;
                        mUnk_2580.mUnk_0e50 = 8;
                        mUnk_2580.mUnk_0e52 = 0;
                        break;
                    case 6:
                        mUnk_04.func_v2(30);
                        func_0208cca4(this, 0, 1, 10, 0);
                        mUnk_1c = 24;
                        mUnk_1e = -32;
                        func_0208e938(&mUnk_2510, (signed char) mUnk_40a1, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 3:
            if (func_v5() != 0) {
                switch (mUnk_40a1) {
                    case 7:
                    case 8:
                        return 7;
                    case 9:
                        return 27;
                    case 6:
                        return 3;
                }
            }
            break;
    }
    return 5;
}

void UnkStruct_02087a38::func_02087a68() {
    func_0208cca4(this, 0, 1, 10, 0);
}

s32 UnkStruct_02087a38::func_02087a38() {
    if (func_02020278() != 0) {
        if (func_0202025c() != 0) {
            if (func_0208e8e8(&mUnk_2510) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

UnkStruct_020878ac::UnkStruct_020878ac(s32 *a) : UnkStruct_0208802c(a), mUnk_24e4(0) {
    func_0208e818(&mUnk_2510, data_020ea990.mUnk_18);
    func_02029f10(&mUnk_2510.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_2510.mUnk_0e00, 0);
    mUnk_2510.mUnk_0e4c = 3;
    mUnk_2510.mUnk_0e50 = 8;
    mUnk_2510.mUnk_0e52 = 0;
}

UnkStruct_020878ac::~UnkStruct_020878ac() {
    if (mUnk_24e4 != 0) {
        func_020b20b0(mUnk_24e4);
    }
}

s32 UnkStruct_020878ac::func_020878e0() {
    func_0208e6f4(&mUnk_2510);
    return 6;
}

void UnkStruct_020878ac::func_020878cc() {
    func_0208cca4(this, 0, 1, 10, 0);
}

s32 UnkStruct_020878ac::func_020878ac() {
    if (func_02020278() != 0) {
        if (func_0202025c() != 0) {
            return 1;
        }
    }
    return 0;
}
