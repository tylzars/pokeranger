#include "main/code_0203bf48.h"
#include "main/code_0203bb40.h"
#include "main/code_0203bb8c.h"
#include "main/code_0203bb90.h"
#include "main/code_0203fd6c.h"

#pragma thumb on

// non-matching: regs: the movs at +0x6 and the strh at +0xa use r1, the add at +0x8 uses r0, not r2, r2, r1
void func_0203bf48(UnkStruct_020346f0 *a) {
    u16 b = 0;
    func_0203bb8c();
    func_0203bb40(a, &b);
    if (b == 0) {
        b = func_0203bb90(a);
    }
    if (b == 0) {
        b = 3;
    }
    if (a->mUnk_4a4 == 0x23 && b == 3) {
        b = 4;
    }
    func_0203fd6c(a, b);
}
