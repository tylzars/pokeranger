#include "microphone_sampling_2.h"

extern MICWork micWork;

void MicGetResultCallback(u32 a, u32 b) {
    micWork.mCommonResult = a;
}
