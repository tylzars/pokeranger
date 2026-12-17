#include "main/code_02001650.h"
#include "main/code_02001af4.h"
#include "main/code_020aea9c.h"
#include "main/code_02001afc.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_02068fa4.h"
#include "code_020c8100.h"
#include "code_020c7d94.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

u32 func_02001af0(Unk02001af4 *a) {
    return a->mUnk_0a;
}

u16 func_02001aec(Unk02001af4 *a) {
    return a->mUnk_0c;
}

void func_02001ad4(Unk02001af4 *a) {
    a->mUnk_00 = 0;
    a->mUnk_01 = 0;
    a->mUnk_02 = 0;
    a->mUnk_04 = 0;
    a->mUnk_06 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0a = 0;
    a->mUnk_0c = 0;
    a->mUnk_10 = 0;
}

void func_02001ad0(void *a) {}

void func_02001ab8(Unk02001af4 *a) {
    u16 b[3];
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    func_02001a28(a, b);
}

void func_02001a28(Unk02001af4 *a, u16 *b) {
    if (a->mUnk_00 == 0) {
        a->mUnk_02 = b[0];
        a->mUnk_04 = b[1];
        a->mUnk_14.mUnk_00 = a->mUnk_02;
        a->mUnk_14.mUnk_04 = a->mUnk_04;
        u16 c = b[2];
        if (a->mUnk_01 != 0) {
            c = 0;
        }
        u16 d = c ^ a->mUnk_06;
        a->mUnk_08 = c & d;
        a->mUnk_0a = a->mUnk_06 & d;
        if (a->mUnk_06 != c) {
            a->mUnk_0c = c;
            a->mUnk_10 = data_020f1878->mUnk_a8;
        } else {
            a->mUnk_10--;
            if (a->mUnk_10 == 0) {
                a->mUnk_0c = c;
                a->mUnk_10 = data_020f1878->mUnk_ac;
            } else {
                a->mUnk_0c = 0;
            }
        }
        a->mUnk_06 = c;
    } else {
        a->mUnk_02 = a->mUnk_04 = 0;
        a->mUnk_14.mUnk_00 = a->mUnk_14.mUnk_04 = 0;
        a->mUnk_0a = a->mUnk_0c = 0;
        a->mUnk_08 = a->mUnk_0a;
        a->mUnk_06 = a->mUnk_08;
    }
}

int func_02001a04(Unk02001af4 *a) {
    u32 b = func_02001af4(a) & func_02001b18(a);
    if (b != 0) {
        return 1;
    }
    return 0;
}

UnkStruct_020f1878 *func_02001960(UnkStruct_020f1878 *a) {
    func_02001ad4(&a->mUnk_00);
    func_02001ad4(&a->mUnk_1c);
    func_02001ad4(&a->mUnk_38);
    func_02001ad4(&a->mUnk_54);
    func_020dab14((u8 *) &a->mUnk_70, 1, 28, (void (*)(void *)) func_02001ad4, func_02001ad0);
    func_020dab14((u8 *) &a->mUnk_8c, 1, 28, (void (*)(void *)) func_02001ad4, func_02001ad0);
    a->mUnk_a8 = 60;
    a->mUnk_ac = 6;
    a->mUnk_b0 = 0;
    a->mUnk_b1 = 0;
    a->mUnk_b8 = 0;
    a->mUnk_bc = 0;
    data_020f1878 = a;
    a->mUnk_b2[0] = 0;
    a->mUnk_b2[1] = 0;
    a->mUnk_b2[2] = 0;
    a->mUnk_bc = (Unk020aef18C *) func_020b20e8(4);
    return a;
}

UnkStruct_020f1878 *func_020018f4(UnkStruct_020f1878 *a) {
    data_020f1878 = 0;
    if (a->mUnk_b0 != 0) {
        func_0200188c(a, 0);
    }
    if (a->mUnk_bc != 0) {
        func_020b20b0(a->mUnk_bc);
    }
    func_020daa10((u8 *) &a->mUnk_8c, 1, 28, func_02001ad0);
    func_020daa10((u8 *) &a->mUnk_70, 1, 28, func_02001ad0);
    func_02001ad0(&a->mUnk_54);
    func_02001ad0(&a->mUnk_38);
    func_02001ad0(&a->mUnk_1c);
    func_02001ad0(a);
    return a;
}

void func_0200188c(UnkStruct_020f1878 *a, s32 b) {
    u16 c[3];
    a->mUnk_b0 = b;
    func_020d93b4(c, 6);
    a->mUnk_b2[0] = c[0];
    a->mUnk_b2[1] = c[1];
    a->mUnk_b2[2] = c[2];
    if (b != 0) {
        if (a->mUnk_b8 == 0) {
            Unk020aef18C *d = a->mUnk_bc;
            if (d != 0) {
                d = func_020aed98(d);
            }
            a->mUnk_b8 = d;
        }
    } else {
        if (a->mUnk_b8 != 0) {
            func_020aed28(a->mUnk_b8);
            a->mUnk_b8 = 0;
        }
    }
}

void func_02001870(UnkStruct_020f1878 *a, s32 b) {
    if (a->mUnk_b0 != 0) {
        func_020aecb4(a->mUnk_b8, b);
    }
}

s32 func_02001850(UnkStruct_020f1878 *a) {
    if (a->mUnk_b0 != 0) {
        return func_020aec90(a->mUnk_b8);
    }
    return 1;
}

void func_0200182c(UnkStruct_020f1878 *a) {
    if (a->mUnk_b0 != 0) {
        if (a->mUnk_b1 == 0) {
            func_020aecc0(a->mUnk_b8);
        }
    }
}

void func_02001724(UnkStruct_020f1878 *a, u32 b, u16 *c, u16 *d) {
    if (b & 1) {
        u16 e[3];
        func_020d93b4(e, 6);
        e[2] |= d[2] & ~0x4000;
        if ((d[2] & 0x4000) != 0) {
            e[0] = d[0];
            e[1] = d[1];
            e[2] |= 0x4000;
        }
        func_02001a28(&a->mUnk_00, e);
    }
    if (b & 0x10) {
        func_02001a28(&a->mUnk_38, c);
    }
    if (a->mUnk_b0 != 0) {
        if (b & 4) {
            func_02001a28(&a->mUnk_70[0], a->mUnk_b2);
            func_02001a28(&a->mUnk_8c, a->mUnk_b2);
        }
        if (b & 2) {
            func_02001a28(&a->mUnk_1c, a->mUnk_b2);
        }
        if (b & 8) {
            func_02001a28(&a->mUnk_54, a->mUnk_b2);
        }
    } else {
        if (b & 4) {
            func_02001a28(&a->mUnk_70[0], d);
            func_02001a28(&a->mUnk_8c, d);
        }
        if (b & 2) {
            func_02001a28(&a->mUnk_1c, c);
        }
        if (b & 8) {
            func_02001a28(&a->mUnk_54, c);
        }
    }
}

u32 func_02001708(u8 *a) {
    u32 b = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        ((u8 *) &b)[i] = (a + i)[2];
    }
    return b;
}

void func_020016e0(u32 a, u32 *b, u32 *c) {
    *b = a % 10000;
    *c = a / 10000 % 10000;
}

// non-matching: size, frame: 8 bytes smaller; sp adjustment is 32 instead of 40; the two values stored at [sp,#0] and
// [sp,#12] stay in r5 here, and the stack array and the pair at [sp,#16] sit at [sp,#0] and [sp,#8]
u32 func_02001650() {
    u32 b;
    u8 a[6];
    u32 c;
    Unk020b2bfc d;
    u32 e[3];
    u32 i;
    u32 n;
    OS_GetMacAddress(a);
    b = func_02001708(a);
    c = b;
    if (func_020cf2f4(e) != 0) {
        MI_CpuFill8(e, 0, 12);
    }
    c ^= ((e[2] & 0x3f) << 1) | (((e[0] & 0x1f) << 12) | ((e[1] & 0x3f) << 7));
    n = (OS_GetTickLo() & 0x1f) + 2;
    d.mUnk_00 = c | 1;
    d.mUnk_04 = d.mUnk_00;
    for (i = 0; i < n; i++) {
        func_020b2bfc(&d);
    }
    d.mUnk_04 *= 0x5d588b65;
    u32 f = d.mUnk_04;
    d.mUnk_04 = f * 0x5d588b65;
    return (f & 0xffff0000) | (d.mUnk_04 >> 16);
}

#pragma thumb off
