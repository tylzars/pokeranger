#pragma once

#include "types.h"

extern void (*gTerminateHandler)(void);

extern "C" void CallTerminateHandler(void);
void DefaultTerminateHandler(void);
extern "C" void __cxa_vec_delete(void *a, u32 b, u32 c, void (*d)(void *));
