#pragma once

#include "types.h"
#include "interrupt_control_4.h"

struct CallQueue;

extern CallQueue *gCallQueue;

extern void (*data_027c0000[22])(void);

OSIrqMask EnableIntrWithVBlank(OSIrqMask mask);
void SetIntrHandler(u32 mask, void (*handler)());
void InitVBlankIntr(void *unused);
void RunVBlankIntr();
void NopAfterVBlankIntr();
void NopAfterVBlankWait();
void GetDivideResults(u32 *quotient, u32 *remainder);

extern void (*gVBlankCallback)();
