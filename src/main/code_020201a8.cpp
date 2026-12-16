#include "main/code_020201a8.h"
#include "main/code_02020378.h"
#include "main/code_02020388.h"

#pragma thumb on

void func_020201a8(void *a, s32 b) {
    func_02020378(a, 1, 2);
    func_02020388((s32) a, 1, 2, b, 0);
}
