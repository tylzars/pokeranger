#include "main/code_0202bc5c.h"
#include "main/code_0206fd84.h"
#include "main/code_020b6508.h"

#pragma thumb off

void QueueBgScreenMap(Bg *background, u32 bgNumber, void *src, s32 dest, u32 size) {
    DC_FlushRange(src, size);
    if (background->mFlags & BG_FLAG_SUB_SCREEN) {
        bgNumber += BG_SUB_BASE;
    }
    switch (bgNumber) {
        case 0:
            QueueCallThreeArgs(gCallQueue, 56, (s32) src, dest, size);
            break;
        case 1:
            QueueCallThreeArgs(gCallQueue, 57, (s32) src, dest, size);
            break;
        case 2:
            QueueCallThreeArgs(gCallQueue, 58, (s32) src, dest, size);
            break;
        case 3:
            QueueCallThreeArgs(gCallQueue, 59, (s32) src, dest, size);
            break;
        case 4:
            QueueCallThreeArgs(gCallQueue, 105, (s32) src, dest, size);
            break;
        case 5:
            QueueCallThreeArgs(gCallQueue, 106, (s32) src, dest, size);
            break;
        case 6:
            QueueCallThreeArgs(gCallQueue, 107, (s32) src, dest, size);
            break;
        case 7:
            QueueCallThreeArgs(gCallQueue, 108, (s32) src, dest, size);
            break;
    }
}
