#pragma once

#include "types.h"

void DestroyArrayElements(void *array, u32 count, u32 size, void (*destructor)(void *));
