#include "main/code_0202b9dc.h"

#pragma thumb off

void QueueBgDescChars(Bg *background, u32 bgNumber) {
    BgData *chars = background->mDesc->mChars;
    QueueBgChars(background, bgNumber, chars->mData, chars->mSize, 0);
}
