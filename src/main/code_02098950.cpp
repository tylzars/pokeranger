#include "main/code_02098950.h"

#pragma thumb on

void func_020989b8(u16 *a) {
    s32 i;
    s32 j;
    for (i = 1; a[i] != 0; i++) {
        for (j = 0; data_020ed594[j * 2] != 0; j++) {
            if (a[i] == data_020ed594[j * 2]) {
                a[i] = data_020ed594[j * 2 + 1];
                break;
            }
        }
    }
    if (a[0] == 0x4d && a[1] == 0x72 && a[2] == 0x2d) {
        s32 k;
        s32 l;
        for (k = 3; a[k] != 0; k++) {
            for (l = 0; data_020ed594[l * 2] != 0; l++) {
                if (a[k] == data_020ed594[l * 2 + 1]) {
                    a[k] = data_020ed594[l * 2];
                    return;
                }
            }
        }
    }
}

u32 func_0209898c(u32 a) {
    u32 k = a >> 16;
    s32 i;
    for (i = 0; data_020debe8[i * 2] != 0; i++) {
        if (k == data_020debe8[i * 2]) {
            return data_020debec[i * 2];
        }
    }
    return data_020debe8[1];
}

void func_02098974(u16 *a, char *b) {
    while (*b != 0) {
        *a++ = *b++;
    }
    *a = 0;
}

void func_02098950(Unk02097f4c *a) {
    a->mUnk_0a = 0;
    a->mUnk_08 = a->mUnk_0a;
    a->mUnk_0c = 0;
    a->mUnk_14 = 0;
    a->mUnk_10 = a->mUnk_14;
    a->mUnk_1c = 0;
    a->mUnk_18 = a->mUnk_1c;
    a->mUnk_24 = 0;
    a->mUnk_20 = a->mUnk_24;
    a->mUnk_00 = 1;
}

#pragma thumb off
