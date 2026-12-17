#pragma once

#include "types.h"
#include "registers.h"
#include "main/unk_types.h"
#include "main/code_020b6714.h"
#include "code_020c5b4c.h"
#include "interrupt_control_9.h"
#include "code_020c2078.h"

extern "C" {
u32 OS_EnableInterrupts(void);
}

extern Unk020b6714 *data_020f5008;
void func_020b6524();

extern void (*data_027c0000[22])(void);

OSIrqMask func_020b1064(OSIrqMask a);
void func_020b1074(u32 a, void (*b)());
void func_020b10c0(void *a);
void func_020b1118();
void func_020b1174();
void func_020b1178();
void func_020b117c(u32 *a, u32 *b);
