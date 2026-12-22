#include "main/code_0209aaf8.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201c968.h"

#pragma thumb on

BOOL func_0209ab90(u32 bgIndex) {
    switch (bgIndex) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 8:
            return TRUE;
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            return FALSE;
        default:
            return TRUE;
    }
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

Unk020b5214B **func_0209ab3c(u32 bgIndex, u32 size) {
    switch (bgIndex) {
        case 0:
        case 1:
        case 2:
        case 3:
            return (Unk020b5214B **) func_0201c9b8(data_020f18bc, bgIndex, size, 0x20);
        case 4:
        case 5:
        case 6:
        case 7:
            return (Unk020b5214B **) func_0201c9a8(data_020f18bc, bgIndex - 4, size, 0x20);
        case 8:
        case 9:
        default:
            return 0;
    }
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_0209aaf8(u32 bgIndex, Unk020b5214B **block) {
    switch (bgIndex) {
        case 0:
        case 1:
        case 2:
        case 3:
            func_0201c970(data_020f18bc, block);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            func_0201c968(data_020f18bc, block);
            break;
        case 8:
        case 9:
            break;
    }
}

#pragma thumb off
#pragma thumb on
