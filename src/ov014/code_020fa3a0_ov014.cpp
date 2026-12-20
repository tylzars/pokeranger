#include "ov014/code_020fa3a0_ov014.h"
#include "ov014/code_020faf70.h"
#include "ov014/code_020fbf08.h"
#include "ov014/code_020fbfe0.h"
#include "main/code_02074ad4.h"
#include "main/code_02097f74.h"
#include "main/code_0208de18.h"
#include "main/code_020201cc.h"
#include "main/code_020201a8.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_02029f5c.h"
#include "main/code_020147d4.h"

#pragma thumb on
void UnkStruct_020fc498::func_ov014_020fa3a0(signed char a) {
    mUnk_9c88 = a;
    mUnk_9c8a = 0;
    mUnk_9c84 = -1;
}

UnkStruct_0201e8d0B *UnkStruct_020fc498::func_ov014_020fa3c0() {
    s32 p;
    s32 q;
    switch (mUnk_9c8a) {
        case 0:
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_06));
            func_ov014_020fbfe0();
            func_ov014_020fbf08(mUnk_9c2c[mUnk_9c8c].mUnk_01);
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            func_02029f5c(mUnk_9bec, 0);
            func_02029f5c(mUnk_9bf0, 0);
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            if (func_ov014_020faf70(p, q) != 0) {
                func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                mUnk_8c.func_v2(37);
                mUnk_9c8a = 5;
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_02029f5c(mUnk_9bec, 1);
                    func_02029f5c(mUnk_9bf0, 1);
                    func_ov014_020fa3a0(0);
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *UnkStruct_020fc498::func_ov014_020fa50c() {
    s32 p;
    s32 q;
    switch (mUnk_9c8a) {
        case 0:
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_06));
            func_ov014_020fbfe0();
            func_ov014_020fbf08(mUnk_9c2c[mUnk_9c8c].mUnk_01);
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            if (func_ov014_020faf70(p, q) != 0) {
                func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                mUnk_8c.func_v2(37);
                mUnk_9c8a = 5;
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_ov014_020fa3a0(0);
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *UnkStruct_020fc498::func_ov014_020fa628() {
    s32 p;
    s32 q;
    switch (mUnk_9c8a) {
        case 0:
            func_ov014_020fb344(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_06));
            func_ov014_020fbfe0();
            func_ov014_020fbf08(mUnk_9c2c[mUnk_9c8c].mUnk_01);
            func_020202dc(this, 10);
            func_02020294(this, 10);
            mUnk_9c8a = 1;
            break;
        case 1:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    mUnk_9c8a = 2;
                }
            }
            break;
        case 2:
            if (func_ov014_020faf70(p, q) != 0) {
                func_0208df44(mUnk_9be8, 0, 2, 1, 0, 0);
                mUnk_8c.func_v2(37);
                mUnk_9c8a = 5;
            }
            break;
        case 5:
            if (mUnk_9be8->mUnk_64 == 0) {
                func_020201cc(this, 10);
                func_020201a8(this, 10);
                mUnk_9c8a = 6;
            }
            break;
        case 6:
            if (func_02020278(this) != 0) {
                if (func_0202025c(this) != 0) {
                    func_ov014_020fa3a0(0);
                }
            }
            break;
    }
    return 0;
}
#pragma thumb off
