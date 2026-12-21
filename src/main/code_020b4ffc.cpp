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

void func_020b4ffc(Unk020b4f84 *a) {
    u32 i;
    u32 p;
    u32 t;
    u8 *s;
    u8 *d;
    s32 j;
    s32 k;
    u32 l;
    u32 v;
    u32 t2;
    u8 *s2;
    u8 *d2;
    s32 j2;
    u8 *q;
    s32 k2;
    for (i = 0; i < a->mUnk_08; i++) {
        p = (u32) (a->mUnk_24 + a->mUnk_30[i]);
        if ((p & 3) != 0) {
            s = (u8 *) p;
            d = (u8 *) &t;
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
    for (l = 0; l < a->mUnk_10; l++) {
        q = a->mUnk_24 + a->mUnk_38[l].mUnk_00;
        while (1) {
            if (((u32) q & 3) != 0) {
                s2 = q;
                d2 = (u8 *) &t2;
                for (j2 = 0; j2 < 4; j2++) {
                    d2[j2] = s2[j2];
                }
                v = t2;
                for (k2 = 0; k2 < 4; k2++) {
                    s2[k2] = 0;
                }
                if (v == (u32) -1) {
                    break;
                }
                q = a->mUnk_24 + v;
            } else {
                v = *(u32 *) q;
                *(u32 *) q = 0;
                if (v == (u32) -1) {
                    break;
                }
                q = a->mUnk_24 + v;
            }
        }
    }
}

#pragma thumb off
