#include "main/code_0205e7e0.h"
#include "main/code_0205e7f4.h"

const Unk0205d34cA data_020ddca8[19] = {{0x4000, 0}, {0x4004, 0}, {0x4006, 0}, {0x4008, 0}, {0x400b, 0},
                                        {0x4001, 1}, {0x4005, 1}, {0x4009, 1}, {0x400c, 1}, {0x4002, 2},
                                        {0x4003, 2}, {0x4007, 2}, {0x400a, 2}, {0x400d, 3}, {0x4011, 3},
                                        {0x4012, 3}, {0x400e, 4}, {0x4010, 4}, {0x400f, 5}};

#pragma thumb on

void func_0205e7f0(Unk0205e7f4 *a, u8 b) {
    a->mUnk_04 = b;
}

u8 func_0205e7ec(Unk0205e7f4 *a) {
    return a->mUnk_04;
}

const Unk0205d34cA *func_0205e7e4() {
    return data_020ddca8;
}

s32 func_0205e7e0() {
    return 19;
}
