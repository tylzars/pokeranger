#include "main/code_02022f98.h"
#include "main/code_02023760.h"
#include "main/code_02020478.h"
#include "main/code_020621d8.h"
#include "main/code_0206fd84.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02047210.h"

#pragma thumb off

void func_02022ffc(CaptureLine *a) {
    if (a->mUnk_4c80 != 0) {
        if (a->mUnk_4c81 != 0) {
            func_02020788(a);
            UnkStruct_020f44bc_2 *p = data_020f44bc->mUnk_6f2c;
            if (p != 0) {
                p->vfunc_37();
            }
            a->mUnk_4c88 = a->mUnk_4c84;
            a->mUnk_4c8c = a->mUnk_4c86;
            a->mUnk_4c90 = 0;
        }
        if (a->mUnk_1000 >= 0) {
            func_020205ac(a, a->mUnk_4c84, a->mUnk_4c86);
        }
    } else if (a->mUnk_4c82 != 0) {
        UnkStruct_020f44bc_2 *p = data_020f44bc->mUnk_6f2c;
        if (p != 0) {
            p->vfunc_38();
        }
        if (a->mUnk_4c83 != 0) {
            func_02020764(a);
        }
        func_02020550(a);
    }
    if (a->mUnk_1000 >= 0) {
        data_020f4724->mUnk_0b4.mUnk_130 = 2;
        if (data_020f4724->mUnk_208.mUnk_60 != -1) {
            data_020f4724->mUnk_208.mUnk_61 = 3;
        }
    } else {
        data_020f4724->mUnk_0b4.mUnk_130 = 3;
        if (data_020f4724->mUnk_208.mUnk_60 != -1) {
            data_020f4724->mUnk_208.mUnk_61 = 1;
        }
    }
}

void func_02022f98(CaptureLine *a) {
    if (a->mUnk_e2c0 != 0) {
        a->mUnk_e2c0 = a->mUnk_e2c0 - 1;
        s32 t = a->mUnk_e2c0 >> 2;
        QueueCallTwoArgs(gCallQueue, 0x5d, t, t);
    } else {
        QueueCallTwoArgs(gCallQueue, 0x5d, 0, 0);
    }
}
