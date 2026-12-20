#include "ov015/code_0210a1e0.h"
#include "ov015/code_0210a2f0.h"
#include "ov015/code_0210a484.h"
#include "ov015/code_02108400.h"

struct Unk0210a1e0 {
    u32 mUnk_00_0 : 12;
    u32 mUnk_00_12 : 4;
    u32 mUnk_00_16 : 16;
    u32 mUnk_04[2];
    u32 mUnk_0c_0 : 8;
    u32 mUnk_0c_8 : 24;
    u32 mUnk_10[1];
};

void func_ov015_0210a1e0(Unk0210a1e0 *param_1) {
    func_ov015_0210a484();
    if (param_1->mUnk_00_12 == 1) {
        u32 a = func_ov015_0210a2f0(param_1->mUnk_00_16, 12, param_1->mUnk_04);
        func_ov015_0210a2f0(a, param_1->mUnk_0c_0 + param_1->mUnk_0c_8 - 16, param_1->mUnk_10);
    }
}
