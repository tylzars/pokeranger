#include "main/code_02042ab4.h"

s32 Pokemon::GetEffectHeight() {
    Unk0203f27cD *record = mRecord->mUnk_24;
    return (record->mUnk_07 + record->mUnk_06) << 9;
}
