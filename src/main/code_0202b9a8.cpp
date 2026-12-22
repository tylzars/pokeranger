#include "main/code_0202b9a8.h"
#include "main/code_0202b644.h"
#include "main/code_0202b9dc.h"
#include "main/code_0202bbb0.h"

#pragma thumb off

void QueueBgDesc(Unk0202ba08 *background, u32 bgNumber, s32 tileX, s32 tileY) {
    QueueBgDescScreenMap(background, bgNumber, tileX, tileY);
    QueueBgDescChars(background, bgNumber);
    QueueBgDescPalette(background, bgNumber);
}
