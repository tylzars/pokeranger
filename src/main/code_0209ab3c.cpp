#include "main/code_0209ab3c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201ce4c.h"

#pragma thumb on

Unk020b5214B **func_0209ab3c(u32 a, u32 b) {
    switch (a) {
        case 0:
        case 1:
        case 2:
        case 3:
            return (Unk020b5214B **) func_0201c9b8(data_020f18bc, a, b, 0x20);
        case 4:
        case 5:
        case 6:
        case 7:
            return (Unk020b5214B **) func_0201c9a8(data_020f18bc, a - 4, b, 0x20);
        case 8:
        case 9:
        default:
            return 0;
    }
}

#pragma thumb off
