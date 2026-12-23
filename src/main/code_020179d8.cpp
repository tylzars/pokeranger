#include "main/code_020179d8.h"

s32 FindPartnerIndex(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (IsPartnerMember(party, i)) {
            return i;
        }
    }
    return -1;
}

s32 func_020179d8(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017a30(party, i)) {
            return i;
        }
    }
    return -1;
}
