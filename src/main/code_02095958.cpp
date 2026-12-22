#include "main/code_02095958.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"

#pragma thumb on

void func_02095ab4(void *a) {}

u8 *func_02095ab8(u8 *a) {
    data_020f4738 = 0;
    __cxa_vec_cleanup(a, 128, 16, func_02095ab4);
    return a;
}

u8 *func_02095ad8(u8 *a) {
    __cxa_vec_ctor(a, 128, 16, func_02095b04, func_02095ab4);
    data_020f4738 = (Unk020f4738 *) a;
    return a;
}

void func_02095b04(void *a) {
    Unk02095958A *p = (Unk02095958A *) a;
    p->mUnk_00 = 0;
    p->mUnk_02 = -1;
    p->mUnk_04 = 0;
    p->mUnk_08 = 0;
    p->mUnk_0c = -1;
}

#pragma thumb on

u8 *func_02095a88(Unk02095a88 *p, s32 q, s32 r) {
    s32 i;
    if (q != 0) {
        for (i = 0; i < 128; p++, i++) {
            if (p->mUnk_00 == q && p->mUnk_02 == r) {
                return p->mUnk_04;
            }
        }
    }
    return 0;
}

#pragma thumb on

void func_02095958(Unk02095958A *a, Unk02095958 *b) {
    if (b->mUnk_1644 != 0) {
        for (s32 i = 0; i < 128; i++) {
            s16 c = b->mUnk_1648[i].mUnk_0c;
            s32 x = b->mUnk_1648[i].mUnk_00;
            s32 y = b->mUnk_1648[i].mUnk_04;
            a->mUnk_04 = y;
            a->mUnk_08 = x;
            a->mUnk_0c = c;
            a->mUnk_00 = b->mUnk_1648[i].mUnk_08;
            a->mUnk_02 = b->mUnk_1648[i].mUnk_0a;
            a++;
        }
    } else {
        func_020959b4(a);
    }
}

void func_020959b4(Unk02095958A *a) {
    for (s32 i = 0; i < 128; i++) {
        a->mUnk_00 = 0;
        a->mUnk_02 = -1;
        a++;
    }
}

void func_020959c8(Unk02095958A *a, Unk02095958 *b) {
    b->mUnk_1644 = 1;
    for (s32 i = 0; i < 128; i++) {
        b->mUnk_1648[i].mUnk_00 = a->mUnk_08;
        b->mUnk_1648[i].mUnk_04 = a->mUnk_04;
        b->mUnk_1648[i].mUnk_0c = a->mUnk_0c;
        b->mUnk_1648[i].mUnk_08 = a->mUnk_00;
        b->mUnk_1648[i].mUnk_0a = a->mUnk_02;
        a++;
    }
}

void func_02095a20(Unk02095a88 *a, void *b) {
    if (b != 0) {
        for (s32 i = 0; i < 128; a++, i++) {
            if (a->mUnk_04 == b) {
                a->mUnk_00 = 0;
                a->mUnk_02 = -1;
                return;
            }
        }
    }
}

u8 *func_02095a44(Unk02095a88 *a, s32 b, s32 c) {
    if (b == 0) {
        return 0;
    }
    u8 *r = func_02095a88(a, b, c);
    if (r != 0) {
        return r;
    }
    for (s32 i = 0; i < 128; a++, i++) {
        if (a->mUnk_00 == 0) {
            a->mUnk_00 = b;
            a->mUnk_02 = c;
            *(s32 *) &a->mUnk_04[0] = 0;
            *(s32 *) &a->mUnk_04[4] = 0;
            *(s16 *) &a->mUnk_04[8] = -1;
            return a->mUnk_04;
        }
    }
    return 0;
}
