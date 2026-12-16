#include "main/code_02095ff4.h"

#pragma thumb off

Unk02095ff4B *func_02095ff4(Unk02095ff4 *p) {
    s32 i;
    Unk02095ff4B *e = p->mUnk_1a3c;
    for (i = 0; i < 128; e++, i++) {
        if (e->mUnk_04 == 0) {
            return e;
        }
    }
    return 0;
}

Unk02095ff4C *func_0209602c(Unk02095ff4 *p) {
    s32 i;
    Unk02095ff4C *e = p->mUnk_0a3c;
    for (i = 0; i < 128; e++, i++) {
        if (e->mUnk_00 == 0) {
            return e;
        }
    }
    return 0;
}
