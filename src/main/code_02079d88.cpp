#include "main/code_02079d88.h"
#include "main/code_0207932c.h"
#include "main/code_02078df0.h"
#include "main/code_020834ec.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b6714.h"
#include "main/code_02019208.h"
#include "main/code_02019218.h"
#include "main/code_020701e4.h"
#include "code_020cbe2c.h"
#include "cpu_copy_fill_2.h"
#include "file_archive_access_7.h"
#include "main/code_0207890c.h"
#include "main/code_020147d4.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_0207018c.h"
#include "main/code_02090c28.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_02079dd8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0207a9a0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void UnkStruct_0207e554::func_02079d88() {
    if (mUnk_7150.mUnk_14 != 0) {
        func_0207932c(mUnk_7fca[mUnk_81a0 + mUnk_81a4]);
    } else {
        func_02078df0(mUnk_7fca[mUnk_81a0 + mUnk_81a4]);
    }
}

void UnkStruct_0207e554::func_02079dd8() {
    Unk020b4f84 u;
    FSFile f;
    u32 n;
    u32 m;
    u8 *p;
    Unk0202ba08C *c;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_6fbc == 0) {
        func_020b45b8(&f, data_020eb158);
        n = func_020b4554(&f);
        func_020b45b8(&f, data_020eb170);
        m = func_020b4554(&f);
        if (n < m) {
            n = func_020b4554(&f);
        }
        mUnk_6fbc = func_020b20e8(((n >> 2) + 1) << 2);
        func_0202b6f4((Unk0202ba08 *) &mUnk_7014, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_7014, mUnk_5fb4);
        func_0202b5c8((Unk0202ba08 *) &mUnk_7014, 5, 0x2800, 0x60, 0x800);
    }
    if (mUnk_7150.mUnk_14 != 0) {
        func_020b45b8(&f, data_020eb158);
    } else {
        func_020b45b8(&f, data_020eb170);
    }
    func_020b44a0(&f, mUnk_6fbc, 0);
    DC_FlushRange(mUnk_6fbc, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fbc, func_020b4554(&f));
    p = func_020b4f84(&u, 0);
    c = ((Unk0202ba08B *) p)->mUnk_04;
    if (mUnk_7150.mUnk_14 == 0) {
        c->mUnk_04 = 0x1060;
    }
    func_0202b708((Unk0202ba08 *) &mUnk_7014, (Unk0202ba08B *) p, 5, 0, 0);
    if (func_02079dd8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 UnkStruct_0207e554::func_02079f04(s32 a) {
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    if (func_02019208(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_00) == 1) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_0207e554::func_02079f60(s32 a) {
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    if (func_0201920c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_00) == 1) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_0207e554::func_02079fbc(s32 a) {
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    if (func_02019218(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_02) == 1) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_0207e554::func_0207a018(s32 a) {
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    if (func_02019250(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_02) == 1) {
        return 1;
    }
    return 0;
}

void UnkStruct_0207e554::func_0207a074() {
    switch (mUnk_81a7) {
        case 1:
        case 4:
            mUnk_8190 += 16;
            if (mUnk_8190 > 160) {
                mUnk_8190 = 160;
                mUnk_81a7 = 0;
            }
            break;
        case 2:
            mUnk_8190 -= 16;
            if (mUnk_8190 < 0) {
                mUnk_8190 = 0;
                mUnk_81a7 = 0;
            }
            break;
    }
    func_020b66c8(data_020f5008, 97, mUnk_8190 & 0x1ff, 0);
}

void UnkStruct_0207e554::func_0207a0e8(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a148(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a1a8() {
    s32 t;
    u16 k;
    s32 j;
    s32 x;
    s32 y;
    switch (mUnk_817c) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            Unk0207e554B v = mUnk_7150.mUnk_08[k];
            for (x = 0; x < 4; x++) {
                for (y = 0; y < 4; y++) {
                    if (t == ((Unk020f4734B *) ((u8 *) data_020f4734->mUnk_04 + v.mUnk_00 * 80))
                                 ->mUnk_20[x]
                                 .mUnk_04[y]
                                 .mUnk_00) {
                        if (func_02079f60(k) != 0 || func_02079f04(k) != 0) {
                            mUnk_7fca[j] = k;
                            mUnk_81a2 = mUnk_81a2 + 1;
                        }
                        x = 4;
                        y = x;
                    }
                }
            }
            if (mUnk_7fca[j] != 0) {
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a2e4(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f60(v) != 0 || func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a350() {
    u16 k = 0;
    s32 j = 0;
    s16 *q = &mUnk_81a2;
    for (; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            if (func_02079f60(k) != 0 || func_02079f04(k) != 0) {
                mUnk_7fca[j] = k;
                *q = *q + 1;
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a3ac(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a418() {
    s32 t;
    u16 k;
    s32 j;
    switch (mUnk_817c) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        case 38:
            t = 28;
            break;
        case 40:
            t = 17;
            break;
        case 42:
            t = 18;
            break;
        case 43:
            t = 24;
            break;
        case 44:
            t = 23;
            break;
        case 45:
            t = 30;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            Unk0207e554C v = mUnk_7150.mUnk_04[k];
            if (v.mUnk_00 != 0 && t == data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_2c->mUnk_08 &&
                func_02079fbc(k) != 0) {
                mUnk_7fca[j] = k;
                mUnk_81a2 = mUnk_81a2 + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a524() {
    u16 k;
    s32 j;
    u16 t = mUnk_817c - 10;
    if (mUnk_817c < 10 || mUnk_817c > 27) {
        return;
    }
    k = 0;
    if (mUnk_817c == 27) {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                Unk0207e554C v = mUnk_7150.mUnk_04[k];
                if ((v.mUnk_00 == 191 || v.mUnk_00 == 193) && func_02079fbc(k) != 0) {
                    mUnk_7fca[j] = k;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    } else {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                Unk0207e554C v = mUnk_7150.mUnk_04[k];
                if (v.mUnk_00 != 0 && t == data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_30->mUnk_0c &&
                    func_02079fbc(k) != 0) {
                    mUnk_7fca[j] = k;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    }
}

void UnkStruct_0207e554::func_0207a630() {
    u16 k;
    s32 j;
    u16 t = mUnk_817c - 10;
    if (mUnk_817c < 10 || t > 16) {
        return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            Unk0207e554C v = mUnk_7150.mUnk_04[k];
            if ((v.mUnk_08 == t || v.mUnk_09 == t) && func_02079fbc(k) != 0) {
                mUnk_7fca[j] = k;
                mUnk_81a2 = mUnk_81a2 + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a6c8(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a728(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a788(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void UnkStruct_0207e554::func_0207a7f4(Unk0207e554F *a) {
    s32 r = mUnk_7150.mUnk_0c;
    u16 k = 0;
    s32 j;
    u16 v;
    switch (mUnk_817c) {
        case 46:
            for (j = 0; j < 213; j++) {
                while (k < 214) {
                    k = k + 1;
                    if (r != 0) {
                        if (func_0207a018(k) != 0 || func_02079fbc(k) != 0) {
                            r = r - 1;
                        }
                        mUnk_7fca[j] = k;
                        mUnk_81a2 = mUnk_81a2 + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
        case 47:
            for (j = 0; j < 213; j++) {
                while (k <= 214) {
                    v = func_0207a8c0(a, k);
                    k = k + 1;
                    if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                        mUnk_7fca[j] = v;
                        mUnk_81a2 = mUnk_81a2 + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
    }
}

u16 UnkStruct_0207e554::func_0207a8c0(Unk0207e554F *a, u16 b) {
    switch (mUnk_817c) {
        case 49:
            return a[b].mUnk_06;
        case 50:
            return a[b].mUnk_04;
        case 51:
            return a[b].mUnk_02;
        case 52:
            return a[b].mUnk_00;
        case 48:
            return a[b].mUnk_08;
        case 1:
            return a[b].mUnk_0a;
        case 2:
            return a[b].mUnk_0c;
        case 3:
            return a[b].mUnk_0e;
        case 4:
            return a[b].mUnk_10;
        case 5:
            return a[b].mUnk_12;
        case 6:
            return a[b].mUnk_14;
        case 7:
            return a[b].mUnk_16;
        case 8:
            return a[b].mUnk_18;
        case 9:
            return a[b].mUnk_1a;
        case 0:
        default:
            return 0;
    }
}

void UnkStruct_0207e554::func_0207a9a0() {
    Unk020b4f84 u;
    FSFile f;
    void *n;
    Unk0207e554F *p;
    if (mUnk_8178 == 0) {
        return;
    }
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_8178 < 11) {
        func_020b45b8(&f, data_020eb188);
        n = func_020b20e8(func_0207a9a0_inline(&f, 1));
        func_020b44a0(&f, n, 0);
        DC_FlushRange(n, func_020b4554(&f));
        func_020b5148(&u, n, func_020b4554(&f));
        p = (Unk0207e554F *) func_020b4fb0(&u, data_020eb1a0);
    } else {
        func_020b45b8(&f, data_020eb1b0);
        n = func_020b20e8(func_0207a9a0_inline(&f, 1));
        func_020b44a0(&f, n, 0);
        DC_FlushRange(n, func_020b4554(&f));
        func_020b5148(&u, n, func_020b4554(&f));
        p = (Unk0207e554F *) func_020b4fb0(&u, data_020eb1c8);
    }
    MI_CpuFill8(mUnk_7fca, 0, 0x1ac);
    mUnk_81a0 = 0;
    mUnk_81a2 = 0;
    mUnk_81a4 = 0;
    switch (mUnk_8178) {
        case 1:
            func_0207a7f4(p);
            break;
        case 2:
            func_0207a788(p);
            break;
        case 8:
            func_0207a728(p);
            break;
        case 9:
            func_0207a6c8(p);
            break;
        case 3:
            func_0207a630();
            break;
        case 6:
            func_0207a524();
            break;
        case 7:
            func_0207a418();
            break;
        case 10:
            func_0207a3ac(p);
            break;
        case 12:
            func_0207a350();
            break;
        case 13:
            func_0207a2e4(p);
            break;
        case 15:
            func_0207a1a8();
            break;
        case 16:
            func_0207a148(p);
            break;
        case 17:
            func_0207a0e8(p);
            break;
    }
    func_020b20b0(n);
    if (func_02079dd8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void UnkStruct_0207e554::func_0207ab7c(s32 a) {
    if (mUnk_7150.mUnk_14 == 0 && a == 10) {
        mUnk_81a5 = 0;
    }
    if (func_02083c0c(&mUnk_7150, a) != 0) {
        mUnk_81ae = 1;
    }
    func_0207a9a0();
    func_0207acdc();
    func_02078c98(1);
}

void UnkStruct_0207e554::func_0207abcc(s32 a, s32 b, s32 c, s32 d, s32 e) {
    mUnk_8180 = 5;
    mUnk_8184 = a;
    mUnk_818c = b;
    if (d != 0) {
        mUnk_8178 = d;
        data_020f4724->mUnk_2d4 = d;
    }
    if (e != 0) {
        mUnk_817c = e;
        data_020f4724->mUnk_2d8 = e;
    }
    switch (c) {
        case 0:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            break;
        case 1:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(30);
            break;
        case 2:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            break;
        case 3:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(32);
            break;
        case 4:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(36);
            break;
    }
}

void UnkStruct_0207e554::func_0207ac7c(s32 a) {
    s32 b;
    s32 c;
    s32 i;
    if (a > 0) {
        b = mUnk_81a2;
        for (i = 0; i < a; i++) {
            c = mUnk_81a0 + 8;
            if (c > b) {
                break;
            }
            mUnk_81a0++;
            if (c == b) {
                break;
            }
            if (mUnk_7fca[c] == 0) {
                break;
            }
        }
    } else if (a < 0) {
        mUnk_81a0 = mUnk_81a0 + a;
        if (mUnk_81a0 < 0) {
            mUnk_81a0 = 0;
        }
    }
}
