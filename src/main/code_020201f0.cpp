#include "main/code_020201f0.h"
#include "main/code_02020378.h"
#include "main/code_02020388.h"

#pragma thumb on

void func_02020214(void *fade, s32 frames) {
    func_02020378(fade, 0, 1);
    func_02020388((s32) fade, 0, 2, frames, 0);
}

void func_020201f0(void *fade, s32 frames) {
    func_02020378(fade, 1, 1);
    func_02020388((s32) fade, 1, 2, frames, 0);
}
