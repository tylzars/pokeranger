#include "main/code_020201a8.h"
#include "main/code_02020378.h"
#include "main/code_02020388.h"

#pragma thumb on

void StartSubScreenFadeToWhite(void *mgr, s32 frames) {
    func_02020378(mgr, 1, 2);
    func_02020388((s32) mgr, 1, 2, frames, 0);
}
