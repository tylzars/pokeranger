#pragma once

#include "types.h"

void DestroyElementsDownTo(u8 *array, u8 *end, u32 size, void (*destructor)(void *));
