#include "ov015/code_0210a210.h"
#include "ov015/code_0210a2f0.h"
#include "ov015/code_0210a338.h"
#include "ov015/code_0210a350.h"
#include "ov015/code_0210a484.h"
#include "ov015/code_0210a638.h"
#include "main/code_020b3b5c.h"
#include "callees_020ca000.h"
#include "ov015/code_02108400.h"

void func_ov015_0210a210(Unk0210a210 *param_1, void *param_2, u32 param_3, u32 param_4, u32 param_5) {
    Unk0210a210B *a = func_ov015_0210a484();
    param_1->mUnk_00.mUnk_00_0 = a[0].mUnk_00_0;
    param_1->mUnk_00.mUnk_00_8 = a[0].mUnk_00_8;
    param_1->mUnk_00.mUnk_00_12 = a[0].mUnk_00_12;
    param_1->mUnk_00.mUnk_00_16 = func_ov015_0210a338();
    param_1->mUnk_04.mUnk_00_0 = a[1].mUnk_00_0;
    param_1->mUnk_04.mUnk_00_8 = a[1].mUnk_00_8;
    param_1->mUnk_04.mUnk_00_12 = a[1].mUnk_00_12;
    param_1->mUnk_04.mUnk_00_16 = 0;
    param_1->mUnk_08 = param_5;
    param_1->mUnk_09 = param_4;
    param_1->mUnk_0a = GetCRC16(0, param_2, param_3);
    param_1->mUnk_0c_0 = func_ov015_0210a350();
    param_1->mUnk_0c_8 = param_3;
    if (param_3 != 0) {
        MI_CpuCopy8(param_2, (u8 *) param_1 + param_1->mUnk_0c_0, param_3);
    }
    func_ov015_0210a648(param_1);
    if (a[0].mUnk_00_12 == 1) {
        func_ov015_0210a2f0(param_1->mUnk_00.mUnk_00_16, param_3 + param_1->mUnk_0c_0 - 4, (u32 *) &param_1->mUnk_04);
    }
}
