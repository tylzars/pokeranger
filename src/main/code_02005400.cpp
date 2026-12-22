#include "main/code_02005400.h"

#pragma thumb on

u8 *func_02005400(UnkStruct_020346f0 *a, const char *b) {
    Unk02064420 *p = (Unk02064420 *) ((u8 *) a + 0x45c);
    if (p->mUnk_00 != 0) {
        return func_02064420(p, b);
    }
    return 0;
}
