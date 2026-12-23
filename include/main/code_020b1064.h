#pragma once

#include "types.h"
#include "interrupt_control_4.h"

struct CallQueue;

extern CallQueue *gCallQueue;

extern void (*data_027c0000[22])(void);

OSIrqMask EnableIntrWithVBlank(OSIrqMask mask);
void func_020b1074(u32 mask, void (*handler)());
void func_020b10c0(void *unused);
void RunVBlankIntr();
void NopAfterVBlankIntr();
void NopAfterVBlankWait();
void func_020b117c(u32 *quotient, u32 *remainder);

extern void (*gVBlankCallback)();
