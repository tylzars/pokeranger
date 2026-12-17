#include "main/code_02097c4c.h"
#include "main/code_02097f28.h"

#pragma thumb on

// non-matching: size: 8 bytes larger; in the three groups that store into d[0], d[8] and d[16], the product with the
// member at +0x12 is made before the load of that element, not after the or of the first product
void func_02097d10(UnkStruct_02097ef0 *a, s32 b) {
    s32 j;
    s32 w = 8 - (a->mUnk_13 & 7);
    u8 *s;
    Unk02096248B *t = a->mUnk_18;
    if (b < 32) {
        s = t->mUnk_00;
    } else {
        s = t->mUnk_00 + ((b - 32) << 6);
    }
    for (j = 0; j < a->mUnk_18->mUnk_09; j++, s += 2) {
        u32 v1 = s[1] + (s[0] << 8);
        u32 v2;
        u32 x;
        u32 *d;
        v1 = v1 << w;
        v2 = s[0x21] + (s[0x20] << 8);
        v2 = v2 << w;
        x = v1;
        x = x | v2;
        if (x != 0) {
            s32 y = a->mUnk_14 + j;
            d = (u32 *) (a->mUnk_0c + ((a->mUnk_08 * (y >> 3)) << 5) + ((a->mUnk_13 & ~7) << 2) + ((y & 7) << 2));
            if ((x & 0x00ff0000) != 0) {
                u32 p = func_02097f28(v1 >> 16);
                u32 q = func_02097f28(v2 >> 16);
                d[0] = (d[0] & ~((p | q) * 15)) | (p * a->mUnk_10) | (q * a->mUnk_12);
            }
            if ((x & 0x0000ff00) != 0) {
                u32 p = func_02097f28(v1 >> 8);
                u32 q = func_02097f28(v2 >> 8);
                d[8] = (d[8] & ~((p | q) * 15)) | (p * a->mUnk_10) | (q * a->mUnk_12);
            }
            x = x & 0xff;
            if (x != 0) {
                u32 p = func_02097f28(v1);
                u32 q = func_02097f28(v2);
                d[16] = (d[16] & ~((p | q) * 15)) | (p * a->mUnk_10) | (q * a->mUnk_12);
            }
        }
    }
}

void func_02097cf4(UnkStruct_02097ef0 *a, s32 b) {
    u8 x = a->mUnk_10;
    u8 y = a->mUnk_12;
    a->mUnk_10 = a->mUnk_11;
    a->mUnk_12 = a->mUnk_11;
    func_02097d10(a, b);
    a->mUnk_10 = x;
    a->mUnk_12 = y;
}

// non-matching: regs: from +0x5e the local f is in r6 and the loop counter i in r5, not r5 and r6; 7 words differ
void func_02097c4c(UnkStruct_02097ef0 *a, s32 b, s32 c, s32 d, s32 e) {
    s32 i;
    s32 j;
    u32 *p;
    u32 *q;
    for (i = 0; i < d; i++) {
        u8 *r = a->mUnk_0c + ((a->mUnk_08 * ((i + c) >> 3)) << 5);
        p = (u32 *) (r + (((i + c) & 7) << 2));
        r = a->mUnk_0c + ((a->mUnk_08 * ((i + b) >> 3)) << 5);
        q = (u32 *) (r + (((i + b) & 7) << 2));
        for (j = 0; j < a->mUnk_08; j++) {
            *q = *p;
            p += 8;
            q += 8;
        }
    }
    u32 v = a->mUnk_11;
    v = v | (v << 4);
    u32 f = (v << 24) | ((v << 16) | (v | (v << 8)));
    for (i = 0; i < e; i++) {
        u8 *r = a->mUnk_0c + ((a->mUnk_08 * ((i + d) >> 3)) << 5);
        q = (u32 *) (r + (((i + d) & 7) << 2));
        for (j = 0; j < a->mUnk_08; j++) {
            *q = f;
            q += 8;
        }
    }
}

#pragma thumb off
