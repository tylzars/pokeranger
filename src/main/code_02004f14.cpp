#include "main/code_02004f14.h"
#include "main/code_02004f54.h"

#pragma thumb on

struct Unk02004f14A {
    u32 v;
    Unk02004f14A() {}
    ~Unk02004f14A() {}
};

void func_02004f14(Unk02003260A *a, int b) {
    Unk02004f14A c;
    if (b) {
        if ((*(const u16 *) &a->mUnk_41c & 0x300) <= 0) {
            a->mUnk_41c |= 0x100;
            a->mUnk_449 = 0;
        }
    } else {
        func_02004f54(a, 0);
    }
}
