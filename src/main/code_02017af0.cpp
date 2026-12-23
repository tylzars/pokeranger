#include "main/code_02017af0.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

static inline UnkStruct_02007bc4 *func_02017b74_inline(Unk02017a30 *a, u32 b) {
    if (IsCharacterHandleValid((u8 *) &a->mUnk_24[b] + 4)) {
        return a->mUnk_24[b].mUnk_04.mUnk_00;
    }
    return NULL;
}

s32 func_02017af0(Unk02017a30 *party, Unk02003260A *character) {
    u32 i;
    for (i = 0; i < party->mUnk_20; i++) {
        if (func_02017b74_inline(party, i) == character) {
            return i;
        }
    }
    return -1;
}
