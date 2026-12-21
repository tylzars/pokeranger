#include "ov013/code_020fb840.h"
#include "main/code_0208de18.h"
#include "main/code_02001afc.h"
#include "main/code_02074ad4.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_020201f0.h"
#include "main/code_02001af4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "code_020c833c.h"
#include "code_020c39b8.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_020fa598.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020faeec.h"
#include "ov013/code_020faf54.h"
#include "ov013/code_020ffa38.h"
#include "ov013/code_021004f0.h"
#include "ov013/code_021019e4.h"
#include "ov013/code_02101b54.h"
#include "ov015/code_02108400.h"
#include "main/code_02001418.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
static inline void func_ov013_020fb840_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *func_ov013_020fb840(UnkStruct_021033d4 *a, s32 b, s32 c) {
    vu16 z;
    s32 i;
    u16 *p;
    Unk020194b0 *g;
    Unk020f18ac *q;
    u32 n;
    func_ov013_02101bc8(a);
    func_ov013_02101b94(a);
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            func_ov013_021055fc(&a->mUnk_bc18, 1);
            a->func_ov013_02102ee8(data_ov013_02107ec8, 0x80, 0);
            a->mUnk_bd68 = 2;
            a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50042));
            a->func_ov013_02102c84(4);
            func_ov013_020ffc40(a, 0);
            a->mUnk_bd69 = 2;
            func_ov013_02101c6c(a);
            func_ov013_02101d70(a);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fb840_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            a->mUnk_bd60 = 30;
            a->mUnk_bd6e = 1;
            break;
        case 1:
            if (a->mUnk_bd68 == 0) {
                if (--a->mUnk_bd60 == 0) {
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v2(0x85);
                    z = 0;
                    MIi_CpuClear16(z, a->mUnk_bc5c, 4);
                    n = data_020f18ac->mUnk_0010;
                    g = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
                    p = &g->mUnk_002;
                    for (i = 0; p[i] != 0; i++) {
                        ((u16 *) a->mUnk_bc5c)[i] = p[i];
                    }
                    for (i = 0; i < 8; i++) {
                        ((u16 *) ((u8 *) a->mUnk_bc5c + 24))[7 - i] = n % 10 + 48;
                        n = n / 10;
                    }
                    func_ov015_02108df8(a->mUnk_bc5c, 4, 1);
                    a->mUnk_bd60 = 0xe10;
                    a->mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (func_ov015_02108d70()) {
                OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                func_ov013_021055fc(&a->mUnk_bc18, 7);
                a->func_ov013_02101878(0xd50015);
                func_02015294(data_020f18ac);
                a->mUnk_bd6e = 12;
            } else {
                if (--a->mUnk_bd60 == 0 || !func_ov015_02108cec()) {
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                    a->mUnk_bd6e = 18;
                    a->mUnk_bd68 = 1;
                    func_ov013_021055fc(&a->mUnk_bc18, 8);
                }
            }
            break;
        case 12:
            a->mUnk_bd98 = (Unk020f18ac *) func_020b2118(0x260c);
            func_0201579c(data_020f18ac, a->mUnk_bd98);
            i = func_02001dd8(data_020f187c, a->mUnk_bd98, 0x260c, 0, 1);
            switch (i) {
                case 3:
                case 4:
                case 5:
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    func_ov013_020faf54(a);
                    break;
                default:
                    a->mUnk_bd6e = 14;
                    break;
            }
            break;
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    func_ov015_02108df8(a->mUnk_bc5c, 4, 2);
                    a->mUnk_bd6e = 15;
                    a->mUnk_bd60 = 0xe10;
                    break;
                case 3:
                case 4:
                case 5:
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    func_ov013_020faf54(a);
                    break;
            }
            break;
        case 15:
            if (func_ov015_02108d70()) {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                i = func_02001f54(data_020f187c, a->mUnk_bd98, 0);
                switch (i) {
                    case 3:
                    case 4:
                    case 5:
                        OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                        func_ov013_020faf54(a);
                        break;
                    default:
                        if (a->mUnk_bd98 != 0) {
                            func_020b20cc(a->mUnk_bd98);
                            a->mUnk_bd98 = 0;
                        }
                        a->mUnk_bd60 = 30;
                        a->mUnk_bd6e = 10;
                        break;
                }
            } else {
                if (--a->mUnk_bd60 == 0) {
                    OFFSET_PTR(Unk021033d4B, a, 0x9c)->func_v4(0);
                    if (a->mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    q = (Unk020f18ac *) func_020b2118(0x56e0);
                    if (func_02001f94(data_020f187c, q, 0x260c, 0) == 0) {
                        func_02015730(data_020f18ac, q);
                    }
                    func_020b20cc(q);
                    a->mUnk_bd6e = 18;
                    a->mUnk_bd68 = 1;
                }
            }
            break;
        case 18:
            if (a->mUnk_bd68 == 0) {
                a->func_ov013_02101a1c();
                a->func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                a->mUnk_bd68 = 2;
                a->mUnk_bd60 = 30;
                a->mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(a, func_02097f74(data_020f474c, 0x11, 0xd50049));
            a->func_ov013_02100398((u16 *) data_ov013_02107060);
            a->mUnk_bd6e = 20;
            break;
        case 20:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    if (--a->mUnk_bd60 == 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (a->func_ov013_020ff9e4(b, c)) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                        a->mUnk_bd68 = 1;
                        a->mUnk_bd69 = 1;
                        a->mUnk_bd6e = 11;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        a->mUnk_bd68 = 1;
                        a->mUnk_bd69 = 1;
                        a->mUnk_bd6e = 11;
                    }
                }
            }
            break;
        case 10:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    if (a->mUnk_bd60 == 30) {
                        a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50043));
                    }
                    if (--a->mUnk_bd60 != 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (a->func_ov013_020ff9e4(b, c)) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                        func_02020214(a, 60);
                        func_020201f0(a, 60);
                        a->func_v85(60);
                        a->mUnk_bd6e = 21;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                        func_02020214(a, 60);
                        func_020201f0(a, 60);
                        a->func_v85(60);
                        a->mUnk_bd6e = 21;
                    }
                }
            }
            break;
        case 11:
            if (a->mUnk_b600->mUnk_64 == 0 && a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                a->func_ov013_02101a1c();
                func_ov013_021019e4(a);
                func_ov013_020faeec(a);
            }
            break;
        case 21:
            if (a->mUnk_b600->mUnk_64 == 0) {
                if (func_02020278(a)) {
                    if (func_0202025c(a)) {
                        return data_020f18fc;
                    }
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
