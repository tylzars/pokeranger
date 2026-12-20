#include "ov015/code_0210a524.h"
#include "ov015/code_0210a638.h"
#include "ov015/code_02108400.h"

Unk0210a574 *func_ov015_0210a574() {
    return *(Unk0210a574 **) (func_ov015_0210a638() + 0x28);
}

void func_ov015_0210a568(u16 param_1) {
    *(u16 *) (func_ov015_0210a638() + 0xc) = param_1;
}

u32 func_ov015_0210a558() {
    return *(u32 *) (func_ov015_0210a638() + 0x14);
}

void func_ov015_0210a54c(u32 param_1) {
    *(u32 *) (func_ov015_0210a638() + 0x14) = param_1;
}

void func_ov015_0210a540(u32 param_1) {
    *(u32 *) (func_ov015_0210a638() + 0x18) = param_1;
}

void func_ov015_0210a534(u32 param_1) {
    *(u32 *) (func_ov015_0210a638() + 0x20) = param_1;
}

u8 *func_ov015_0210a524() {
    return func_ov015_0210a638() + 0x90;
}
