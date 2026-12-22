#include "microphone_sampling_2.h"
#include "code_020cdee0.h"

void MicGetResultCallback(u32 a, u32 b) {
    micWork.mCommonResult = a;
}
