#include "ov015/code_0210a354.h"
#include "ov015/code_0210a638.h"
#include "ov015/unk_types.h"

u8 *func_ov015_0210a474() {
    return func_ov015_0210a638() + 0x78;
}

u32 func_ov015_0210a458(void *param_1) {
    u32 a = 0;
    for (u32 i = 0; i < 4; i++) {
        ((u8 *) &a)[i] = ((u8 *) param_1 + i)[2];
    }
    return a;
}

s16 func_ov015_0210a438(void *param_1) {
    u16 a = 0;
    for (u32 i = 0; i < 2; i++) {
        ((u8 *) &a)[i] = ((u8 *) param_1)[i];
    }
    return a;
}

void func_ov015_0210a410(u32 param_1, u32 *param_2, u32 *param_3) {
    *param_2 = param_1 % 10000;
    *param_3 = param_1 / 10000 % 10000;
}

u16 *func_ov015_0210a354(u32 param_1) {
    u32 a;
    u32 b;
    func_ov015_0210a410(param_1, &a, &b);
    data_ov015_0210a828[0] = a / 1000 + 48;
    a %= 1000;
    data_ov015_0210a828[1] = a / 100 + 48;
    a %= 100;
    data_ov015_0210a828[2] = a / 10 + 48;
    a %= 10;
    data_ov015_0210a828[3] = a + 48;
    data_ov015_0210a828[4] = 44;
    data_ov015_0210a828[5] = b / 1000 + 48;
    b %= 1000;
    data_ov015_0210a828[6] = b / 100 + 48;
    b %= 100;
    data_ov015_0210a828[7] = b / 10 + 48;
    b %= 10;
    data_ov015_0210a828[8] = b + 48;
    data_ov015_0210a828[9] = 0;
    return data_ov015_0210a828;
}
