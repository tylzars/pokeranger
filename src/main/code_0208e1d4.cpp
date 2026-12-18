#include "main/code_0208e160.h"
#include "main/code_0208f8c8.h"
#include "main/code_0207107c.h"
#include "main/code_0207dae0.h"
#include "main/code_0208cca4.h"
#include "main/code_02074ad4.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a140.h"
#include "main/code_0202a088.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208fde8.h"
#include "main/code_0208fdcc.h"
#include "main/code_020b20b0.h"

#pragma thumb on

void func_0208e1d4(Unk0207e554D *a, s32 b, s32 c, s32 d, signed char e) {
    signed char f;
    switch (func_0202a140(OFFSET_PTR(Unk020295fc, a, 4))) {
        case 0:
            f = 6;
            break;
        case 1:
            f = 4;
            break;
        case 2:
            f = 4;
            break;
        case 3:
        case 6:
            f = 3;
            break;
        case 4:
        case 7:
            f = 2;
            break;
        case 5:
        case 8:
            f = 1;
            break;
    }
    func_0208fcd0(OFFSET_PTR(Unk0208fc40, a, 4), b, c, d, e, f);
}

void func_0208e238(Unk0207e554D *a) {
    s32 b;
    s32 c;
    Unk0208f8c8A *p;
    if (a->mUnk_84 == 0) {
        p = new Unk0208f8c8A(*OFFSET_PTR(UnkStruct_0208fffc, a, 4));
        a->mUnk_84 = p;
        b = func_02029eec(OFFSET_PTR(Unk020295fc, a, 4));
        c = func_02029ef4(OFFSET_PTR(Unk020295fc, a, 4));
        func_02029f10(a->mUnk_84, c + 2, b + 2);
        func_02029ee4(a->mUnk_84, 2);
    }
}

void func_0208e2a8(Unk0207e554D *a, s32 b, s32 c) {
    func_0202a088(OFFSET_PTR(Unk020295fc, a, 4), b, c, 1);
    func_0208e238(a);
    func_0208e2c4(a, 1);
}

// non-matching: size: the add of 1 before the last call is followed by lsls #24 / lsrs #24; 4 bytes larger
void func_0208e2c4(Unk0207e554D *a, u8 b) {
    func_02029ee4(OFFSET_PTR(Unk020295fc, a, 4), b);
    if (a->mUnk_70 != 0) {
        func_02029ee4(a->mUnk_70, b);
    }
    if (a->mUnk_84 != 0) {
        if (b == 3) {
            func_02029ee4(a->mUnk_84, b);
        } else {
            func_02029ee4(a->mUnk_84, b + 1);
        }
    }
}

void func_0208e2fc(Unk0207e554D *a, s32 b, s32 c) {
    Unk0208f8c8A *p;
    func_02029f10(OFFSET_PTR(Unk020295fc, a, 4), b, c);
    func_0202a140(a->mUnk_84);
    func_02029f10(a->mUnk_84, b + 2, c + 2);
    p = a->mUnk_84;
    p->mUnk_50 = 2;
    p->mUnk_52 = 2;
}

void func_0208e334(Unk0207e554D *a, s32 b) {
    func_0208fdcc(OFFSET_PTR(Unk0208fc40, a, 4), b);
    func_02029f5c(a->mUnk_84, b);
}

void func_0208e350(Unk0207e554D *a, s32 b) {
    s32 c;
    Unk0208f8c8A *p;
    func_0202a148(OFFSET_PTR(Unk020295fc, a, 4), b);
    func_0202a148(a->mUnk_84, b);
    switch (b) {
        case 0:
            c = 5;
            break;
        case 1:
            c = 3;
            break;
        case 2:
            c = 4;
            break;
        case 3:
        case 6:
            c = 2;
            break;
        case 4:
        case 7:
            c = 1;
            break;
        case 5:
        case 8:
            c = 0;
            break;
    }
    a->mUnk_84->mUnk_2d = c;
    p = a->mUnk_84;
    p->mUnk_50 = 2;
    p->mUnk_52 = 2;
}
