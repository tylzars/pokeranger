#include "main/code_020071b0.h"
#include "main/code_02007354.h"

#pragma thumb off

void Unk02007354::vfunc_0c() {}

s32 func_020071b4(s32 a) {
    if (func_020b4c78(a) != 0) {
        while (1) {
            if (data_020f1894 == 0) {
                break;
            }
            func_02007354(data_020f1894);
        }
        data_020f1894 = 0;
        return 1;
    }
    return 0;
}
