#include "main/code_02005400.h"

#pragma thumb on

Unk02007048B *UnkStruct_020346f0::func_02005400(const char *b) {
    CachedDataFileRef *p = (CachedDataFileRef *) ((u8 *) this + 0x45c);
    if (p->mFile != 0) {
        return (Unk02007048B *) FindDataFileRefEntry(p, b);
    }
    return 0;
}
