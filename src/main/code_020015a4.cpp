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

Unk020011fc::Unk020011fc() : mUnk_04(data_020f10d8), mUnk_08(0), mUnk_0c(), mUnk_cc() {
    mUnk_146dc = 0;
    u32 b = (u32) func_020b20e8(0x6df60);
    b = b + (0x40 - (b & 0x3f));
    Unk020f500c *c = (Unk020f500c *) ::operator new(0xa8);
    if (c != 0) {
        c = func_020b7ee4(c, (void *) b, 0x6df40);
    }
    mUnk_00 = c;
    func_020b7e90(mUnk_00, (s32) data_020e41e0);
    Unk020f4fb4 *d = (Unk020f4fb4 *) ::operator new(0x18);
    if (d != 0) {
        d = func_020a6084(d);
    }
    mUnk_146d8 = d;
    func_0201e754((Unk0201e754 *) &data_020f18c8->mUnk_08);
    func_0201f15c((Unk0201f158 *) data_020f18c8);
    mUnk_146e4 = 1;
    mUnk_146e8 = 0;
}
