#include "ov013/code_020ff848.h"
#include "ov013/code_020fa000.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "code_020c39b8.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02102fd0.h"
#include "ov013/code_020fa3a0_ov013.h"

#pragma thumb on
void ModeCommu::func_ov013_020ff940() {
    switch (mUnk_bd68) {
        case 1:
            mUnk_bd64 -= 10;
            if (mUnk_bd64 < 0) {
                mUnk_bd64 += 0x200;
            }
            if (mUnk_bd64 <= 0x100) {
                mUnk_bd64 = 0x100;
                mUnk_bd68 = 0;
            }
            mUnk_bd64 &= 0x1ff;
            func_020b66c8(data_020f5008, 0x60, 0, mUnk_bd64);
            break;
        case 2:
            mUnk_bd64 -= 10;
            if (mUnk_bd64 <= 0) {
                mUnk_bd64 = 0;
                mUnk_bd68 = 0;
            }
            mUnk_bd64 &= 0x1ff;
            func_020b66c8(data_020f5008, 0x60, 0, mUnk_bd64);
            break;
    }
}

void ModeCommu::func_ov013_020ff89c() {
    switch (mUnk_bd69) {
        case 1:
            mUnk_bd66 = (mUnk_bd66 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x7f, mUnk_bd66, 0);
            func_020b66c8(data_020f5008, 0x80, mUnk_bd66, 0);
            if (mUnk_bd66 == 0x100) {
                mUnk_bd69 = 0;
            }
            break;
        case 2:
            mUnk_bd66 = (mUnk_bd66 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x7f, mUnk_bd66, 0);
            func_020b66c8(data_020f5008, 0x80, mUnk_bd66, 0);
            if (mUnk_bd66 == 0) {
                mUnk_bd69 = 0;
            }
            break;
    }
    func_ov013_020fa758();
}

void ModeCommu::func_ov013_020ff848() {
    s32 b = mUnk_bd6b;
    s32 c = mUnk_bd6a;
    if (c > b) {
        mUnk_bd6a = c - 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mUnk_bd6a, 16 - mUnk_bd6a);
    } else if (c < b) {
        mUnk_bd6a = c + 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mUnk_bd6a, 16 - mUnk_bd6a);
    }
}
#pragma thumb off
