#include "main/code_02017af0.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

static inline UnkStruct_02007bc4 *func_02017b74_inline(Party *a, u32 b) {
    if (IsCharacterHandleValid((u8 *) &a->mMembers[b] + 4)) {
        return a->mMembers[b].mCharacter.mUnk_00;
    }
    return NULL;
}

s32 FindMemberIndex(Party *party, Unk02003260A *character) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017b74_inline(party, i) == character) {
            return i;
        }
    }
    return -1;
}
