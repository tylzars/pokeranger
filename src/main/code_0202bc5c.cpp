#include "main/code_0202bc5c.h"
#include "main/code_0206fd84.h"
#include "main/code_020b6508.h"

#pragma thumb off

void QueueBgScreenMap(Unk0202ba08 *background, u32 bgNumber, void *src, s32 dest, u32 size) {
    DC_FlushRange(src, size);
    if (background->mFlags & BG_FLAG_SUB_SCREEN) {
        bgNumber += BG_SUB_BASE;
    }
    switch (bgNumber) {
        case 0:
            func_020b6674(data_020f5008, 56, (s32) src, dest, size);
            break;
        case 1:
            func_020b6674(data_020f5008, 57, (s32) src, dest, size);
            break;
        case 2:
            func_020b6674(data_020f5008, 58, (s32) src, dest, size);
            break;
        case 3:
            func_020b6674(data_020f5008, 59, (s32) src, dest, size);
            break;
        case 4:
            func_020b6674(data_020f5008, 105, (s32) src, dest, size);
            break;
        case 5:
            func_020b6674(data_020f5008, 106, (s32) src, dest, size);
            break;
        case 6:
            func_020b6674(data_020f5008, 107, (s32) src, dest, size);
            break;
        case 7:
            func_020b6674(data_020f5008, 108, (s32) src, dest, size);
            break;
    }
}
