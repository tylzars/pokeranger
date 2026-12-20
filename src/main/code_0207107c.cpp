#include "main/code_0207107c.h"
#include "main/code_02062970.h"
#include "main/code_0208cca4.h"
#include "main/code_02070808.h"
#include "main/code_0200140c.h"
#include "main/code_02019288.h"
#include "main/code_02018fcc.h"
#include "main/code_02020470.h"
#include "main/code_020201f0.h"
#include "main/code_0207208c.h"
#include "main/code_02006e80.h"
#include "main/code_0202025c.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "main/code_020701e4.h"
#include "main/code_02065d68.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_020b7ac8.h"
#include "main/code_020717f8.h"
#include "main/code_02096248.h"
#include "registers.h"
#include "main/code_0202ad04.h"
#include "main/code_0206facc.h"
#include "main/code_020b2690.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_0208ddd4.h"
#include "main/code_02097f74.h"
#include "main/code_02063534.h"
#include "main/code_0202c370.h"
#include "main/code_02000b88.h"

#pragma thumb on

void func_0207107c(Unk020f4724 *a, s32 b) {
    if (a->mUnk_09c != 0) {
        a->mUnk_09c->vfunc_4();
    }
    if (b == 1 || b == 2) {
        if (func_020193c8(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], 12) == 0) {
            a->mUnk_0a4 = 1;
        } else {
            a->mUnk_0a4 = 2;
        }
    } else {
        a->mUnk_0a4 = b;
    }
    a->mUnk_2d0 = 1;
}

void func_020710ec(Unk020f4724 *a) {
    if (a->mUnk_09c != 0) {
        a->mUnk_09c->vfunc_3();
    }
}

void func_02071104(Unk020f4724 *a) {
    volatile u32 c;
    u32 b;
    u32 d;
    func_020629d0(OFFSET_PTR(Unk02063384, a, 0xb4));
    OFFSET_PTR(Unk020f4724C, a, 0x208)->vfunc_2();
    b = (u32) OFFSET_PTR(u8, a, 4);
    c = func_0200140c((u32 *) data_020f1864, &b);
    if (a->mUnk_09c != 0) {
        s32 e = a->mUnk_09c->vfunc_2();
        if (e != a->mUnk_0a0) {
            a->mUnk_0a4 = e;
            a->mUnk_2d0 = 1;
        }
    }
    if (a->mUnk_2d0 != 0) {
        if (a->mUnk_09c != 0) {
            if (a->mUnk_09c->vfunc_5() != 0) {
                func_02070fc4(a, a->mUnk_0a4);
            }
        } else {
            func_02070fc4(a, a->mUnk_0a4);
        }
    }
    d = c;
    func_0200140c((u32 *) data_020f1864, &d);
}

Unk020f4724 *func_020711a0(Unk020f4724 *a) {
    *(void **) a = data_020e89d4;
    if (a->mUnk_0a8 != 0) {
        if (a->mUnk_0a8 != 0) {
            a->mUnk_0a8->vfunc_04();
        }
        a->mUnk_0a8 = 0;
    }
    if (a->mUnk_09c != 0) {
        if (a->mUnk_09c != 0) {
            a->mUnk_09c->vfunc_1();
        }
        a->mUnk_09c = 0;
    }
    OFFSET_PTR(UnkStruct_0208d038, a, 0x208)->UnkStruct_0208d038::~UnkStruct_0208d038();
    func_020636ac(OFFSET_PTR(Unk02063384, a, 0xb4));
    OFFSET_PTR(UnkStruct_020b7ac8, a, 0x8c)->UnkStruct_020b7ac8::~UnkStruct_020b7ac8();
    *(void **) OFFSET_PTR(void, a, 0x3c) = data_020e64dc;
    data_020f3988 = 0;
    *(void **) OFFSET_PTR(void, a, 0x3c) = data_020e6500;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e7e2c;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e3fa8;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e401c;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e4094;
    OFFSET_PTR(Unk02063384, a, 4)->mUnk_10 = data_020e40f8;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e4134;
    OFFSET_PTR(Unk02063384, a, 4)->vfunc_20();
    func_020b20cc(OFFSET_PTR(Unk02063384, a, 4)->mUnk_034);
    func_02020470(a);
    func_020b20cc(a);
    return a;
}

Unk020f4724 *func_02071268(Unk020f4724 *a) {
    *(void **) a = data_020e89d4;
    if (a->mUnk_0a8 != 0) {
        if (a->mUnk_0a8 != 0) {
            a->mUnk_0a8->vfunc_04();
        }
        a->mUnk_0a8 = 0;
    }
    if (a->mUnk_09c != 0) {
        if (a->mUnk_09c != 0) {
            a->mUnk_09c->vfunc_1();
        }
        a->mUnk_09c = 0;
    }
    OFFSET_PTR(UnkStruct_0208d038, a, 0x208)->UnkStruct_0208d038::~UnkStruct_0208d038();
    func_020636ac(OFFSET_PTR(Unk02063384, a, 0xb4));
    OFFSET_PTR(UnkStruct_020b7ac8, a, 0x8c)->UnkStruct_020b7ac8::~UnkStruct_020b7ac8();
    *(void **) OFFSET_PTR(void, a, 0x3c) = data_020e64dc;
    data_020f3988 = 0;
    *(void **) OFFSET_PTR(void, a, 0x3c) = data_020e6500;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e7e2c;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e3fa8;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e401c;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e4094;
    OFFSET_PTR(Unk02063384, a, 4)->mUnk_10 = data_020e40f8;
    *(void **) OFFSET_PTR(void, a, 4) = data_020e4134;
    OFFSET_PTR(Unk02063384, a, 4)->vfunc_20();
    func_020b20cc(OFFSET_PTR(Unk02063384, a, 4)->mUnk_034);
    func_02020470(a);
    return a;
}

inline UnkStruct_0208ddd4::UnkStruct_0208ddd4() : Unk020295fc(0x60) {
    *(void **) this = data_020e9024;
    mUnk_54 = 0;
    mUnk_58 = 0x6400;
    mUnk_4c = func_020b20e8(0x6400);
}

// non-matching: size: a cmp r0, #0 / beq.n precedes each of the two constructor calls (the members at +0x3c and +0x8c);
// a movs r1, #0 precedes the call at +0x8c (r1 is not set there); 16 bytes larger
Unk020f4724 *func_0207132c(Unk020f4724 *a) {
    Unk02063384 *b;
    void *c;
    void *d;
    volatile u32 f;
    u32 e;
    u32 g;
    func_02020474(a);
    *(void **) a = data_020e89d4;
    b = OFFSET_PTR(Unk02063384, a, 4);
    c = func_020b20e8(0x22500);
    b->mUnk_034 = c;
    d = b->mUnk_034;
    func_020b2760(b, (u32) d, 0x22500);
    *(void **) b = data_020e401c;
    b->mUnk_020 = 4;
    b->mUnk_021 = 0;
    b->mUnk_022 = 1;
    b->mUnk_023 = 0;
    *(void **) b = data_020e3fa8;
    func_020b2624(&b->mUnk_024, (u32 *) d, 0x22500);
    b->mUnk_02c = d;
    b->mUnk_030 = 0x22500;
    *(void **) b = data_020e7e2c;
    new (OFFSET_PTR(UnkStruct_0202b57c, a, 0x3c)) UnkStruct_0202b57c();
    new (OFFSET_PTR(UnkStruct_020b7ac8, a, 0x8c)) UnkStruct_020b7ac8();
    a->mUnk_09c = 0;
    a->mUnk_0a0 = 0;
    a->mUnk_0a4 = 0;
    a->mUnk_0a8 = 0;
    a->mUnk_0ac = 0;
    a->mUnk_0b0 = 0;
    func_0206371c(OFFSET_PTR(Unk02063384, a, 0xb4));
    a->mUnk_204 = 0;
    func_0208d0f8(OFFSET_PTR(UnkStruct_0208d038, a, 0x208));
    a->mUnk_2d0 = 0;
    a->mUnk_2d4 = 1;
    a->mUnk_2d8 = 46;
    a->mUnk_2dc = 0;
    a->mUnk_2dd = 0;
    data_020f4724 = a;
    func_020706f4(a);
    func_02065f48(data_020f458c, 1);
    func_02065d68(data_020f458c, 16, 8, 7, 127);
    func_02063534(OFFSET_PTR(Unk02063384, a, 0xb4));
    func_0208ce24(OFFSET_PTR(UnkStruct_0208d038, a, 0x208));
    func_02070750(a);
    func_0208ccec(OFFSET_PTR(Unk0208ccecB, a, 0x2ac));
    a->mUnk_2cb = 1;
    e = (u32) b;
    f = func_0200140c((u32 *) data_020f1864, &e);
    if (a->mUnk_0a8 == 0) {
        a->mUnk_0a8 = new UnkStruct_0208ddd4();
    }
    g = f;
    func_0200140c((u32 *) data_020f1864, &g);
    reg_GXS_DB_DISPCNT |= 0x10000;
    return a;
}

void func_020714f8(UnkStruct_020737c8 *a, s32 b) {
    a->mUnk_7648 = b;
    a->mUnk_764a = 0;
    a->mUnk_7644 = -1;
    if (a->mUnk_7648 == 0) {
        func_020732fc(a);
    } else {
        func_020732d8(a);
    }
}

s32 func_0207152c(UnkStruct_020737c8 *a, u16 b, u16 c) {
    switch (a->mUnk_764a) {
        case 0:
            func_02072650(a, func_02097f74(data_020f474c, 18, a->mUnk_75ec[a->mUnk_764b].mUnk_04));
            func_020729b8(a, func_02097f74(data_020f474c, 18, a->mUnk_75ec[a->mUnk_764b].mUnk_02));
            func_020731a0(a, a->mUnk_75ec[a->mUnk_764b].mUnk_01);
            func_02072bb8(a);
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x400;
            func_020202dc(a, 10);
            func_02020294(a, 10);
            a->mUnk_764a = 1;
            break;
        case 1:
            if (func_02020278(a) != 0) {
                if (func_0202025c(a) != 0) {
                    a->mUnk_764a = 2;
                }
            }
            break;
        case 2:
            if (func_0207211c(a, b, c) != 0) {
                func_0208df44(a->mUnk_75a0, 0, 2, 1, 0, 0);
                OFFSET_PTR(Unk020737c8C, a, 0x50)->vfunc_2(37);
                a->mUnk_764a = 5;
            } else {
                s32 d = func_0207208c(a, b, c);
                if (d == 1) {
                    if (a->mUnk_764c != 0) {
                        a->mUnk_764c--;
                        if (a->mUnk_764d != 0) {
                            a->mUnk_764d--;
                        }
                        a->mUnk_764b = a->mUnk_75f0[a->mUnk_764c];
                        a->mUnk_764a = 3;
                        func_0208df44(a->mUnk_75a4[d], 0, 2, 1, 0, 0);
                        OFFSET_PTR(Unk020737c8C, a, 0x50)->vfunc_2(29);
                    }
                } else if (d == 0) {
                    if (a->mUnk_764c < a->mUnk_7640 - 1) {
                        a->mUnk_764c++;
                        if (a->mUnk_764d < a->mUnk_7640 - 5) {
                            a->mUnk_764d++;
                        }
                        a->mUnk_764b = a->mUnk_75f0[a->mUnk_764c];
                        a->mUnk_764a = 3;
                        func_0208df44(a->mUnk_75a4[d], 0, 2, 1, 0, 0);
                        OFFSET_PTR(Unk020737c8C, a, 0x50)->vfunc_2(29);
                    }
                }
            }
            break;
        case 3:
            if (a->mUnk_75a4[0]->mUnk_64 == 0) {
                if (a->mUnk_75a4[1]->mUnk_64 == 0) {
                    func_02020214(a, 10);
                    func_020201f0(a, 10);
                    a->mUnk_764a = 4;
                }
            }
            break;
        case 4:
            if (func_02020278(a) != 0) {
                if (func_0202025c(a) != 0) {
                    func_02019124(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], a->mUnk_764b);
                    func_02072b10(a);
                    func_020714f8(a, a->mUnk_75ec[a->mUnk_764b].mUnk_00);
                }
            }
            break;
        case 5:
            if (a->mUnk_75a0->mUnk_64 == 0) {
                func_02020214(a, 10);
                func_020201f0(a, 10);
                a->mUnk_764a = 6;
            }
            break;
        case 6:
            if (func_02020278(a) != 0) {
                if (func_0202025c(a) != 0) {
                    func_02072b10(a);
                    func_020714f8(a, 0);
                }
            }
            break;
    }
    return 29;
}

#pragma thumb off
