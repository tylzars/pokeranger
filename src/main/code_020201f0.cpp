#include "main/code_020201f0.h"
#include "main/code_02020378.h"
#include "main/code_02020388.h"

#pragma thumb on

void func_02020214(void *a, s32 b) {
    func_02020378(a, 0, 1);
    func_02020388((s32) a, 0, 2, b, 0);
}

void func_020201f0(void *a, s32 b) {
    func_02020378(a, 1, 1);
    func_02020388((s32) a, 1, 2, b, 0);
}
