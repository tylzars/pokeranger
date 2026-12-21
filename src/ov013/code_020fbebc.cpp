#include "ov013/code_020fbebc.h"
#include "ov013/code_02102570.h"
#include "main/code_0208de18.h"
#include "main/code_02074ad4.h"
#include "main/code_02097f74.h"
#include "main/code_02001af4.h"
#include "main/code_0208eb20.h"
#include "main/code_0208e938.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208f5ec.h"
#include "main/code_0208fcd0.h"
#include "code_020c39b8.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_020fa598.h"
#include "main/code_0201dba4.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fb840.h"
#include "ov013/code_020faeec.h"
#include "ov013/code_020ffa38.h"
#include "ov013/code_021004f0.h"
#include "ov013/code_02100cc0.h"
#include "ov013/code_02101a54.h"
#include "ov013/code_02101b54.h"
#include "ov015/code_02108400.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
static inline void func_ov013_020fbebc_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & 0xffffc0ff) | (a << 8);
    if (b) {
        t |= 0x2000;
    }
    reg_G2_WININ = t;
}

static inline void func_ov013_020fbebc_inline2(s32 a, BOOL b) {
    u32 t = (reg_G2_WINOUT & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WINOUT = t;
}

UnkStruct_0201e8d0B *func_ov013_020fbebc(UnkStruct_021033d4 *a, s32 b, s32 c) {
    s32 r;
    func_ov013_02101c38(a, 0x80, 0x6e);
    func_ov013_02101b54(a);
    switch (a->mUnk_bd6e) {
        case 0:
            if (func_ov015_02108cec()) {
                if (func_ov015_02108d40()) {
                    a->func_ov013_02102ee8(data_ov013_02107ef8, 0x80, 0);
                    a->mUnk_bd68 = 2;
                    a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003c));
                    func_ov013_02102964(a, 2);
                    func_ov013_020fff18(a, 13, 0);
                    a->mUnk_bd69 = 2;
                    reg_G2_WIN1H = 0x10f0;
                    reg_G2_WIN1V = 0x50c0;
                    func_ov013_020fbebc_inline(0x1d, TRUE);
                    func_ov013_020fbebc_inline2(0x1f, TRUE);
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    func_ov013_02101ff8(a, 0xd5003b, 0x80, 0x6e - a->mUnk_bd64, 3);
                    a->mUnk_bd60 = 30;
                    a->mUnk_bd6e = 1;
                }
            } else {
                a->mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (a->mUnk_bd60 == 30) {
                func_ov013_02100648(a, 0);
            }
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r = 0;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (--a->mUnk_bd60 == 0) {
                a->mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov015_02108cec() == 0) {
                a->mUnk_bd68 = 1;
                a->mUnk_bd6e = 18;
            } else if (a->func_ov013_020ff9e4(b, c)) {
                func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                a->mUnk_bd6e = 10;
                OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(a->mUnk_b5f8, b, c)) {
                    func_0208df44(a->mUnk_b5f8, 0, 2, 1, 0, 0);
                    a->mUnk_bd6e = 5;
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x1d);
                }
            }
            break;
        case 5:
            if (a->mUnk_b5f8->mUnk_64 == 0) {
                a->mUnk_bd6e = 8;
                a->func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003e));
                reg_G2_WIN0H = 0x18e8;
                reg_G2_WIN0V = 0x548f;
                reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
                func_ov013_020fbebc_inline2(0x1f, TRUE);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, -8);
                func_0208ee58(&a->mUnk_b540, 0x1b, 0x80, 0x7d, 30, 0);
                if (a->mUnk_b540.mUnk_48[0] != 0) {
                    func_0208f600(a->mUnk_b540.mUnk_48[0], 90, 0x7d);
                }
                if (a->mUnk_b540.mUnk_48[1] != 0) {
                    func_0208f600(a->mUnk_b540.mUnk_48[1], 160, 0x7d);
                }
                func_ov013_02100cc0(a);
                a->mUnk_bd80 = -1;
            }
            break;
        case 18:
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (a->mUnk_bd68 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98(a);
                a->func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                a->mUnk_bd68 = 2;
                a->mUnk_bd60 = 30;
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                a->mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(a, func_02097f74(data_020f474c, 0x11, 0xd5004a));
            a->mUnk_bd6e = 20;
            break;
        case 20:
            if (a->mUnk_bd68 == 0) {
                if (a->mUnk_bd60 != 0) {
                    a->mUnk_bd60--;
                } else if (a->func_ov013_020ff9e4(b, c)) {
                    func_0208df44(a->mUnk_b600, 0, 2, 1, 0, 0);
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = 1;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = 1;
                    }
                    a->mUnk_bd6e = 21;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    OFFSET_PTR(Unk021033d4B, a, 0x8c)->func_v2(0x20);
                    a->mUnk_bd68 = 1;
                    if (a->mUnk_bd66 != 0x100) {
                        a->mUnk_bd69 = 1;
                    }
                    a->mUnk_bd6e = 21;
                }
            }
            break;
        case 8:
            if (a->mUnk_bd80 == -1) {
                if (func_ov015_02108cec() == 0) {
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                    func_0208e938(&a->mUnk_b540, 0, 6, 6, 2, 10, 5);
                    a->mUnk_bd68 = 1;
                    a->mUnk_bd6e = 18;
                } else {
                    a->func_ov013_020fac8c();
                }
            } else if (func_0208e8e8(&a->mUnk_b540) == 0) {
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                if (a->mUnk_bd80 == 0) {
                    a->mUnk_bd6e = 9;
                    a->mUnk_bd68 = 1;
                    a->mUnk_bd69 = 1;
                } else {
                    a->mUnk_bd6e = 10;
                }
            }
            break;
        case 9:
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98(a);
                a->func_ov013_020fafb4(15);
            }
            break;
        case 10:
            if (a->mUnk_b600->mUnk_64 == 0 && func_0208e8e8(&a->mUnk_b540) == 0) {
                if (a->mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                a->mUnk_bd68 = 1;
                a->mUnk_bd69 = 1;
                a->mUnk_bd6e = 11;
            }
            break;
        case 11:
        case 21:
            r = 0x50 - a->mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (a->mUnk_bd68 == 0 && a->mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98(a);
                func_ov013_020faeec(a);
            }
            break;
    }
    return 0;
}
#pragma thumb off
