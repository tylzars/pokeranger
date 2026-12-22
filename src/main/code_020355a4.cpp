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
#include "main/code_02042d84.h"

#pragma thumb on

void UnkStruct_020346f0::func_020355a4() {
    s32 g;
    if (mUnk_714 == 0) {
        mUnk_710 = mUnk_710 + 1;
        s32 b = mUnk_4b8->mUnk_24->mUnk_0a;
        s32 c = (s16) mUnk_88;
        s32 d = ((mUnk_710 >> 2 & 1) != 0) ? (1) : (-1);
        g = b * d;
        mUnk_88 = g + c;
        s32 e = mUnk_3b0;
        s32 f = mUnk_3a8;
        mUnk_84 = f;
        mUnk_86 = e;
        if ((mUnk_710 - 2) % 16 == 0) {
            mUnk_714 = (u8) func_02044ab4(20);
        }
    } else {
        mUnk_714 = mUnk_714 - 1;
    }
}

void UnkStruct_020346f0::func_02035630() {
    int b = 0;
    switch (mUnk_4b8->mUnk_30->mUnk_25) {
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
    func_02041724(b);
}

void UnkStruct_020346f0::func_02035678() {
    int b = func_02044044();
    func_02041724(0);
    mUnk_636 = 0;
    mUnk_639 = 0;
    func_020441fc();
    func_02042e3c(1);
    mUnk_638 = 0;
    func_0203fe8c();
    s32 x = mUnk_682;
    if (x < 30) {
        mUnk_682 = 30;
    }
    if (func_02040dfc()) {
        func_02042184();
        if (mUnk_626 != 0) {
            mUnk_65d = 1;
        }
    }
    if (func_0203fdf4() != 0 && b >= 100) {
        int c = vfunc_4();
        if (c == 231 || c == 233 || c == 235) {
            mUnk_2f8->vfunc_51();
            func_0203fd6c(115);
        } else {
            mUnk_710 = 1;
            func_0203fd6c(94);
        }
    } else if (func_0203f354() == 0) {
        func_0203fd6c(2);
    }
}

void func_0203575c() {}
