#include "main/code_02064580.h"
#include "main/code_02064634.h"
#include "main/code_020646b4.h"
#include "main/code_020b20e8.h"
#include "main/code_020d580c.h"
#include "main/code_02096248.h"

#pragma thumb on

Unk0206450c *func_02064580(UnkStruct_02064648 *a, u32 b, s32 c) {
    Unk0206450c *p = (Unk0206450c *) ::operator new(0x54);
    if (p != 0) {
        p = func_0206473c(p, b, c);
    }
    if ((a->mUnk_04 & 4) != 0) {
        p->mUnk_52 = p->mUnk_52 | 4;
    }
    func_02064634(a, p);
    return p;
}

Unk0206450c *func_020645c8(UnkStruct_02064648 *a, const char *b) {
    Unk0206450c *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_04) {
        if (p->mUnk_48 != 0 && func_020d580c(p->mUnk_48, b) == 0) {
            p->mUnk_50 = p->mUnk_50 + 1;
            return p;
        }
    }
    p = (Unk0206450c *) ::operator new(0x54);
    if (p != 0) {
        p = func_0206477c(p, b);
    }
    if ((a->mUnk_04 & 4) != 0) {
        p->mUnk_52 = p->mUnk_52 | 4;
    }
    func_02064634(a, p);
    return p;
}

#pragma thumb off
