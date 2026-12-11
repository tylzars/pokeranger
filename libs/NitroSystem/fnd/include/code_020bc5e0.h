#pragma once

#include "types.h"
#include "heap_frame_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

NNSFndHeapHandle NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);

#ifdef __cplusplus
}
#endif
