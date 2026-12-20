#include "ov015/code_0210a5d4.h"
#include "ov015/code_0210a638.h"

void func_ov015_0210a5e4(u8 param_1) {
    *(func_ov015_0210a638() + 2) = param_1;
}

u32 func_ov015_0210a5d4() {
    return *(func_ov015_0210a638() + 3);
}
