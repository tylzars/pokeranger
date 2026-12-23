#include "main/code_02017b34.h"
#include "main/code_02003260.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

UnkStruct_02007bc4 *func_02017b74(Unk02017a30 *party, u32 index) {
    if (IsCharacterHandleValid((u8 *) &party->mUnk_24[index] + 4)) {
        return party->mUnk_24[index].mUnk_04.mUnk_00;
    }
    return NULL;
}

UnkStruct_02007bc4 *func_02017b34(Unk02017a30 *party) {
    u32 i = 0;
    u32 count = party->mUnk_20;
    for (; i < count; i++) {
        if (party->mUnk_24[i].mUnk_00 == 2) {
            if (IsCharacterHandleValid((u8 *) &party->mUnk_24[i] + 4)) {
                return party->mUnk_24[i].mUnk_04.mUnk_00;
            }
            return NULL;
        }
    }
    return NULL;
}
