#include "main/code_0203bf48.h"
#include "main/code_0203bb40.h"
#include "main/code_0203bb8c.h"
#include "main/code_0203bb90.h"
#include "main/code_0203fd6c.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203bf48() {
    u16 b = 0;
    func_0203bb8c();
    func_0203bb40(&b);
    if (b == 0) {
        b = func_0203bb90();
    }
    if (b == 0) {
        b = 3;
    }
    if (mUnk_4a4 == 0x23 && b == 3) {
        b = 4;
    }
    func_0203fd6c(b);
}
