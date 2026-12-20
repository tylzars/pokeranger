#include "ov014/code_020fbfe0.h"
#include "main/code_0202b708.h"
#include "main/code_02097f74.h"
#include "registers.h"
#include "ov014/code_020fc080.h"
#include "ov014/code_020fa3a0_ov014.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

#pragma thumb on
void UnkStruct_020fc498::func_ov014_020fbfe0() {
    func_0202b708((Unk0202ba08 *) &mUnk_9b10, mUnk_9b8c, 2, 0, 0);
    reg_G2_BG2OFS = 0;
    func_ov014_020fb494(func_02097f74(data_020f474c, 18, mUnk_9c2c[mUnk_9c8c].mUnk_04));
}

void UnkStruct_020fc498::func_ov014_020fc03c() {
    func_0202b708((Unk0202ba08 *) &mUnk_9b10, mUnk_9b88, 2, 0, 0);
    if (data_020f18ac->mUnk_0001 == 0) {
        reg_G2_BG2OFS = 212;
    } else {
        reg_G2_BG2OFS = 0;
    }
}
#pragma thumb off
