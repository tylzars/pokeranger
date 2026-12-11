#pragma once

#include "registers.h"
#include "types.h"
#include "file_archive_access_2.h"
#include "arm_fifo_messaging.h"

// callbacks declare fewer or different parameter types.
typedef void (*PXIFifoCallback)();

#ifdef __cplusplus
extern "C" {
#endif

void PXIi_HandlerRecvFifoNotEmpty(void);

#ifdef __cplusplus
}
#endif
