#include "main/code_02002770.h"
#include "main/code_020027b8.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209af3c.h"

#pragma thumb on

void func_02002770(CharacterMgr *a, Unk02003260A *b, s32 c) {
    func_02002708(a, b);
    if (c < 0x8000) {
        if (data_020f475c != 0) {
            b->mUnk_474 = func_0209b2a4((Unk0209b1a4 *) data_020f475c, c, b, 0);
        }
    } else {
        b->mUnk_468 = func_020027b8(a, c);
    }
}
