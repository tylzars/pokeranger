#pragma once

#include "types.h"
#include "registers.h"

typedef u32 OSIrqMask;

typedef struct OSIrqCallbackInfo {
    /* 00 */ void (*mFunc)(u32);
    /* 04 */ u32 mEnable;
    /* 08 */ u32 mArg;
} OSIrqCallbackInfo;

// The interrupt check word and the end of the stacks, from the start of the data TCM.
#define IRQ_CHECK_FLAGS (*OFFSET_PTR(u32, &OSi_IrqThreadQueue, 0x3ff8))
#define DTCM_STACKS_END OFFSET_PTR(u8, &OSi_IrqThreadQueue, 0x3f80)

#ifdef __cplusplus
extern "C" {
#endif

void OSi_IrqTimer3(void);
void OSi_IrqTimer2(void);
void OSi_IrqTimer1(void);
void OSi_IrqTimer0(void);
void OSi_IrqDma3(void);
void OSi_IrqDma2(void);
void OSi_IrqDma1(void);
void IrqDma0(void);
void OSi_IrqCallback(int index);
u32 OS_EnableInterrupts(void);
void NopOsIrq(void);
OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
OSIrqMask OS_SetIrqMask(OSIrqMask intr);
void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg);
void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg);
extern void (*OS_IRQTable[22])(void);
void OS_SetIrqFunction(OSIrqMask intrBit, void (*function)(u32));
void ClearThreadWakeBits(void);

#ifdef __cplusplus
}
#endif

// The threads waiting for an interrupt, one bit each; it is also the start of the data TCM.
extern u32 OSi_IrqThreadQueue;
extern OSIrqCallbackInfo OSi_IrqCallbackInfo[8];
