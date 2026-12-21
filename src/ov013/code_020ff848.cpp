#include "ov013/code_020ff848.h"
#include "ov013/code_020fa000.h"
#include "main/code_020b6714.h"
#include "main/code_02074ad4.h"
#include "code_020c39b8.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
void func_ov013_020ff940(UnkStruct_021033d4 *a) {
    switch (a->mUnk_bd68) {
        case 1:
            a->mUnk_bd64 -= 10;
            if (a->mUnk_bd64 < 0) {
                a->mUnk_bd64 += 0x200;
            }
            if (a->mUnk_bd64 <= 0x100) {
                a->mUnk_bd64 = 0x100;
                a->mUnk_bd68 = 0;
            }
            a->mUnk_bd64 &= 0x1ff;
            func_020b66c8(data_020f5008, 0x60, 0, a->mUnk_bd64);
            break;
        case 2:
            a->mUnk_bd64 -= 10;
            if (a->mUnk_bd64 <= 0) {
                a->mUnk_bd64 = 0;
                a->mUnk_bd68 = 0;
            }
            a->mUnk_bd64 &= 0x1ff;
            func_020b66c8(data_020f5008, 0x60, 0, a->mUnk_bd64);
            break;
    }
}

void func_ov013_020ff89c(UnkStruct_021033d4 *a) {
    switch (a->mUnk_bd69) {
        case 1:
            a->mUnk_bd66 = (a->mUnk_bd66 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x7f, a->mUnk_bd66, 0);
            func_020b66c8(data_020f5008, 0x80, a->mUnk_bd66, 0);
            if (a->mUnk_bd66 == 0x100) {
                a->mUnk_bd69 = 0;
            }
            break;
        case 2:
            a->mUnk_bd66 = (a->mUnk_bd66 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x7f, a->mUnk_bd66, 0);
            func_020b66c8(data_020f5008, 0x80, a->mUnk_bd66, 0);
            if (a->mUnk_bd66 == 0) {
                a->mUnk_bd69 = 0;
            }
            break;
    }
    a->func_ov013_020fa758();
}

void func_ov013_020ff848(UnkStruct_021033d4 *a) {
    s32 b = a->mUnk_bd6b;
    s32 c = a->mUnk_bd6a;
    if (c > b) {
        a->mUnk_bd6a = c - 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, a->mUnk_bd6a, 16 - a->mUnk_bd6a);
    } else if (c < b) {
        a->mUnk_bd6a = c + 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, a->mUnk_bd6a, 16 - a->mUnk_bd6a);
    }
}
#pragma thumb off
