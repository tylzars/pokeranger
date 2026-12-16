#include "main/code_020355a4.h"
#include "main/code_02040018.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"
#include "main/code_02041724.h"
#include "main/code_020441fc.h"
#include "main/code_0203fe8c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02035760.h"
#include "main/code_02040000.h"
#include "main/code_0203f000.h"
#include "main/code_02042000.h"

#pragma thumb on

// non-matching: regs: the add after the mul is adds r1, r3, r0 against adds r1, r0, r3
void func_020355a4(UnkStruct_020346f0 *a) {
    if (a->mUnk_714 == 0) {
        a->mUnk_710 = a->mUnk_710 + 1;
        s32 b = a->mUnk_4b8->mUnk_24->mUnk_0a;
        s32 c = (s16) a->mUnk_88;
        s32 d = ((a->mUnk_710 >> 2) & 1) != 0 ? 1 : -1;
        a->mUnk_88 = b * d + c;
        s32 e = a->mUnk_3b0;
        s32 f = a->mUnk_3a8;
        a->mUnk_84 = f;
        a->mUnk_86 = e;
        if ((a->mUnk_710 - 2) % 16 == 0) {
            a->mUnk_714 = (u8) func_02044ab4(20);
        }
    } else {
        a->mUnk_714 = a->mUnk_714 - 1;
    }
}

void func_02035630(UnkStruct_020346f0 *a) {
    int b = 0;
    switch (a->mUnk_4b8->mUnk_30->mUnk_25) {
        case 1:
            b = 1;
            break;
        case 2:
            b = 3;
            break;
        case 3:
            b = 5;
            break;
        case 4:
            b = 12;
            break;
        case 5:
            b = 13;
            break;
    }
    func_02041724(a, b);
}

void func_02035678(UnkStruct_020346f0 *a) {
    int b = func_02044044(a);
    func_02041724(a, 0);
    a->mUnk_636 = 0;
    a->mUnk_639 = 0;
    func_020441fc(a);
    func_02042e3c(a, 1);
    a->mUnk_638 = 0;
    func_0203fe8c(a);
    s32 x = a->mUnk_682;
    if (x < 30) {
        a->mUnk_682 = 30;
    }
    if (func_02040dfc(a)) {
        func_02042184(a);
        if (a->mUnk_626 != 0) {
            a->mUnk_65d = 1;
        }
    }
    if (func_0203fdf4(a) != 0 && b >= 100) {
        int c = a->vfunc_4();
        if (c == 231 || c == 233 || c == 235) {
            a->mUnk_2f8->vfunc_51();
            func_0203fd6c(a, 115);
        } else {
            a->mUnk_710 = 1;
            func_0203fd6c(a, 94);
        }
    } else if (func_0203f354(a) == 0) {
        func_0203fd6c(a, 2);
    }
}

void func_0203575c() {}
