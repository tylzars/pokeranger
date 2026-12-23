#pragma once

#include "types.h"

extern "C" void __cxa_vec_ctor(void *array, u32 count, u32 size, void (*constructor)(void *),
                               void (*destructor)(void *));
