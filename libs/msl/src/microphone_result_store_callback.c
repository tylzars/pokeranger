#include "microphone_result_store_callback.h"
#include "microphone_sampling_requests.h"

void MicGetResultCallback(u32 result, u32 arg) {
    micWork.mCommonResult = result;
}
