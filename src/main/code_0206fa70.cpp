#include "main/code_0206fa70.h"
#include "main/code_02048acc.h"
#include "main/code_0206e29c.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

s32 func_0206fab8(Unk0206fa94 *a) {
    if (a->mUnk_04 != 0) {
        a->mUnk_04 = a->mUnk_04 - 1;
        return 1;
    }
    return 0;
}

void func_0206fa94(Unk0206fa94 *a) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (func_0206fc5c(&a->mUnk_08[i]) != 0) {
            a->mUnk_04 = a->mUnk_04 + 1;
        }
    }
}

Unk02048accE::Unk02048accE() {
    data_020f4720 = mUnk_00;
    MI_CpuFill8(this, 0, 12);
}

Unk02048accE::~Unk02048accE() {
    data_020f4720 = 0;
}
