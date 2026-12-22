#include "main/code_0202bbb0.h"
#include "main/code_0202bbcc.h"

#pragma thumb off

void QueueBgDescPalette(Unk0202ba08 *background, u32 bgNumber) {
    BgData *palette = background->mDesc->mPalette;
    QueueBgPalette(background, bgNumber, palette->mData, palette->mSize);
}
