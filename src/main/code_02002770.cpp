#include "main/code_02002770.h"
#include "main/code_020027b8.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209af3c.h"

#pragma thumb on

void func_02002770(void *a, Unk02002708 *b, s32 c) {
    func_02002708(a, b);
    if (c < 0x8000) {
        if (data_020f475c != 0) {
            b->mUnk_474 = (Unk0209b118 *) func_0209b2a4((Unk0209b1a4 *) data_020f475c, c, (Unk02003260A *) b, 0);
        }
    } else {
        b->mUnk_468 = (Unk02002708B *) func_020027b8(a, c);
    }
}
