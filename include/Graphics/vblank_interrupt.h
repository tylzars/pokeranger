#pragma once

#include "types.h"
#include "interrupt_callbacks_and_enable_mask.h"

struct CallQueue;

extern CallQueue *gCallQueue;

OSIrqMask EnableIntrWithVBlank(OSIrqMask mask);
void SetIntrHandler(u32 mask, void (*handler)());
void InitVBlankIntr(s32 *unused);
void RunVBlankIntr();
void NopAfterVBlankIntr();
void NopAfterVBlankWait();
void GetDivideResults(u32 *quotient, u32 *remainder);

extern void (*gVBlankCallback)();
