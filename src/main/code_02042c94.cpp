#include "main/code_02042c94.h"
#include "main/code_02044ab4.h"

#pragma thumb on

int UnkStruct_020346f0::GetRandomHeight() {
    u32 kind = mUnk_4a0;
    u32 base;
    u32 range;
    Unk02042c50B *record;

    if (kind == 0) {
        base = mUnk_4b8->mUnk_2c->mHeightBase;
        range = mUnk_4b8->mUnk_2c->mHeightRange;
    } else if (kind == 1) {
        base = mUnk_4b8->mUnk_34->mHeightBase;
        range = mUnk_4b8->mUnk_34->mHeightRange;
    } else if (kind - 2 <= 1) {
        record = mUnk_4b8->mUnk_30;
        base = record->mHeightBase;
        range = record->mHeightRange;
    }
    if (range != 0) {
        range = func_02044ab4(range);
    }
    return (base + range) << 9;
}
