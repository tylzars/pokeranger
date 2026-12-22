#include "main/code_0202b61c.h"
#include "main/code_0202bbcc.h"

#pragma thumb off

void QueueBgPaletteWrapper(Unk0202ba08 *background, u32 bgNumber, void *src, u32 size) {
    QueueBgPalette(background, bgNumber, src, size);
}

void QueueBgCharsWrapper(Unk0202ba08 *background, u32 bgNumber, void *src, u32 size, s32 offset) {
    QueueBgChars(background, bgNumber, src, size, offset);
}
