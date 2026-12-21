#include "main/code_0202bdc4.h"
#include "main/code_020d93b4.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b990.h"
#include "main/code_0202bc5c.h"
#include "main/code_0202c174.h"
#include "main/code_0202ad04.h"

#pragma thumb off

static inline u16 func_0202bdc4_inline2(u16 a, u32 b, u32 c) {
    return a + (b << 12) + c;
}

static inline u32 func_0202bdc4_inline(u32 a, u32 b) {
    return a + b;
}

void func_0202bdc4(Unk0202ba08 *a, u32 b, s32 c, s32 d, u16 *e, s32 f, s32 g) {
    u16 w = data_020f3988->mUnk_08[b].mUnk_00;
    u16 h = data_020f3988->mUnk_08[b].mUnk_02;
    s32 m = data_020f3988->mUnk_08[b].mUnk_04;
    u32 v1[4];
    u32 v2[4];
    s32 k;
    u32 n;
    u32 i;
    u32 s;
    u32 j;
    s32 x;
    u32 y;
    u8 z[8];
    u16 *r;
    if (c > w) {
        return;
    }
    if (c + f < 0) {
        return;
    }
    if (d > h) {
        return;
    }
    if (d + g < 0) {
        return;
    }
    k = 0;
    func_020d93b4(v1, 16);
    func_020d93b4(v2, 16);
    if (c < 0) {
        v2[0] = -c;
        if ((u32) (f - v2[0]) <= 32) {
            v2[1] = f - v2[0];
        } else {
            v2[1] = 32;
            v2[2] = f - (v2[0] + 32);
        }
    } else if (c <= 32) {
        x = c;
        x += f;
        if ((u32) x <= 32) {
            v2[1] = f;
        } else {
            v2[1] = 32 - c;
            if ((u32) (x - 32) <= 32) {
                v2[2] = x - 32;
            } else {
                v2[2] = 32;
                v2[3] = x - 64;
            }
        }
    } else {
        x = c;
        x += f;
        if ((u32) x <= 64) {
            v2[2] = f;
        } else {
            v2[2] = 64 - c;
            v2[3] = x - 64;
        }
    }
    if (d < 0) {
        v1[0] = -d;
        if ((u32) (g - v1[0]) <= 32) {
            v1[1] = g - v1[0];
        } else {
            v1[1] = 32;
            v1[2] = g - (v1[0] + 32);
        }
    } else if (d <= 32) {
        x = d;
        x += g;
        if ((u32) x <= 32) {
            v1[1] = g;
        } else {
            v1[1] = 32 - d;
            if ((u32) (x - 32) <= 32) {
                v1[2] = x - 32;
            } else {
                v1[2] = 32;
                v1[3] = x - 64;
            }
        }
    } else {
        x = d;
        x += g;
        if ((u32) x <= 64) {
            v1[2] = g;
        } else {
            v1[2] = 64 - d;
            v1[3] = x - 64;
        }
    }
    if (h != 64) {
        n = v1[0] + v1[1];
    } else {
        n = v1[0] + v1[1] + v1[2];
    }
    for (i = 0; i < n; i++) {
        s = func_0202c174((u32) a, b, c + v2[0], d + i);
        if (w == 64) {
            r = (u16 *) func_0202b990((Unk0202b990 *) a, i);
        } else {
            r = (u16 *) func_0202b99c((Unk0202b990 *) a, i);
        }
        for (j = 0; j < f; j++) {
            y = (*a->mUnk_0c)->mUnk_00;
            r[j] = func_0202bdc4_inline2(e[k], y >> 5, func_0201cf50(a->mUnk_08) >> 5);
            k++;
        }
        if (i >= v1[0]) {
            func_020d93b4(z, 8);
            if (v2[1] != 0) {
                *(s32 *) z = v2[1] * 2;
                func_0202bc5c(a, b, r + v2[0], s, *(s32 *) z);
                if (w == 64) {
                    if (v2[2] != 0) {
                        *(s32 *) (z + 4) = v2[2] * 2;
                        func_0202bc5c(a, b, r + (v2[0] + v2[1]),
                                      func_0202bdc4_inline(func_0202c174((u32) a, b, c + v2[0] + v2[1], d + i), m),
                                      *(s32 *) (z + 4));
                    }
                }
            } else if (v2[2] != 0) {
                *(s32 *) z = v2[2] * 2;
                func_0202bc5c(a, b, r, s, *(s32 *) z);
            }
        }
    }
}
