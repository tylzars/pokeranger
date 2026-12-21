#include "main/code_02020478.h"
#include "main/code_02022808.h"
#include "main/code_0207018c.h"
#include "main/code_020b7ac8.h"
#include "main/code_020147d4.h"

#pragma thumb off

void func_020205ac(CaptureLine *a, s32 b, s32 c) {
    s32 d;
    s32 e;
    s32 f;
    switch (a->mUnk_e1f8) {
        case 16:
            if (((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v7(0x62) != 0) {
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v4(10);
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v2(0x62);
            }
            break;

        case 1:
            if (((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v7(0x6d) != 0) {
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v4(10);
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v2(0x6d);
            }
            break;

        default:
            if (((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v7(1) != 0) {
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v4(10);
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v2(1);
            }
            break;
    }

    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v10(b - 0x80);
    d = a->mUnk_4c88 - b;
    if (d < 0) {
        d = -d;
    }
    e = a->mUnk_4c8c - c;
    if (e < 0) {
        e = -e;
    }
    f = (d + e) * 3 >> 1;
    if (f > 30) {
        f = 30;
    }
    a->mUnk_4c88 = b;
    a->mUnk_4c8c = c;
    a->mUnk_4c90 += f;
    if (a->mUnk_4c90 > 0x3ff) {
        a->mUnk_4c90 = 0x3ff;
    }
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v9(a->mUnk_4c90);
    if (a->mUnk_4c90 > 0) {
        a->mUnk_4c90 -= 15;
        if (a->mUnk_4c90 < 0) {
            a->mUnk_4c90 = 0;
        }
    }
}

void func_02020788(CaptureLine *a) {
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x198))->func_v2(0x2d);
}

void func_02020764(CaptureLine *a) {
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x198))->func_v2(3);
}

void func_02020550(CaptureLine *a) {
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v4(1);
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v4(0x6d);
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v4(0x62);
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x178))->func_v4(10);
}

void func_0202052c(CaptureLine *a) {
    ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x1b8))->func_v4(10);
}

void func_02020478(CaptureLine *a) {
    func_0202052c(a);
    func_02020550(a);
    if (a->mUnk_4c94 > 0) {
        if (data_020f4724->mUnk_204 > 0) {
            if (a->mUnk_4c94 <= 6) {
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x1d8))->func_v2(0x3d);
            } else {
                ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x1d8))->func_v2(0x60);
            }
        } else {
            UnkStruct_020b7ac8 t;
            t.UnkStruct_020b7ac8::func_v2(0x3e);
        }
    } else {
        ((UnkStruct_020b7ac8 *) ((u8 *) a + 0x198))->func_v2(0x58);
    }
}
