#pragma once

#include "types.h"

extern "C" void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*destructor)(void *));
