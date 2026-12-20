#include "ov013/code_020faff0.h"
#include "ov013/unk_02107000.h"
#include "main/code_02097f74.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_02098ad4.h"
#include "main/code_02098a3c.h"
#include "main/code_02099b40.h"
#include "main/code_02099cc0.h"
#include "main/code_0209abc0.h"
#include "main/code_020b20b0.h"
#include "main/code_02074ad4.h"
#include "main/code_0208de18.h"
#include "main/code_02001af4.h"
#include "main/code_020b20e8.h"
#include "code_020c833c.h"
#include "registers.h"
#include "code_020c39b8.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_020fa598.h"
#include "ov013/code_02104df8.h"
#include "ov013/code_02104588.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_020faf54.h"
#include "ov013/code_020ffa38.h"
#include "ov013/code_02100b00.h"
#include "main/code_0209a708.h"
#include "main/code_02001418.h"
#include "main/code_02085d20.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
UnkStruct_0201e8d0B *func_ov013_020faff0(UnkStruct_021033d4 *a, s32 b, s32 c) {
    s32 s;
    if (a->mUnk_bc34 != 0) {
        func_ov013_02104b70(a->mUnk_bc34, a->mUnk_bc38, a->mUnk_bd64, a->mUnk_bd66);
    }
    switch (a->mUnk_bd6e) {
        case 0:
            OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
            OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x88);
            a->mUnk_b678.func_ov013_02106840(8);
            a->mUnk_b688.func_ov013_02105de4(0);
            OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(1, 0);
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            func_02015254(data_020f18ac);
            a->mUnk_bd60 = 120;
            a->mUnk_bd6e = 12;
            break;
        case 12:
            if (a->mUnk_bd60 != 0) {
                a->mUnk_bd60--;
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
        case 13:
            if (a->mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    a->mUnk_bda0 = 0;
                }
            }
            if (a->mUnk_bda0 == 0) {
                a->mUnk_bd98 = (Unk020f18ac *) func_020b2118(0x260c);
                func_0201579c(data_020f18ac, a->mUnk_bd98);
                s = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 0);
                a->mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    a->func_ov013_020faf54();
                    break;
            }
            break;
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
                    data_020f474c->mUnk_20 = (u32) data_ov013_021074dc;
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

// non-matching: size, frame: push {r4, lr} vs push {r4, r5, lr}; sub sp #8 vs #4; the movs #32 at +0x6c: r1 vs r5; the
// or at +0x7a: r2 vs r3 with a movs r1, #31 before it; 4 bytes smaller
UnkStruct_0201e8d0B *func_ov013_020fb2ac(UnkStruct_021033d4 *a, s32 b, s32 c) {
    if (a->mUnk_bc34 != 0) {
        func_ov013_02104b70(a->mUnk_bc34, a->mUnk_bc38, a->mUnk_bd64, a->mUnk_bd66);
    }
    switch (a->mUnk_bd6e) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x1f | 0x20;
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            a->mUnk_b688.func_ov013_02105e08(0);
            a->mUnk_b678.func_ov013_02106840(7);
            a->mUnk_bd60 = 30;
            a->mUnk_bd6e = 1;
            break;
        case 1:
            if (a->mUnk_b678.mUnk_04[0]->mUnk_2e9 == 0 && a->mUnk_b678.mUnk_04[1]->mUnk_2e9 == 0) {
                if (--a->mUnk_bd60 == 0) {
                    a->mUnk_b688.func_ov013_02105de4(1);
                    a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v2(0x87);
                    a->mUnk_bd60 = 0;
                    a->mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (++a->mUnk_bd60 >= 15) {
                if (++a->mUnk_bd70 == 8) {
                    a->mUnk_bd6e = 9;
                } else {
                    a->mUnk_bd60 = 0;
                    OFFSET_PTR(UnkStruct_0210600c, a, 0xb688)->func_ov013_02105d88(0, a->mUnk_bd70);
                }
            }
            break;
        case 9:
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                a->func_ov013_020fafb4(18);
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *func_ov013_020fb490(UnkStruct_021033d4 *a, s32 b, s32 c) {
    s32 e = 0;
    void *p;
    vu16 z;
    vu16 y;
    if (a->mUnk_bc34 != 0) {
        e = func_ov013_02104b70(a->mUnk_bc34, a->mUnk_bc38, a->mUnk_bd64, a->mUnk_bd66);
    }
    switch (a->mUnk_bd6e) {
        case 0:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 16, 16);
            a->func_ov013_02102ee8(data_ov013_02107eb0, 128, 0);
            a->mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            a->func_ov013_02102c84(5);
            a->mUnk_bd69 = 2;
            a->mUnk_bd60 = 30;
            a->mUnk_bd6e = 1;
            p = func_020b2118(0x30);
            if (p != 0) {
                p = func_ov013_02104e70(p, 12);
            }
            a->mUnk_bc34 = p;
            a->mUnk_bc38 = (u16 *) func_020b20e8(26);
            z = 0;
            MIi_CpuClear16(z, a->mUnk_bc38, 26);
            func_ov013_02100b00(a, a->mUnk_bc38);
            break;
        case 1:
            a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
            func_ov013_020ffaec(a);
            a->mUnk_bd6e = 2;
            break;
        case 2:
            if (a->mUnk_bd68 == 0) {
                if (--a->mUnk_bd60 == 0) {
                    a->mUnk_bd6e = 4;
                    *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 1;
                }
            }
            break;
        case 4:
            if (a->func_ov013_020ff9e4(b, c)) {
                *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 0;
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 11;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else {
                if (e != 0) {
                    *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 0;
                    if (func_ov013_02106fa0(a->mUnk_bc38, 12)) {
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50050));
                        a->mUnk_bd6e = 6;
                        a->mUnk_bd60 = 10;
                    } else {
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50052));
                        a->mUnk_bd6e = 5;
                    }
                }
                if (*OFFSET_PTR(u8, a->mUnk_bc34, 0x2b) != 0) {
                    func_ov013_02100b00(a, a->mUnk_bc38);
                }
            }
            break;
        case 5:
            if (a->func_ov013_020ff9e4(b, c)) {
                *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 0;
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 11;
                OFFSET_PTR(UnkStruct_ov013_020fcb10B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                y = 0;
                MIi_CpuClear16(y, a->mUnk_bc38, 26);
                ((UnkStruct_021048b0 *) a->mUnk_bc34)->func_ov013_02104df8();
                *OFFSET_PTR(u8, a->mUnk_bc34, 0x2a) = 1;
                func_ov013_02100b00(a, a->mUnk_bc38);
                a->func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
                a->mUnk_bd6e = 4;
            }
            break;
        case 6:
            if (--a->mUnk_bd60 == 0) {
                a->mUnk_bd68 = 1;
                a->mUnk_bd6e = 9;
            }
            break;
        case 9:
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                a->func_ov013_020fafb4(17);
            }
            break;
        case 11:
            if (a->mUnk_b600->mUnk_64 == 0 && a->mUnk_bd69 == 0) {
                p = a->mUnk_bc34;
                if (p != 0) {
                    func_ov013_02104e0c(p);
                    func_020b20cc(p);
                }
                a->mUnk_bc34 = 0;
                func_020b20b0(a->mUnk_bc38);
                a->mUnk_b678.func_ov013_02106840(1);
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                a->func_ov013_020fafb4(0);
            }
            break;
    }
    return 0;
}
