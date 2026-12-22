#include "main/code_020627e0.h"
#include "main/code_02029f5c.h"

#pragma thumb on

void func_02062940(Unk02063384 *a, s32 b) {
    if (b > 90) {
        b = 90;
    }
    if (b < 0) {
        b = 0;
    }
    a->mUnk_104 = b;
}

void func_0206292c(Unk02063384 *a) {
    if (a->mUnk_100 > 0) {
        a->mUnk_100--;
    }
}

void func_0206291c(Unk02063384 *a, u32 b) {
    if (b > 5) {
        b = 5;
    }
    a->mUnk_10a = b;
}

void func_02062908(Unk02063384 *a, u32 b) {
    if (b > 100) {
        b = 100;
    }
    a->mUnk_110 = (u8) b;
}

void func_020628f8(Unk02063384 *a, u32 b) {
    if (b > 5) {
        b = 5;
    }
    a->mUnk_10c = b;
}

void func_020628b8(Unk02063384 *a, s32 b) {
    s32 i;

    a->mUnk_109 |= 1 << b;
    a->mUnk_112[b] = 120;
    for (i = 0; i < 5; i++) {
        if (a->mUnk_0ec[i] != 0) {
            func_02029f5c(a->mUnk_0ec[i], 1);
        }
    }
}

void func_020627e0(Unk02063384 *a, s32 b) {
    s32 i;
    s32 n;

    a->mUnk_110 += b;
    a->mUnk_118 += 50;
    if (a->mUnk_110 < 0) {
        a->mUnk_10a += a->mUnk_110 / 100 - 1;
        a->mUnk_110 = a->mUnk_110 % 100 + 100;
        if (a->mUnk_10a < 0) {
            a->mUnk_10a = 0;
            a->mUnk_110 = 0;
        }
    } else if (a->mUnk_110 >= 100) {
        n = a->mUnk_110 / 100;
        a->mUnk_110 %= 100;
        for (i = 0; i < n; i++) {
            if (a->mUnk_10a + 1 > a->mUnk_10c) {
                a->mUnk_10a = a->mUnk_10c;
                a->mUnk_110 = 0;
                break;
            }
            a->mUnk_108 |= 1 << a->mUnk_10a;
            a->mUnk_112[a->mUnk_10a] = 60;
            a->mUnk_10a++;
        }
    } else if (a->mUnk_10a >= a->mUnk_10c) {
        a->mUnk_110 = 0;
    }
}
