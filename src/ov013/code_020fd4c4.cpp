#include "ov013/code_020fd4c4.h"
#include "ov013/code_020fa000.h"
#include "ov013/code_020ff000.h"
#include "ov013/code_02100000.h"
#include "ov013/code_02101000.h"
#include "ov013/code_02102000.h"
#include "ov013/code_02106000.h"
#include "ov013/unk_02107000.h"
#include "ov015/code_02108000.h"
#include "ov015/code_02108400.h"
#include "main/code_02097f74.h"
#include "main/code_0208de18.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208fcd0.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_020201f0.h"
#include "main/code_02029ee4.h"
#include "main/code_02074ad4.h"
#include "main/code_020b0aa8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_02098ad4.h"
#include "main/code_02098a3c.h"
#include "main/code_02099b40.h"
#include "main/code_02099cc0.h"
#include "main/code_0209abc0.h"
#include "main/code_0209ade8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_020faff0.h"
#include "ov013/code_02101b54.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02007bc4.h"
#include "main/code_0209a708.h"
#include "main/code_02001418.h"
#include "main/code_02085d20.h"

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020fe45c(UnkStruct_021033d4 *a, s32 b, s32 c) {
    u8 *p = func_ov015_02108400();
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd6e = 4;
            a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            a->func_ov013_021009ac((u16 *) (p + 0x2c));
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(a, 0x00d50018, 0x80, 0x68, 0);
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                if (p != 0) {
                    a->func_ov013_021009ac((u16 *) (p + 0x2c));
                }
                func_0208e020(a->mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_b5f8, b, c)) {
                    func_0208df44(a->mUnk_b5f8, 0, 2, 1, 0, 0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(29);
                    a->mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (a->mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(a->mUnk_b5f8, 1);
                if (func_02015550(data_020f18ac, a->func_ov013_020fa55c((p + 4)) + 0x1039)) {
                    a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    a->func_ov013_020fade4(1, 24, 49, 232, 134);
                    a->mUnk_bd6e = 6;
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 1) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(a->mUnk_b5f8, 1);
                a->func_ov013_020fafb4(4);
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(a->mUnk_b5f8, 1);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fe158(UnkStruct_021033d4 *a, s32 b, s32 c) {
    if (a->mUnk_bc40 != 0) {
        a->mUnk_bc40 -= 1;
    }
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bc40 = 0x1c20;
            a->mUnk_bd6e = 4;
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            a->mUnk_b688.func_ov013_02105de4(1);
            a->mUnk_b678.func_ov013_02106840(7);
            a->mUnk_bd70 = 0;
            a->mUnk_bd60 = 15;
            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else {
                s32 n = func_ov015_021084a4() * 7 / func_ov015_02108490();
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60 -= 1;
                } else if (a->mUnk_bd70 < n) {
                    a->mUnk_bd70 += 1;
                    a->mUnk_bd60 = 15;
                    OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(0, a->mUnk_bd70);
                }
                if (a->mUnk_bd70 == 7 && a->mUnk_bc3c == 4) {
                    Unk020b0aa8A s;
                    a->mUnk_bc4c = func_ov015_0210847c();
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_020b0bdc(&s, a->mUnk_bc48, a->mUnk_bc4c);
                    if (func_020b0b0c(&s) && func_ov015_02108440()) {
                        func_ov013_020fa500(a, func_020b0b58(&s, 0));
                        func_ov015_02108784();
                        a->func_ov013_020fafb4(7);
                    } else {
                        OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                        func_ov015_02108784();
                        a->func_ov013_020faf98(1);
                    }
                } else if (a->mUnk_bc3c == 5 || a->mUnk_bc40 == 0) {
                    a->func_ov013_020faf98(0);
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                    func_ov015_02108784();
                } else if (n < 7 && func_ov015_0210842c() <= 1) {
                    a->func_ov013_020fafb4(8);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fdcec(UnkStruct_021033d4 *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0: {
            Unk020b0aa8A s;
            Unk020b4f84 t;
            a->mUnk_bc50 = func_0209ade8(a->mUnk_bc48, 0);
            if (a->mUnk_bc50 == 0) {
                a->func_ov013_020faf98(0);
                break;
            }
            func_020b0bdc(&s, a->mUnk_bc48, a->mUnk_bc4c);
            if (func_020b0b0c(&s)) {
                Unk020b0aa8B *p = (Unk020b0aa8B *) func_020b0b58(&s, 0);
                u8 *q = func_020b0b58(&s, 0) + p->mUnk_10;
                s32 r = p->mUnk_14;
                u16 *u;
                s32 i;
                func_020b5124(&t);
                func_020b5148(&t, q, r);
                a->mUnk_bd54 = func_02015550(data_020f18ac,
                                             a->func_ov013_020fa55c(func_020b4fb0(&t, data_ov013_02107ea0)) + 0x1039);
                u = func_020b0b28(&s);
                for (i = 0;; i++) {
                    a->mUnk_bc66[i] = u[i];
                    if (a->mUnk_bc66[i] == 0) {
                        break;
                    }
                }
            } else {
                a->func_ov013_020faf98(0);
                break;
            }
            a->mUnk_b678.func_ov013_02106840(5);
            a->mUnk_b688.func_ov013_02105e08(0);
            a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            a->func_ov013_021009ac(a->mUnk_bc66);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(a, 0x00d50018, 0x80, 0x68, 0);
            a->mUnk_bd6e = 1;
            break;
        }
        case 1:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    data_020f18c8->mUnk_14605 = 0;
                    data_020f18c8->mUnk_14604 = 0;
                    a->mUnk_bd6e = 4;
                }
            }
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(a->mUnk_bc66);
                func_0208e020(a->mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_b5f8, b, c)) {
                    func_0208df44(a->mUnk_b5f8, 0, 2, 1, 0, 0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(29);
                    a->mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (a->mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(a->mUnk_b5f8, 1);
                if (a->mUnk_bd54 != 0) {
                    a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    a->func_ov013_020fade4(1, 24, 49, 232, 134);
                    a->mUnk_bd6e = 6;
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 1) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                } else {
                    a->mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(a->mUnk_b5f8, 1);
                if (func_0209ade8(a->mUnk_bc48, 0)) {
                    a->func_ov013_020fafb4(6);
                } else {
                    a->func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(a->mUnk_b5f8, 1);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fdb10(UnkStruct_021033d4 *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd6e = 4;
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            a->mUnk_b688.func_ov013_02105de4(1);
            a->mUnk_b678.func_ov013_02106840(7);
            a->mUnk_bd70 = 0;
            a->mUnk_bd60 = 15;
            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&a->mUnk_b540) == 0) {
                a->func_ov013_020faeac();
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c) == 0) {
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60 -= 1;
                    if (a->mUnk_bd60 == 0) {
                        a->mUnk_bd60 = 15;
                        a->mUnk_bd70 += 1;
                        OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(0, a->mUnk_bd70);
                    }
                }
                if (a->mUnk_bc50 == 0) {
                    a->func_ov013_020faf98(0);
                } else if (a->mUnk_bd70 == 7) {
                    a->func_ov013_020fafb4(7);
                }
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                a->func_ov013_020fade4(1, 24, 49, 232, 134);
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (a->func_ov013_020fac8c()) {
                if (a->mUnk_bd80 == 0) {
                    func_02020214(a, 60);
                    func_020201f0(a, 60);
                    a->func_v85(60);
                    a->mUnk_bd6e = 21;
                } else {
                    a->mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

static inline void func_ov013_020fd7b0_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *func_ov013_020fd7b0(UnkStruct_021033d4 *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x88);
            a->mUnk_b678.func_ov013_02106840(8);
            a->mUnk_b688.func_ov013_02105de4(0);
            OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(1, 0);
            a->func_ov013_02101878(0x00d50017);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fd7b0_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            a->mUnk_bd60 = 120;
            a->mUnk_bd6e = 12;
            break;
        case 12:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
            } else {
                data_020f4754->mUnk_30 = 0x20;
                a->mUnk_627c = func_0209accc(7);
                func_02099b40(a->mUnk_627c, 2);
                func_02099e20(a->mUnk_627c, 0x012e0016);
                a->mUnk_bd6e = 13;
                a->mUnk_bd9c = 0;
                a->mUnk_bda0 = 0;
            }
            break;
        case 13: {
            s32 s;
            if (a->mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    a->mUnk_bda0 = 0;
                }
            }
            if (a->mUnk_bda0 == 0) {
                Unk020b0aa8A t;
                func_020b0bdc(&t, a->mUnk_bc48, a->mUnk_bc4c);
                if (a->mUnk_bd9c != func_020b0bb0(&t)) {
                    Unk020f18ac *g = data_020f18ac;
                    Unk020f187c *h;
                    func_020155c8(g, (Unk020155c8 *) func_020b0b58(&t, a->mUnk_bd9c));
                    h = data_020f187c;
                    s = func_02001d80(h, func_020b0b58(&t, a->mUnk_bd9c), func_020b0b78(&t, a->mUnk_bd9c),
                                      func_020b0b3c(&t, a->mUnk_bd9c));
                    a->mUnk_bd9c += 1;
                } else {
                    a->mUnk_bd98 = (Unk020f18ac *) func_020b2118(0x260c);
                    func_0201579c(data_020f18ac, a->mUnk_bd98);
                    s = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 0);
                    a->mUnk_bd6e = 14;
                }
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
                    break;
            }
            break;
        }
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    a->mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, a->mUnk_627c)) {
                        delete a->mUnk_627c;
                    }
                    if (a->mUnk_bd98 != 0) {
                        func_020b20cc(a->mUnk_bd98);
                        a->mUnk_bd98 = 0;
                    }
                    a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    data_020f474c->mUnk_20 = (u32) a->mUnk_bc66;
                    a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000d));
                    a->func_ov013_020fade4(0, 24, 49, 232, 134);
                    a->mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            data_020f4754->mUnk_30 = 0x20;
            a->mUnk_627c = func_0209accc(7);
            func_02099b40(a->mUnk_627c, 2);
            func_02099e20(a->mUnk_627c, 0x012e001e);
            a->mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    func_02098b48(&a->mUnk_6210);
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fd61c(UnkStruct_021033d4 *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd62 = 0x1c20;
            a->mUnk_bd6e = 4;
            a->func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000f));
            a->func_ov013_020fade4(0, 24, 49, 232, 134);
            func_02029f10(a->mUnk_b61c, 200, 104);
            a->mUnk_b61c->func_ov013_02106eb8(1);
            break;
        case 4:
            if (func_ov015_021084a4() * 7 / func_ov015_02108490() == 7 || func_ov015_0210842c() > 1) {
                a->func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50010));
                a->mUnk_bd60 = 60;
                a->mUnk_bd6e = 10;
            } else {
                a->mUnk_bd62 -= 1;
                if (a->mUnk_bd62 == 0) {
                    a->mUnk_b61c->func_ov013_02106eb8(0);
                    a->func_ov013_020faeac();
                    a->mUnk_b618->func_ov013_02106eb8(0);
                    OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x9c)->func_v4(0);
                    func_ov015_02108784();
                    a->func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
            a->mUnk_b61c->func_ov013_02106eb8(0);
            a->func_ov013_020faeac();
            a->func_ov013_020fafb4(a->mUnk_bd6d);
            a->mUnk_bd6e = 4;
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fd4c4(UnkStruct_021033d4 *a, s32 b, s32 c) {
    switch (a->mUnk_bd6e) {
        case 0:
            a->mUnk_bd6e = 4;
            a->mUnk_b688.func_ov013_02105de4(0);
            a->mUnk_b678.func_ov013_02106840(9);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, data_ov013_021071cc[a->mUnk_bd74]));
            a->func_ov013_02101878(0x00d50016);
            a->mUnk_bd60 = 60;
            break;
        case 4:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60 -= 1;
                break;
            }
            if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                a->mUnk_bd6e = 10;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
                a->mUnk_bd6e = 10;
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0) {
                func_02020214(a, 60);
                func_020201f0(a, 60);
                a->func_v85(60);
                a->mUnk_bd6e = 21;
            }
            break;
        case 21:
            if (func_02020278(a)) {
                if (func_0202025c(a)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}
