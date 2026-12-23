#include "main/code_0202ba08.h"
#include "main/code_0206fd84.h"
#include "main/code_020b6508.h"

#pragma thumb off

// Queues a copy of tile data into the character memory of a background on either screen.
void QueueBgChars(Bg *background, u32 bgNumber, void *src, u32 size, s32 offset) {
    s32 dest;

    DC_FlushRange(src, size);
    if (background->mFlags & BG_FLAG_SUB_SCREEN) {
        bgNumber += BG_SUB_BASE;
    }
    switch (bgNumber) {
        case 0:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 62, (s32) src, dest, size);
            break;
        case 1:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 63, (s32) src, dest, size);
            break;
        case 2:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 64, (s32) src, dest, size);
            break;
        case 3:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 65, (s32) src, dest, size);
            break;
        case 4:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 111, (s32) src, dest, size);
            break;
        case 5:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 112, (s32) src, dest, size);
            break;
        case 6:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 113, (s32) src, dest, size);
            break;
        case 7:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, 114, (s32) src, dest, size);
            break;
    }
}
