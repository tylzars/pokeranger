#include "interrupt_control_9.h"
#include "interrupt_control_4.h"

void OS_SetIrqFunction(u32 intrBit, void (*function)(u32)) {
    s32 i;
    OSIrqCallbackInfo *info;

    for (i = 0; i < 22; i++, intrBit >>= 1) {
        if ((intrBit & 1) != 0) {
            info = 0;
            if (i >= 8 && i <= 11) {
                info = &OSi_IrqCallbackInfo[i - 8];
            } else if (i >= 3 && i <= 6) {
                info = &OSi_IrqCallbackInfo[i + 1];
            } else {
                ((void (**)(u32)) data_027c0004)[i] = function;
            }
            if (info != 0) {
                info->mFunc = function;
                info->mArg = 0;
                info->mEnable = 1;
            }
        }
    }
}
