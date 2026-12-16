#include "main/code_02044b58.h"
#include "main/code_020079b0.h"
#include "main/code_02007960.h"
#include "main/code_0200783c.h"
#include "main/code_020459a4.h"

#pragma thumb on

// non-matching: size, frame: the sum of the +0x214 offset and the second offset is saved at [sp, #4] and the +0x214
// offset alone at [sp, #8]; only the +0x214 offset, at [sp, #4], is saved there; 4 bytes smaller
void func_02044b58(Unk02044b58 *a, s32 b, s32 c, s32 d) {
    void *x;
    u8 *y;
    Unk02044b58E *p;
    u32 i;
    u32 n;

    a->mUnk_066 = b;
    y = a->mUnk_030 + b * 16 + (a->mUnk_000->mUnk_08[c].mUnk_00 << 2);
    x = a->mUnk_008[c];
    func_020079b0((Unk020079b0 *) &a->mUnk_214[c]);
    a->mUnk_214[c].mUnk_00 = x;
    a->mUnk_214[c].mUnk_04 = y;
    if (d != 0) {
        n = func_020459a4();
        p = &a->mUnk_214[c];
        func_02007960((Unk02007960 *) p);
        for (i = 0; i < n; i++) {
            func_0200783c((Unk0200783c *) p);
        }
    }
}
