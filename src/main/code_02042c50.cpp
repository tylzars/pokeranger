#include "main/code_02042c50.h"

u8 UnkStruct_020346f0::GetHeightChangeChance() {
    s32 r = mUnk_4a0;
    if (r == 0) {
        return mUnk_4b8->mUnk_2c->mHeightChangeChance;
    } else if (r == 1) {
        return mUnk_4b8->mUnk_34->mHeightChangeChance;
    } else if (r == 2) {
        return mUnk_4b8->mUnk_30->mHeightChangeChance;
    }
    return mUnk_4b8->mUnk_34->mHeightChangeChance;
}
