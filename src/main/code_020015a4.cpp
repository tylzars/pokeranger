#include "main/code_020015a4.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
#include "main/code_02006e80.h"
#include "main/code_020b20e8.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a604c.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_020346f0.h"

#pragma thumb on

// non-matching: size: cmp r0, #0 and beq.n at +0x1a vs no cmp or beq.n; 4 bytes larger
Unk020011fc *func_020015a4(Unk020011fc *a) {
    a->mUnk_04 = data_020f10d8;
    a->mUnk_08 = 0;
    func_02001960(&a->mUnk_0c);
    new (&a->mUnk_cc) UnkStruct_0201ea2c();
    a->mUnk_146dc = 0;
    u32 b = (u32) func_020b20e8(0x6df60);
    b = b + (0x40 - (b & 0x3f));
    Unk020f500c *c = (Unk020f500c *) func_020b2118(0xa8);
    if (c != 0) {
        c = func_020b7ee4(c, (void *) b, 0x6df40);
    }
    a->mUnk_00 = c;
    func_020b7e90(a->mUnk_00, (s32) data_020e41e0);
    Unk020f4fb4 *d = (Unk020f4fb4 *) func_020b2118(0x18);
    if (d != 0) {
        d = func_020a6084(d);
    }
    a->mUnk_146d8 = d;
    func_0201e754((Unk0201e754 *) &data_020f18c8->mUnk_08);
    func_0201f15c((Unk0201f158 *) data_020f18c8);
    a->mUnk_146e4 = 1;
    a->mUnk_146e8 = 0;
    return a;
}
