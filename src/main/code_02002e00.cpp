#include "main/code_02002e00.h"
#include "main/code_02003260.h"
#include "main/code_02005c60.h"

void func_02002e00(void *a, Unk02003260A *b) {
    ControlWait *r;
    if (b != 0) {
        func_02002e6c(a, b);
        r = new (gCharacterMgr) ControlWait;
        b->mUnk_464 = r;
        b->mUnk_418 &= ~2;
    }
}
