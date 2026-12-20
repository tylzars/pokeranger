#include "main/code_020b27dc.h"
#include "main/code_020b11c4.h"
#include "registers.h"
#include "code_020cd5c8.h"
#include "code_020cd824.h"
#include "code_020cd8d0.h"
#include "fixed_vector_math.h"
#include "main/code_02001418.h"
#include "code_020cd50c.h"

#pragma thumb on

#pragma optimization_level 0
// non-matching: size: the cmp r0, #0 and beq.n to the next instruction after each TP_CheckError call (at +0x8a and
// +0xb0) are missing; 8 bytes smaller, pool words move by 8
Unk020f1874B *func_020b2aec(Unk020f1874B *a, u32 b, ...) {
    TPCalibrateParam c;
    s32 i;
    a->mUnk_00 = 0x80;
    a->mUnk_02 = 0x60;
    a->mUnk_04 = b;
    a->mUnk_05 = 0;
    a->mUnk_06 = 0;
    for (i = 0; i < 4; i++) {
        a->mUnk_08[i].mTouch = 0;
        a->mUnk_08[i].mValidity = 3;
    }
    TP_Init();
    if (TP_GetUserInfo(&c) == 0) {
        TP_CalcCalibrateParam(&c, 0x2d6, 0x393, 0x20, 0x20, 0xcfa, 0xc0c, 0xe0, 0xa0);
        TP_SetCalibrateParam(&c);
    } else {
        TP_SetCalibrateParam(&c);
    }
    func_020cd50c(6, 0x14);
    TP_WaitBusy(8);
    if (TP_CheckError(8) != 0) {
    }
    TP_RequestAutoSamplingStartAsync(0, (u16) b, a->mUnk_08, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2) != 0) {
    }
    return a;
}

// non-matching: size: the last case of each switch lacks the b.n to the next instruction (at +0xea and +0x15a); 4 bytes
// smaller, later offsets move by 2 and 4
void func_020b2964(Unk020f1874B *a) {
    s32 c1 = 0;
    s32 c2 = 0;
    s32 s1 = 0;
    s32 s2 = 0;
    u8 f;
    TPData d;
    s32 l;
    s32 i;
    s32 j;
    a->mUnk_05 = 0;
    f = 0;
    l = TP_GetLatestIndexInAuto();
    for (i = 0; i < a->mUnk_04; i++) {
        j = l - i;
        if (j < 0) {
            j += 5;
        }
        TP_GetCalibratedPoint(&d, &a->mUnk_08[j]);
        if (d.mTouch != 0) {
            if ((d.mValidity & 1) == 0) {
                s1 += ((u16 *) &d)[0];
                c1++;
            }
            if ((d.mValidity & 2) == 0) {
                s2 += ((u16 *) &d)[1];
                c2++;
            }
        }
    }
    switch (c1) {
        case 0:
            a->mUnk_05 = 1;
            break;
        case 1:
            a->mUnk_00 = s1;
            break;
        case 2:
            a->mUnk_00 = s1 >> 1;
            break;
        case 3:
            func_020b11e8(s1, c1);
            f = 1;
            break;
        case 4:
            a->mUnk_00 = s1 >> 2;
            break;
    }
    switch (c2) {
        case 0:
            a->mUnk_05 |= 2;
            break;
        case 1:
            a->mUnk_02 = s2;
            break;
        case 2:
            a->mUnk_02 = s2 >> 1;
            break;
        case 3:
            if (f != 0) {
                a->mUnk_00 = func_020b11c4();
                f = 0;
            }
            a->mUnk_02 = FX_DivS32(s2, c2);
            break;
        case 4:
            a->mUnk_02 = s2 >> 2;
            break;
    }
    if ((a->mUnk_05 & 3) != 0) {
        a->mUnk_06 = 0;
    } else {
        a->mUnk_06 = 1;
    }
    if (f != 0) {
        a->mUnk_00 = func_020b11c4();
    }
}

s32 func_020b2950(Unk020f1874B *a) {
    if (a->mUnk_06 != 0) {
        return 1;
    }
    return 0;
}

u16 func_020b2948(Unk020f1874B *a) {
    return a->mUnk_00;
}

u16 func_020b2940(Unk020f1874B *a) {
    return a->mUnk_02;
}

void func_020b2914(Unk020b27dc *a) {
    a->mUnk_04 = ((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff;
}

// non-matching: regs: the two stores at +0x6 and +0xa are swapped (the vtable word to [r4] comes first, then r4 to
// [r0])
UnkStruct_020b28d8::UnkStruct_020b28d8() {
    data_020f1874 = this;
    mUnk_04 = 6;
    mUnk_08 = 0x3c;
    mUnk_0c = 0;
    mUnk_10 = 0;
    mUnk_12 = 0;
    mUnk_14 = 0;
    func_020b2aec(&mUnk_18, 4);
}

// non-matching: order: the adds r0, r4, #0 at +0x18 and +0x3e comes after the ldrh/orrs/eors/ands sequence that
// builds r1 or r2; here it comes first and that sequence follows it
void UnkStruct_020b28d8::func_v0() {
    func_020b2964(&mUnk_18);
    if (func_020b2950(&mUnk_18) != 0) {
        func_020b2800((u16) (((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff) |
                      0x4000);
    } else {
        func_020b2800(((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff);
    }
    func_020b2964(&mUnk_18);
}

void UnkStruct_020b28d8::func_020b2800(u16 b) {
    u16 x;
    x = b ^ mUnk_16;
    mUnk_10 = b & x;
    mUnk_12 = mUnk_16 & x;
    if (mUnk_16 != b) {
        mUnk_14 = b;
        mUnk_0c = mUnk_08;
    } else {
        mUnk_0c--;
        if (mUnk_0c == 0) {
            mUnk_14 = b;
            mUnk_0c = mUnk_04;
        } else {
            mUnk_14 = 0;
        }
    }
    mUnk_16 = b;
}

u16 func_020b27f8(Unk020b27dc *a) {
    return a->mUnk_04;
}

u16 func_020b27dc(Unk020b27dc *a, u16 b, ...) {
    return b & a->mUnk_04;
}
