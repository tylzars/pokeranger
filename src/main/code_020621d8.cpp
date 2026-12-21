#include "main/code_020621d8.h"
#include "main/code_02029f5c.h"

#pragma thumb on

inline InfoHpGaugeObj::~InfoHpGaugeObj() {}

InfoHpGaugePointObj::~InfoHpGaugePointObj() {}

void func_02062218(Unk02063384 *a, s32 b) {
    a->mUnk_14c = b;
    if (a->mUnk_070 != 0) {
        if (a->mUnk_14c != 0) {
            func_02029f5c(a->mUnk_070, 0);
        } else {
            func_02029f5c(a->mUnk_070, 1);
        }
    }
}
