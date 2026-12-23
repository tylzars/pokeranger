#include "main/code_02017b34.h"
#include "main/code_02003260.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

UnkStruct_02007bc4 *GetMemberCharacter(Party *party, u32 index) {
    if (IsCharacterHandleValid((u8 *) &party->mMembers[index] + 4)) {
        return party->mMembers[index].mCharacter.mUnk_00;
    }
    return NULL;
}

UnkStruct_02007bc4 *GetPlayerCharacter(Party *party) {
    u32 i = 0;
    u32 count = party->mMemberCount;
    for (; i < count; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            if (IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4)) {
                return party->mMembers[i].mCharacter.mUnk_00;
            }
            return NULL;
        }
    }
    return NULL;
}
