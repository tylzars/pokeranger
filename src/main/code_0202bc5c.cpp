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
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG0_SCREEN_MAP, src, dest, size);
            break;
        case 1:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG1_SCREEN_MAP, src, dest, size);
            break;
        case 2:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG2_SCREEN_MAP, src, dest, size);
            break;
        case 3:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG3_SCREEN_MAP, src, dest, size);
            break;
        case 4:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG0_SCREEN_MAP, src, dest, size);
            break;
        case 5:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG1_SCREEN_MAP, src, dest, size);
            break;
        case 6:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG2_SCREEN_MAP, src, dest, size);
            break;
        case 7:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG3_SCREEN_MAP, src, dest, size);
            break;
    }
}
