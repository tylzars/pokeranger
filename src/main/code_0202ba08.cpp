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
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_BG0_CHARS, (s32) src, dest, size);
            break;
        case 1:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_BG1_CHARS, (s32) src, dest, size);
            break;
        case 2:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_BG2_CHARS, (s32) src, dest, size);
            break;
        case 3:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_MAIN_BG3_CHARS, (s32) src, dest, size);
            break;
        case 4:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_SUB_BG0_CHARS, (s32) src, dest, size);
            break;
        case 5:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_SUB_BG1_CHARS, (s32) src, dest, size);
            break;
        case 6:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_SUB_BG2_CHARS, (s32) src, dest, size);
            break;
        case 7:
            dest = offset + GetBlockOffset(background->mCharsBlock);
            QueueCallThreeArgs(gCallQueue, QUEUED_CALL_UPLOAD_SUB_BG3_CHARS, (s32) src, dest, size);
            break;
    }
}
