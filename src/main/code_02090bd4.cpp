#include "main/code_02090bd4.h"
#include "main/code_02090bfc.h"

#pragma thumb off

// non-matching: regs: the mul at +0x14 is mul r1, r0, r4 and the lsr at +0x18 reads r1; mul r0, r4, r0 and lsr r0, r0
void func_02090bd4(Unk02090bd4 *a, s32 b) {
    a->mUnk_31 = (u32) (func_02090bfc() * b) >> 5;
}
