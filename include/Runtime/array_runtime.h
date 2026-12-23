#pragma once

#include "types.h"

extern void (*gTerminateHandler)(void);

extern "C" void CallTerminateHandler(void);
void DefaultTerminateHandler(void);
extern "C" void __cxa_vec_delete(void *array, u32 size, u32 header, void (*destructor)(void *));
