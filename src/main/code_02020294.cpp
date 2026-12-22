#include "main/code_02020294.h"
#include "main/code_020201a8.h"
#include "main/code_020201f0.h"
#include "main/code_02020388.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

void func_02020294(void *a, s32 b) {
    switch (data_020f194c[1].mUnk_00) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
            func_020201f0(a, b);
            break;
        case 2:
            func_020201a8(a, b);
            break;
    }
    func_02020388((s32) a, 1, 1, b, 0);
}
