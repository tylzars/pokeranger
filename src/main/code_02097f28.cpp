#include "main/code_02097f28.h"

#pragma thumb on

s32 func_02097f28(s32 a) {
    return (data_020dea88[a & 15] << 16) | data_020dea88[(a & 0xff) >> 4];
}

#pragma thumb off
