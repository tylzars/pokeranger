#pragma once

#include "types.h"

extern "C" void *__cxa_vec_new(u32 count, u32 size, u32 header, void (*constructor)(void *),
                               void (*destructor)(void *));
