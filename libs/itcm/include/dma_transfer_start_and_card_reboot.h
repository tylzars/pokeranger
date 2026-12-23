#pragma once

#include "types.h"
#include "registers.h"

#ifdef __cplusplus
extern "C" {
#endif

void ReadCardBlocksToBuffer(u32 src, u32 dst, s32 size);
void ReadHeaderAndTwoRegionsFromCard(void);
void WaitForResetThenReadCardAndBoot(void);
void StartDmaTransferAndChannel0DummyWithoutIrqDisable(u32 channelIndex, u32 source, u32 destination, u32 control);
void StartDmaTransferAndChannel0Dummy(u32 channelIndex, u32 source, u32 destination, u32 control);
void StartDmaTransfer(u32 channelIndex, const void *source, u32 destination, u32 control);

#ifdef __cplusplus
}
#endif
