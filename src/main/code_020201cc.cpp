#include "main/code_020201cc.h"

#pragma thumb on

void StartMainScreenFadeToWhite(void *mgr, s32 frames) {
    func_02020378(mgr, 0, 2);
    func_02020388((s32) mgr, 0, 2, frames, 0);
}
