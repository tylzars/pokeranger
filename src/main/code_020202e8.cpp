#include "main/code_020202e8.h"
#include "main/code_02007558.h"
#include "main/code_0202004c.h"
#include "main/code_020b63a0.h"
#include "main/code_0201f8d4.h"
#include "main/code_02020378.h"
#include "main/code_02020388.h"

#pragma thumb on

void func_0202036c(void *a, s16 b) {
    ((Unk0202004c *) &data_020f194c)[0].mUnk_14 = b;
}

void func_02020360(void *a, s16 b) {
    ((Unk0202004c *) &data_020f194c)[1].mUnk_14 = b;
}

void func_020202e8(void *a, s32 b, s32 c) {
    switch (data_020f194c.mUnk_00) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            func_02020378(a, 0, 1);
            break;
        case 4:
            func_02020378(a, 0, 2);
            break;
    }
    func_02020388((s32) a, 0, 1, b, c);
    if (func_020b63b8(&data_020f191c) != 0) {
        func_020b6468((Unk02007558 *) &data_020f191c);
    }
    if (func_020b63b8(&data_020f1934) != 0) {
        func_020b6468((Unk02007558 *) &data_020f1934);
    }
}
