#pragma once

#include "types.h"
#include "main/code_0202ba08.h"

void QueueBgCharsWrapper(Bg *background, u32 bgNumber, void *src, u32 size, s32 offset);
void QueueBgPaletteWrapper(Bg *background, u32 bgNumber, void *src, u32 size);
