#include "main/code_02097f28.h"

#pragma thumb on

static const u16 data_020dea88[16] = {
    0,      0x1000, 0x0100, 0x1100, 0x0010, 0x1010, 0x0110, 0x1110,
    0x0001, 0x1001, 0x0101, 0x1101, 0x0011, 0x1011, 0x0111, 0x1111,
};

s32 func_02097f28(s32 a) {
    return (data_020dea88[a & 15] << 16) | data_020dea88[(a & 0xff) >> 4];
}

#pragma thumb off
