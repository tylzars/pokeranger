#include "main/code_02002e4c.h"
#include "main/code_02002e6c.h"

#pragma thumb on

void func_02002e4c(CharacterMgr *a) {
    Unk02003260A *p = a->mUnk_1c;
    while (p != 0) {
        func_02002e6c(a, p);
        p = p->mUnk_37c;
    }
}
