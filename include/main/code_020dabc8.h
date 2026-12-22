#pragma once

#include "types.h"

u8 *ConstructArrayInBuffer(u8 *buffer, u32 count, u32 size, u32 header, void (*constructor)(void *),
                           void (*destructor)(void *));
