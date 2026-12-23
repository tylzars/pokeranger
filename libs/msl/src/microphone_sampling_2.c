#include "microphone_sampling_2.h"
#include "code_020cdc48.h"

void MicGetResultCallback(u32 result, u32 arg) {
    micWork.mCommonResult = result;
}
