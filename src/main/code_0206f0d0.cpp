#include "main/code_0206f0d0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206f9dc.h"
#include "main/code_020878ac.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020b4f84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020dac8c.h"
#include "fixed_vector_math.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline u32 func_0206f130_inline(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

static inline s32 func_0206f130_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk0206f484 *func_0206f460(Unk0206f484 *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    func_0206f4b0(a, &data_020f4718->mUnk_08);
    func_0206f428(a);
    return a;
}

void func_0206f428(Unk0206f484 *a) {
    u32 i;
    a->mUnk_0c = 0;
    a->mUnk_0e = 0;
    a->mUnk_10 = 0;
    a->mUnk_12 = 0;
    a->mUnk_14 = 0;
    for (i = 0; i < 4; i++) {
        a->mUnk_15[i] = 30;
        a->mUnk_19[i] = 0;
        a->mUnk_1d[i] = 0;
    }
    a->mUnk_21 = 0;
    a->mUnk_22 = 0;
    a->mUnk_23 = 0;
    a->mUnk_24 = 0;
}

// non-matching: size: the muls at +6 has r0 as destination and no adds r0, r1, #0 follows it; 4 bytes smaller, with no
// nop before the pool word
u8 func_0206f3fc(s32 a, s32 b, s32 c) {
    s32 t;
    b = (b - c) * a;
    t = b / 0x1000 + c;
    if (t > 31) {
        t = 31;
    } else if (t < 0) {
        t = 0;
    }
    return t;
}

s32 func_0206f1c8(Unk0206f484 *a) {
    u8 *p;
    s32 r;
    if (a->mUnk_00 != 0 && (a->mUnk_14 & 5) == 0) {
        if ((a->mUnk_14 & 0x20) != 0) {
            a->mUnk_23 = a->mUnk_23 + 1;
            if (a->mUnk_23 <= a->mUnk_21) {
                r = FX_DivS32(a->mUnk_23 << 12, a->mUnk_21);
                a->mUnk_15[0] = func_0206f3fc(r, a->mUnk_19[0], a->mUnk_1d[0]);
                a->mUnk_15[1] = func_0206f3fc(r, a->mUnk_19[1], a->mUnk_1d[1]);
                a->mUnk_15[2] = func_0206f3fc(r, a->mUnk_19[2], a->mUnk_1d[2]);
            } else {
                a->mUnk_14 &= ~0x20;
            }
        }
        if ((a->mUnk_14 & 0x40) != 0) {
            a->mUnk_24 = a->mUnk_24 + 1;
            if (a->mUnk_24 <= a->mUnk_22) {
                r = FX_DivS32(a->mUnk_24 << 12, a->mUnk_22);
                a->mUnk_15[3] = func_0206f3fc(r, a->mUnk_19[3], a->mUnk_1d[3]);
            } else {
                a->mUnk_14 &= ~0x40;
            }
        }
        for (;;) {
            if (a->mUnk_0e != 0) {
                a->mUnk_0e = a->mUnk_0e - 1;
                break;
            }
            p = a->mUnk_00 + a->mUnk_0c * 4;
            switch (p[0]) {
                case 1:
                    a->mUnk_0e = p[1];
                    break;
                case 2:
                    a->mUnk_15[0] = p[1];
                    a->mUnk_15[1] = p[2];
                    a->mUnk_15[2] = p[3];
                    break;
                case 3:
                    a->mUnk_15[3] = p[1];
                    break;
                case 4:
                    a->mUnk_12 = a->mUnk_0c;
                    break;
                case 5:
                    if ((a->mUnk_14 & 0x10) != 0) {
                        if (a->mUnk_10 == 1) {
                            a->mUnk_14 &= ~0x10;
                            a->mUnk_10 = 0;
                            break;
                        }
                        if (a->mUnk_10 != 0) {
                            a->mUnk_10 = a->mUnk_10 - 1;
                        }
                        a->mUnk_0c = a->mUnk_12;
                    } else {
                        a->mUnk_14 |= 0x10;
                        a->mUnk_10 = p[1];
                        a->mUnk_0c = a->mUnk_12;
                    }
                    break;
                case 6:
                    a->mUnk_0c = p[1];
                    a->mUnk_14 |= 8;
                    break;
                case 7:
                    if ((a->mUnk_14 & 2) != 0) {
                        a->mUnk_0c = 0;
                        a->mUnk_14 |= 8;
                    } else {
                        a->mUnk_14 |= 4;
                        func_0206f484(a, &data_020f4718->mUnk_04);
                        func_0206f4b0(a, &data_020f4718->mUnk_08);
                        a->mUnk_00 = 0;
                        return 0;
                    }
                    break;
                case 8:
                    a->mUnk_1d[0] = a->mUnk_15[0];
                    a->mUnk_1d[1] = a->mUnk_15[1];
                    a->mUnk_1d[2] = a->mUnk_15[2];
                    a->mUnk_19[0] = p[1];
                    a->mUnk_19[1] = p[2];
                    a->mUnk_19[2] = p[3];
                    break;
                case 9:
                    a->mUnk_1d[3] = a->mUnk_15[0];
                    a->mUnk_19[3] = p[1];
                    break;
                case 10:
                    a->mUnk_21 = p[1];
                    a->mUnk_23 = 0;
                    a->mUnk_14 |= 0x20;
                    break;
                case 11:
                    a->mUnk_22 = p[1];
                    a->mUnk_24 = 0;
                    a->mUnk_14 |= 0x40;
                    break;
                case 12:
                    func_0206f9dc((void *) data_020f4720, p[1]);
                    break;
            }
            if ((a->mUnk_14 & 4) != 0) {
                break;
            }
            if ((a->mUnk_14 & 8) != 0) {
                a->mUnk_14 &= ~8;
            } else {
                a->mUnk_0c = a->mUnk_0c + 1;
            }
        }
    }
    return 1;
}

Unk02048accJ::Unk02048accJ() {
    FSFile f;
    Unk020b4f84 *p;
    mUnk_04.mUnk_00 = 0;
    mUnk_08.mUnk_00 = 0;
    mUnk_10 = 0;
    data_020f4718 = this;
    func_020b46d8(&f, data_020e84a4);
    mUnk_10 = func_020b20e8(func_0206f130_inline(&f, 1));
    func_020b44a0(&f, mUnk_10, 0);
    p = (Unk020b4f84 *) func_020b2118(60);
    if (p != 0) {
        u32 s = func_020b4554(&f);
        void *t = mUnk_10;
        func_020b5124(p);
        func_020b5148(p, t, s);
    }
    mUnk_0c = p;
    mUnk_00 = (Unk0206f484 *) __cxa_vec_new(48, 40, 0, (void (*)(void *)) func_0206f460, 0);
    if (func_0206f130_inline2(&f)) {
        FS_CloseFile(&f);
    }
}

Unk02048accJ::~Unk02048accJ() {
    func_020b20b0(mUnk_00);
    if (mUnk_0c != 0) {
        func_020b20cc(mUnk_0c);
    }
    func_020b20b0(mUnk_10);
    data_020f4718 = 0;
}

Unk0206f484 *func_0206f0d0(Unk0206f0a8 *a, s32 b) {
    Unk0206f484 *p = a->mUnk_08.mUnk_00;
    if (p != 0) {
        p->mUnk_00 = func_020b4f84(a->mUnk_0c, b);
        func_0206f428(p);
        func_0206f484(p, &a->mUnk_08);
        func_0206f4b0(p, &a->mUnk_04);
        return p;
    }
    return 0;
}
