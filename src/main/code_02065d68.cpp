#include "main/code_02065d68.h"
#include "interrupt_control_9.h"
#include "code_020c5b4c.h"
#include "code_020c2078.h"
#include "main/code_0201dba4.h"
#include "main/code_0206672c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_02065b34.h"
#include "main/code_0206634c.h"

#pragma thumb off

// non-matching: frame, regs, order: ldr r5, [sp, #48] at +0x8 vs ldr r2, [sp, #40] at +0x30 and ldr r1, [sp, #40] at
// +0x58; str r0, [sp] at +0x60 vs mov fp, r0; sub sp #12 vs #4; 28 words differ (first +0x4)
void func_02065d68(Unk020f458c *a, u32 b, s32 c, s32 d, s32 e) {
    u32 i = 0;
    for (; i < 8; i++, b >>= 1) {
        if ((b & 1) != 0) {
            if (func_02065b34(a, i, e) != 0) {
                s32 t;
                func_02066540(i);
                t = func_02065ef8(a, i);
                a->mUnk_00[i] = e;
                func_02066744(i, 0);
                func_02066714(i, 2);
                func_020666e4(i, t);
                data_020f4590[i].mUnk_0c = 0;
                data_020f4590[i].mUnk_10 = 0;
                data_020f4590[i].mUnk_14 = c;
                data_020f4590[i].mUnk_18 = d;
                data_020f4590[i].mUnk_1c = d;
            }
        }
    }
}

// non-matching: frame, regs, order: the argument at sp+0x30 is loaded into r5 at entry, where the argument at sp+0x28
// is in r5; the argument at sp+0x30 is reloaded before each use
void func_02065e30(Unk020f458c *a, u32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    u32 i = 0;
    for (; i < 8; i++, b >>= 1) {
        if ((b & 1) != 0) {
            if (func_02065b34(a, i, g) != 0) {
                s32 t = func_02065ef8(a, i);
                a->mUnk_00[i] = g;
                func_02066744(i, 1);
                func_02066714(i, 1);
                func_020666e4(i, t);
                data_020f4590[i].mUnk_0c = 0;
                data_020f4590[i].mUnk_10 = 0;
                data_020f4590[i].mUnk_14 = e;
                data_020f4590[i].mUnk_18 = d;
                data_020f4590[i].mUnk_1c = c;
                data_020f4590[i].mUnk_20 = f;
            }
        }
    }
}

s32 func_02065ef8(Unk020f458c *a, s32 b) {
    if (b == 2) {
        s32 r = func_02066774();
        if (r != 0 && r != 1 && r != 3) {
            return 1;
        }
    }
    if (b == 3) {
        if (func_02066774() != 0) {
            return 1;
        }
    }
    return 0;
}

void func_02065f48(Unk020f458c *a, s32 b) {
    if (b != 0) {
        OS_EnableIrqMask(2);
        OS_SetIrqFunction(2, func_01ffebe0);
        GX_HBlankIntr(1);
    } else {
        GX_HBlankIntr(0);
        OS_DisableIrqMask(2);
    }
    a->mUnk_24 = b;
}

void func_02065f9c(Unk020f458c *a) {
    s32 r = 0;
    u32 i = 0;
    s32 k = 1;
    for (; i < 8; i++) {
        switch (func_0206672c(i)) {
            case 1:
                func_0206615c(a, i);
                if (func_0206675c(i) != 0) {
                    r = k;
                }
                break;
            case 2:
                func_02066038(a, i);
                if (func_0206675c(i) != 0) {
                    r = k;
                }
                break;
        }
    }
    if (a->mUnk_24 != r) {
        func_02065f48(a, r);
    }
}

void func_02066038(Unk020f458c *a, s32 b) {
    s32 *c = &data_020f4590[b].mUnk_0c;
    switch (func_0206675c(b)) {
        case 1:
            if (c[3] == 0) {
                func_02066744(b, 2);
                c[3] = c[4];
                return;
            }
            c[0] = c[0] + c[2];
            a->mUnk_20 = c[0] + 1;
            c[3] = c[3] - 1;
            c[1] = 1;
            return;
        case 2:
            c[1] = 1;
            a->mUnk_20 = c[0];
            return;
        case 4:
            if (c[3] == 0) {
                func_02066744(b, 3);
                c[3] = c[4];
                return;
            }
            c[0] = c[0] - c[2];
            a->mUnk_20 = c[0] - 1;
            c[3] = c[3] - 1;
            c[1] = 1;
            return;
        case 3:
            a->mUnk_20 = c[0];
            func_02066744(b, 0);
            return;
    }
}

void func_0206615c(Unk020f458c *a, s32 b) {
    u32 *c = (u32 *) &data_020f4590[b].mUnk_0c;
    switch (func_0206675c(b)) {
        case 1:
            if (c[4] > 16) {
                c[1] += (c[4] >> 4) + 1;
            } else {
                c[1] = c[1] + 1;
            }
            if (c[1] > c[4]) {
                func_02066744(b, 2);
                c[1] = c[4];
            }
            if (c[5] != 0) {
                u32 t = c[0];
                c[0] = t + 1;
                if (t > c[5]) {
                    func_02066744(b, 3);
                    c[1] = 0;
                }
            }
            break;
        case 2:
            if (c[5] != 0) {
                if (c[0] > c[5]) {
                    func_02066744(b, 3);
                    c[1] = 0;
                } else if (c[0] > c[5] - 16) {
                    func_02066744(b, 4);
                }
                c[0] = c[0] + 1;
            }
            break;
        case 4:
            if (c[4] > 16) {
                c[1] -= (c[4] >> 4) + 1;
            } else {
                c[1] = c[1] - 1;
            }
            if ((s32) c[1] <= 0) {
                func_02066744(b, 3);
                c[1] = 0;
            }
            break;
        case 3:
            func_02066744(b, 0);
            break;
    }
}

Unk020f458c *func_020662ec(Unk020f458c *a) {
    u32 i;
    s32 y;
    s32 z;
    s32 w;
    data_020f458c = a;
    i = 0;
    y = i;
    z = i;
    w = i;
    for (; i < 8; i++) {
        func_02066744(i, y);
        func_02066714(i, z);
        a->mUnk_00[i] = w;
    }
    func_02065f48(a, 1);
    return a;
}
