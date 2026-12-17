#include "main/code_02070808.h"
#include "main/code_020701e4.h"
#include "main/code_0206facc.h"
#include "main/code_02006e80.h"
#include "main/code_02020470.h"
#include "main/code_020346f0.h"
#include "main/code_020b20e8.h"

#pragma thumb on

void func_02070808(Unk020f4724 *a, s32 b) {
    func_020627e0(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_02070814(Unk020f4724 *a, s32 b) {
    func_020628f8(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_02070820(Unk020f4724 *a, s32 b) {
    func_02062908(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_0207082c(Unk020f4724 *a, s32 b) {
    func_0206291c(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_02070838(Unk020f4724 *a) {
    if (a->mUnk_204 < 90) {
        a->mUnk_204 = a->mUnk_204 + 1;
    }
    func_02062958(OFFSET_PTR(Unk02062958, a, 0xb4), a->mUnk_204);
}

void func_0207085c(Unk020f4724 *a) {
    if (a->mUnk_204 > 0) {
        a->mUnk_204 = a->mUnk_204 - 1;
    }
    func_0206292c(OFFSET_PTR(Unk02063384, a, 0xb4));
}

void func_02070878(Unk020f4724 *a, s32 b) {
    func_02062940(OFFSET_PTR(Unk02063384, a, 0xb4), b);
}

void func_02070884(Unk020f4724 *a, s32 b) {
    a->mUnk_204 = b;
    func_02062958(OFFSET_PTR(Unk02062958, a, 0xb4), a->mUnk_204);
}

void func_0207089c(Unk020f4724 *a, s32 b, s32 c) {
    a->mUnk_204 = b;
    func_02062970(OFFSET_PTR(Unk02063384, a, 0xb4), b, c);
}

int func_020708b0(Unk020f4724 *a) {
    Unk020f4724B *b = a->mUnk_09c;
    if (b == 0) {
        return 0;
    }
    return b->vfunc_18();
}

// non-matching: regs: the slot load at +0xc and +0xe uses r1 (ldr r1, [r0, #0]; ldr r1, [r1, #36]; blx r1), not r3 (2
// words)
int func_020708cc(Unk020f4724 *a) {
    Unk020f4724B *b = a->mUnk_09c;
    if (b != 0 && b->vfunc_9() != -1) {
        return 1;
    }
    return 0;
}

int func_020708f0(Unk020f4724 *a) {
    if (a->mUnk_0a0 == 17 || a->mUnk_0a0 == 14 || a->mUnk_0a0 == 19) {
        return 1;
    }
    if (a->mUnk_0a4 == 17 || a->mUnk_0a4 == 14 || a->mUnk_0a4 == 19) {
        return 1;
    }
    return 0;
}

int func_02070920(Unk020f4724 *a) {
    if (a->mUnk_0a0 == a->mUnk_0a4) {
        if (func_020708f0(a)) {
            return 0;
        }
        if ((u32) a->mUnk_0a0 <= 2) {
            return 0;
        }
    }
    return 1;
}

void func_02070950(Unk020f4724 *a) {
    if (func_02070968(a)) {
        func_0207107c(a, 2);
    }
}

int func_02070968(Unk020f4724 *a) {
    s32 b = a->mUnk_0a0;
    if (a->mUnk_0a4 == b) {
        switch (b) {
            case 3:
            case 4:
            case 6:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 22:
            case 23:
            case 24:
            case 25:
                return 1;
        }
    }
    return 0;
}

void func_020709c4(Unk020f4724 *a, u8 b) {
    a->mUnk_2c8 = b;
    func_02070aac(a, 11, 128, 96, 0);
}

void func_020709e4(Unk020f4724 *a, s32 b, s32 c, s32 d, u8 e) {
    a->mUnk_2bc = c;
    a->mUnk_2b8 = d;
    a->mUnk_2cc = e;
    a->mUnk_2cd = 0;
    a->mUnk_2b0 = 128;
    a->mUnk_2b2 = 96;
    a->mUnk_2b4 = 24;
    a->mUnk_2b6 = -32;
    a->mUnk_2c9 = 0;
    a->mUnk_2ce = 0;
    switch (b) {
        case 3:
            func_0207107c(a, 14);
            break;
        case 4:
            func_0207107c(a, 17);
            break;
        case 5:
            func_0207107c(a, 19);
            break;
        case 6:
            func_0207107c(a, 18);
            break;
    }
}

void func_02070a8c(Unk020f4724 *a, s32 b, s32 c, s32 d, u8 e) {
    if (a->mUnk_0a0 != 3 && a->mUnk_0a0 != 20) {
        func_020709e4(a, b, c, d, e);
    }
}

void func_02070aac(Unk020f4724 *a, s32 b, s32 c, s32 d, u8 e) {
    if (a->mUnk_0a0 == 3) {
        return;
    }
    a->mUnk_2b0 = c;
    a->mUnk_2b2 = d;
    a->mUnk_2b4 = 24;
    a->mUnk_2b6 = -32;
    a->mUnk_2cc = 0;
    a->mUnk_2cd = e;
    a->mUnk_2c9 = 0;
    a->mUnk_2ce = 0;
    switch (b) {
        case 1:
            OFFSET_PTR(Unk020737c8C, a, 0x8c)->vfunc_2(29);
            func_020706f4(a);
            func_02070788(a);
            func_020707c8(a);
            func_0207107c(a, 3);
            break;
        case 2:
            func_0207107c(a, 4);
            break;
        case 8:
            if (a->mUnk_0a0 != 20) {
                func_0207107c(a, 20);
            }
            break;
        case 7:
            a->mUnk_09c->vfunc_10(15);
            break;
        case 9:
            a->mUnk_09c->vfunc_10(18);
            break;
        case 10:
            func_0207107c(a, 15);
            break;
        case 11:
            func_0207107c(a, 22);
            break;
        case 12:
            func_0207107c(a, 23);
            break;
        case 13:
            func_0207107c(a, 24);
            break;
        case 14:
            func_0207107c(a, 25);
            break;
        case 15:
            func_0207107c(a, 6);
            break;
        case 16:
            func_0207107c(a, 28);
            break;
        case 17:
            if (a->mUnk_0a0 == 2) {
                a->mUnk_09c->vfunc_10(29);
            } else {
                func_02070c74(a, a->mUnk_2ac);
                a->mUnk_2c9 = 29;
            }
            break;
    }
}

void func_02070bfc(Unk020f4724 *a) {
    if (a->mUnk_0a0 != 3) {
        a->mUnk_2b4 = 24;
        a->mUnk_2b6 = -32;
        a->mUnk_2cc = 0;
        a->mUnk_2cd = 0;
        a->mUnk_2c9 = 0;
        a->mUnk_2ce = 0;
        func_0207107c(a, 3);
    }
}

void func_02070c4c(Unk020f4724 *a, s32 b) {
    a->mUnk_2ac = b;
    a->mUnk_2c9 = 0;
    func_02070aac(a, 15, 128, 96, 0);
}

void func_02070c74(Unk020f4724 *a, s32 b) {
    a->mUnk_2ac = b;
    a->mUnk_2c9 = 0;
    func_0207107c(a, 2);
}

// non-matching: size: the three calls that construct a class object in place (case 5, 6 and 27) set no r1 before the bl
// (no `adds r1, r5, #0`); 8 bytes smaller
void func_02070c90(Unk020f4724 *a, s32 b, s32 *c) {
    Unk020f4724B *d;
    switch (b) {
        case 1:
            d = (Unk020f4724B *) func_020b2118(0x8e8);
            if (d != 0) {
                d = func_0208c954(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 2:
            if (data_020f18c8->vfunc_21(0)) {
                d = (Unk020f4724B *) func_020b2118(0x59b4);
                if (d != 0) {
                    d = func_0208ab64(d, c);
                }
                a->mUnk_09c = d;
            } else {
                d = (Unk020f4724B *) func_020b2118(0x59c0);
                if (d != 0) {
                    d = func_0208b514(d, c);
                }
                a->mUnk_09c = d;
            }
            break;
        case 3:
            d = (Unk020f4724B *) func_020b2118(0x4dc0);
            if (d != 0) {
                d = func_02089290(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 4:
            d = (Unk020f4724B *) func_020b2118(0x4d48);
            if (d != 0) {
                d = func_02088878(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 5:
            a->mUnk_09c = (Unk020f4724B *) new (func_020b2118(0x40a4)) UnkStruct_02087a38();
            break;
        case 6:
            a->mUnk_09c = (Unk020f4724B *) new (func_020b2118(0x3368)) UnkStruct_020878ac();
            break;
        case 7:
            d = (Unk020f4724B *) func_020b2118(0x5500);
            if (d != 0) {
                d = func_020868bc(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 10:
            d = (Unk020f4724B *) func_020b2118(0x81b4);
            if (d != 0) {
                d = func_0207eb30(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 13:
            d = (Unk020f4724B *) func_020b2118(0x60f0);
            if (d != 0) {
                d = func_020834ec(d, c, 13, 3);
            }
            a->mUnk_09c = d;
            break;
        case 14:
            d = (Unk020f4724B *) func_020b2118(0x5fe8);
            if (d != 0) {
                d = func_02081a48(d, c, 14);
            }
            a->mUnk_09c = d;
            break;
        case 15:
            d = (Unk020f4724B *) func_020b2118(0x60f0);
            if (d != 0) {
                d = func_020834ec(d, c, 15, 2);
            }
            a->mUnk_09c = d;
            break;
        case 16:
            d = (Unk020f4724B *) func_020b2118(0x60f0);
            if (d != 0) {
                d = func_020834ec(d, c, 16, 20);
            }
            a->mUnk_09c = d;
            break;
        case 17:
            d = (Unk020f4724B *) func_020b2118(0x5fe8);
            if (d != 0) {
                d = func_02081a48(d, c, 17);
            }
            a->mUnk_09c = d;
            break;
        case 18:
            d = (Unk020f4724B *) func_020b2118(0x5fd0);
            if (d != 0) {
                d = func_02080748(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 19:
            d = (Unk020f4724B *) func_020b2118(0x5ff4);
            if (d != 0) {
                d = func_0207fc68(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 20:
            d = (Unk020f4724B *) func_020b2118(0x3dc8);
            if (d != 0) {
                d = func_02077980(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 21:
            d = (Unk020f4724B *) func_020b2118(0x7d38);
            if (d != 0) {
                d = func_02084428(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 22:
            d = (Unk020f4724B *) func_020b2118(0x54f8);
            if (d != 0) {
                d = func_020862a8(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 23:
            d = (Unk020f4724B *) func_020b2118(0x54f8);
            if (d != 0) {
                d = func_02085d20(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 24:
            d = (Unk020f4724B *) func_020b2118(0x4814);
            if (d != 0) {
                d = func_020855f0(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 25:
            d = (Unk020f4724B *) func_020b2118(0x4814);
            if (d != 0) {
                d = func_02085324(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 27:
            a->mUnk_09c = (Unk020f4724B *) new (func_020b2118(0xa318)) UnkStruct_02074ad4();
            break;
        case 28:
            d = (Unk020f4724B *) func_020b2118(0x14a4);
            if (d != 0) {
                d = func_0207632c(d, c);
            }
            a->mUnk_09c = d;
            break;
        case 29:
            d = (Unk020f4724B *) func_020b2118(0x7650);
            if (d != 0) {
                d = func_02073b78(d, c);
            }
            a->mUnk_09c = d;
            break;
    }
    a->mUnk_0a0 = b;
    a->mUnk_2d0 = 0;
}

void func_02070fc4(Unk020f4724 *a, s32 b) {
    Unk020700dc c;
    if (a->mUnk_09c != 0) {
        a->mUnk_09c->vfunc_8(&c);
        if (a->mUnk_09c != 0) {
            a->mUnk_09c->vfunc_1();
        }
        a->mUnk_09c = 0;
        a->mUnk_2ca = c.mUnk_1e;
        a->mUnk_2cb = c.mUnk_1f;
        a->mUnk_2b4 = c.mUnk_08;
        a->mUnk_2b6 = c.mUnk_0a;
        a->mUnk_2ce = c.mUnk_22;
        a->mUnk_2c0 = c.mUnk_14;
        a->mUnk_2c4 = c.mUnk_18;
    }
    func_02070c90(a, b, &a->mUnk_2ac);
}

// non-matching: size: the call to func_02020470 comes first, then a call on the member at +0x3f90 (ldr r0, [pc]; adds
// r0, r4, r0); the other order is a call on the member at +0x4 (adds r0, r4, #4; bl), then func_02020470, with no call
// on +0x3f90; 4 bytes larger
UnkStruct_02071058::~UnkStruct_02071058() {
    func_02020470(this);
}

#pragma thumb off
