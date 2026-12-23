#include "main/code_02020294.h"
#include "main/code_020201a8.h"
#include "main/code_020201f0.h"
#include "main/code_02020388.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

// Fades the sub screen in, keeping its current fade mode.
void func_02020294(void *fade, s32 frames) {
    switch (data_020f194c[1].mUnk_00) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
            func_020201f0(fade, frames);
            break;
        case 2:
            StartSubScreenFadeToWhite(fade, frames);
            break;
    }
    func_02020388((s32) fade, 1, 1, frames, 0);
}
