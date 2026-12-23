#pragma once

#include "types.h"
#include "registers.h"
#include "arm_fifo_messaging.h"

#define ACCESS_FLAG_INITIALIZED 0x1
#define ACCESS_FLAG_REQUEST_SETUP_STARTED 0x2
#define ACCESS_FLAG_BUSY 0x4
#define ACCESS_FLAG_TASK_PENDING 0x8
#define ACCESS_FLAG_WAKE_WORKER 0x10
#define ACCESS_FLAG_REQUEST_PENDING 0x20
#define ACCESS_FLAG_STOP_REQUESTED 0x40
#define CARD_PXI_TAG 0xb
#define CARD_PULLOUT_PXI_TAG 0xe
#define CARD_PULLOUT_MESSAGE 0x11
#define CARD_IRQ_MASK 0x80000
#define CARD_OWNER_NONE (-3)

typedef u32 (*CARDPulledOutCallback)(void);

#ifdef __cplusplus
extern "C" {
#endif

void CARDi_SendtoPxi(u32 data, u32 wait);
void CARD_TerminateForPulledOut(void);
void CARDi_PulledOutCallback(u32 tag, u32 data);
void CARD_InitPulledOutCallback(void);

#ifdef __cplusplus
}
#endif
