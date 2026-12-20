#include "main/code_02090a4c.h"
#include "main/code_02090a0c.h"
#include "main/code_020b63a0.h"
#include "main/code_020f4730.h"

#pragma thumb off

// non-matching: regs: the byte at +0x32 is loaded into r1 and the table pointer into r2 before each mla (r2 and r1 in
// the other order); the loads at +0xa4 and +0xa8 use r3 and r5 where r5 and r3 sit; r5/ip/lr and ip/lr are swapped
// after +0xcc
void func_02090a4c(Unk02090a0c *a, s32 b) {
    u32 c;
    b = b << 1;
    c = b >> 9;
    if (c < 14) {
        a->mUnk_32 = 0;
    } else if (c < 20) {
        a->mUnk_32 = 1;
    } else if (c < 32) {
        a->mUnk_32 = 2;
    } else {
        a->mUnk_32 = 3;
    }
    func_02090a0c(a, b);
    a->mUnk_20 = func_020b63b8(&data_020f4730->mUnk_04[a->mUnk_32]);
    a->mUnk_22 = func_020b63a0(&data_020f4730->mUnk_04[a->mUnk_32]);
    a->mUnk_24 = ((s64) a->mUnk_10 * (data_020f4730->mUnk_34[a->mUnk_32].mUnk_00 << 5) + 0x800) >> 12;
    a->mUnk_28 = ((s64) a->mUnk_14 * (data_020f4730->mUnk_34[a->mUnk_32].mUnk_01 << 5) + 0x800) >> 12;
    a->mUnk_30_0 = data_020f4730->mUnk_34[a->mUnk_32].mUnk_02;
    a->mUnk_30_4 = data_020f4730->mUnk_34[a->mUnk_32].mUnk_03;
    a->mUnk_2c = (0x1000 << a->mUnk_30_0) >> 4;
    a->mUnk_2e = -(0x1000 << a->mUnk_30_4) >> 4;
}
