#include "main/code_0202b61c.h"
#include "main/code_0202bbcc.h"

#pragma thumb off

void QueueBgPaletteWrapper(Bg *background, u32 bgNumber, void *src, u32 size) {
    QueueBgPalette(background, bgNumber, src, size);
}

void QueueBgCharsWrapper(Bg *background, u32 bgNumber, void *src, u32 size, s32 offset) {
    QueueBgChars(background, bgNumber, src, size, offset);
}
