#include "main/code_02020238.h"
#include "main/code_0201f8d4.h"
#include "main/code_0206fd84.h"

#pragma thumb on

s32 func_02020238(void *fade) {
    if (func_02020278(fade) != 0) {
        return 0;
    }
    return data_020f194c[0].mUnk_12 - data_020f194c[0].mUnk_10;
}
