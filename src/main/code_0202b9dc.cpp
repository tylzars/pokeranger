#include "main/code_0202b9dc.h"

#pragma thumb off

void QueueBgDescChars(Unk0202ba08 *background, u32 bgNumber) {
    BgData *chars = background->mDesc->mChars;
    QueueBgChars(background, bgNumber, chars->mData, chars->mSize, 0);
}
