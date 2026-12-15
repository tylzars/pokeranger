#include "main/code_02002e00.h"
#include "main/code_02003260.h"

void func_02002e00(void *a, Unk02002e6cB *b) {
    Unk02003260B *r;
    if (b != 0) {
        func_02002e6c(a, b);
        r = func_02003878(data_020f1884);
        if (r != 0) {
            *(const void **) r = data_020e48a8;
            r->mUnk_04 = 1;
            *(const void **) r = data_020e485c;
        }
        b->mUnk_464 = (Unk02002e6cA *) r;
        b->mUnk_418 &= ~2;
    }
}
