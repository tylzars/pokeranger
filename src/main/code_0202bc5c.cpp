#include "main/code_0202bc5c.h"
#include "main/code_020878ac.h"
#include "main/code_020b6714.h"

#pragma thumb off

void func_0202bc5c(Unk0202ba08 *a, u32 b, void *c, s32 d, u32 e) {
    DC_FlushRange(c, e);
    if (a->mUnk_14 & 2) {
        b += 4;
    }
    switch (b) {
        case 0:
            func_020b6674(data_020f5008, 56, (s32) c, d, e);
            break;
        case 1:
            func_020b6674(data_020f5008, 57, (s32) c, d, e);
            break;
        case 2:
            func_020b6674(data_020f5008, 58, (s32) c, d, e);
            break;
        case 3:
            func_020b6674(data_020f5008, 59, (s32) c, d, e);
            break;
        case 4:
            func_020b6674(data_020f5008, 105, (s32) c, d, e);
            break;
        case 5:
            func_020b6674(data_020f5008, 106, (s32) c, d, e);
            break;
        case 6:
            func_020b6674(data_020f5008, 107, (s32) c, d, e);
            break;
        case 7:
            func_020b6674(data_020f5008, 108, (s32) c, d, e);
            break;
    }
}
