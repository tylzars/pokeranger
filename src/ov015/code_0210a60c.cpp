#include "ov015/code_0210a60c.h"
#include "ov015/code_0210a638.h"

void func_ov015_0210a61c(u8 param_1) {
    *func_ov015_0210a638() = param_1;
}

u8 func_ov015_0210a60c() {
    return *(func_ov015_0210a638() + 1);
}
