#include "main/code_02005400.h"

#pragma thumb on

u8 *UnkStruct_020346f0::func_02005400(const char *b) {
    Unk02064420 *p = (Unk02064420 *) ((u8 *) this + 0x45c);
    if (p->mFile != 0) {
        return FindDataFileRefEntry(p, b);
    }
    return 0;
}
