#include "main/code_02017fd0.h"
#include "main/code_02007818.h"

void ResetPartyMember(Unk02017fd0 *member) {
    member->mUnk_00 = 0;
    SetCharacterHandle(&member->mUnk_04, 0);
    member->mUnk_0c = 0;
    member->mUnk_0e = 0;
    member->mUnk_10 = 0;
    member->mUnk_14 = 0;
    member->mUnk_1c = 0;
    member->mUnk_20 = 0;
    member->mUnk_24 = member->mUnk_28 = member->mUnk_2c = 0;
    member->mUnk_30 = 1;
    member->mUnk_32 = 0;
    member->mUnk_31 = 0;
}
