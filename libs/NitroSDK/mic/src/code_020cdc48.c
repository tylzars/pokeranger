#include "code_020cdc48.h"
#include "arm_fifo_messaging.h"

s32 SendMicCommand(u32 samplingType) {
    return PXI_SendWordByFifo(9, samplingType | 0x03004000, 0) >= 0 ? 1 : 0;
}
