#include "main/code_02042c50.h"

u8 UnkStruct_020346f0::GetHeightChangeChance() {
    s32 r = mKind;
    if (r == 0) {
        return mRecord->mUnk_2c->mHeightChangeChance;
    } else if (r == 1) {
        return mRecord->mUnk_34->mHeightChangeChance;
    } else if (r == 2) {
        return mRecord->mUnk_30->mHeightChangeChance;
    }
    return mRecord->mUnk_34->mHeightChangeChance;
}
