#include "main/code_02017a30.h"

s32 IsPartnerMember(Party *party, u32 index) {
    if (index < party->mMemberCount) {
        s32 isMatch = 0;
        if (party->mMembers[index].mKind == PARTY_MEMBER_POKEMON) {
            if (party->mMembers[index].mUnk_0e == 0xff00) {
                isMatch = 1;
            }
        }
        return isMatch;
    }
    return FALSE;
}

s32 func_02017a30(Party *party, u32 index) {
    if (index < party->mMemberCount) {
        s32 isMatch = 0;
        if (party->mMembers[index].mKind == PARTY_MEMBER_POKEMON) {
            if (party->mMembers[index].mUnk_0e == 0xff02) {
                isMatch = 1;
            }
        }
        return isMatch;
    }
    return FALSE;
}
