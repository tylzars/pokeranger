#include "main/code_020b4f84.h"

#pragma thumb on

#pragma optimization_level 0
void func_020b5124(Unk020b4f84 *a) {
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    a->mUnk_2c = 0;
    a->mUnk_30 = 0;
    a->mUnk_34 = 0;
    a->mUnk_38 = 0;
}

// non-matching: size, frame: the counters of the byte loops and the pointer in the second loop use r5 and stack slots
// differently; 18 bytes smaller
void func_020b4ffc(Unk020b4f84 *a) {
    for (u32 i = 0; i < a->mUnk_08; i++) {
        u32 p = (u32) (a->mUnk_24 + a->mUnk_30[i]);
        if ((p & 3) != 0) {
            u32 t;
            u8 *s = (u8 *) p;
            u8 *d = (u8 *) &t;
            s32 j;
            s32 k;
            for (j = 0; j < 4; j++) {
                d[j] = s[j];
            }
            t = t + (u32) a->mUnk_24;
            for (k = 0; k < 4; k++) {
                s[k] = d[k];
            }
        } else {
            *(u32 *) p += (u32) a->mUnk_24;
        }
    }
    for (u32 l = 0; l < a->mUnk_10; l++) {
        u8 *q = a->mUnk_24 + a->mUnk_38[l].mUnk_00;
        u32 v;
        while (1) {
            if (((u32) q & 3) != 0) {
                u32 t;
                u8 *s = q;
                u8 *d = (u8 *) &t;
                s32 j;
                s32 k;
                for (j = 0; j < 4; j++) {
                    d[j] = s[j];
                }
                v = t;
                for (k = 0; k < 4; k++) {
                    s[k] = 0;
                }
            } else {
                v = *(u32 *) q;
                *(u32 *) q = 0;
            }
            if (v == (u32) -1) {
                break;
            }
            q = a->mUnk_24 + v;
        }
    }
}

#pragma thumb off
