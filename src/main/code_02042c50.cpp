#include "main/code_02042c50.h"

u8 UnkStruct_020346f0::GetHeightChangeChance() {
    s32 kind = mKind;
    if (kind == 0) {
        return mRecord->mUnk_2c->mHeightChangeChance;
    } else if (kind == 1) {
        return mRecord->mUnk_34->mHeightChangeChance;
    } else if (kind == 2) {
        return mRecord->mUnk_30->mHeightChangeChance;
    }
    return mRecord->mUnk_34->mHeightChangeChance;
}
