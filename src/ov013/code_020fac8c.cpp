#include "ov013/code_020fac8c.h"
#include "main/code_02001af4.h"
#include "main/code_02074ad4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea70.h"
#include "main/code_0208eac8.h"
#include "main/code_0208e938.h"
#include "main/code_0208eb20.h"
#include "code_020c39b8.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "main/code_020756c4.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_021033d4::func_ov013_020faeac() {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff);
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
}

void UnkStruct_021033d4::func_ov013_020fade4(s32 a, s32 b, s32 c, s32 d, s32 e) {
    reg_G2_WIN0H = ((b << 8) & 0xff00) | (d & 0xff);
    reg_G2_WIN0V = ((c << 8) & 0xff00) | (e & 0xff);
    reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
    u32 t = (reg_G2_WINOUT & ~0x3f) | 0x1d;
    t |= 0x20;
    reg_G2_WINOUT = t;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, -8);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (a != 0) {
        func_0208ee58(&mUnk_b540, 26, 128, 104, 30, 0);
        mUnk_bd80 = -1;
    }
}

// non-matching: regs, order: the load of mUnk_bd80 follows the movs/mvns pair for -1 and goes to r0; it comes first and
// goes to r1
s32 UnkStruct_021033d4::func_ov013_020fac8c() {
    s32 r;
    if (func_0208e8bc(&mUnk_b540) && mUnk_bd80 == (r = -1)) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70(&mUnk_b540, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        } else if (data_020e50e0 == 1 && mUnk_b540.mUnk_6c == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                if (func_0208eac8(&mUnk_b540, 14) != -1) {
                    r = 14;
                } else {
                    r = 35;
                }
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                if (func_0208eac8(&mUnk_b540, 15) != -1) {
                    r = 15;
                } else {
                    r = 36;
                }
            }
        }
        switch (r) {
            case 14:
            case 35:
                ((UnkStruct_020b7ac8 *) ((u8 *) this + 0x8c))->func_v2(33);
                func_0208e938(&mUnk_b540, (s8) (u8) r, 6, 6, 2, 10, 5);
                mUnk_bd80 = 0;
                return 1;
            case 15:
            case 36:
                ((UnkStruct_020b7ac8 *) ((u8 *) this + 0x8c))->func_v2(32);
                func_0208e938(&mUnk_b540, (s8) (u8) r, 6, 6, 2, 10, 5);
                mUnk_bd80 = 1;
                return 1;
        }
    }
    return 0;
}
