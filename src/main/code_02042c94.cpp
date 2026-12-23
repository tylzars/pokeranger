#include "main/code_02042c94.h"
#include "main/code_02044ab4.h"

#pragma thumb on

int UnkStruct_020346f0::GetRandomHeight() {
    u32 kind = mKind;
    u32 base;
    u32 range;
    Unk02042c50B *record;

    if (kind == 0) {
        base = mRecord->mUnk_2c->mHeightBase;
        range = mRecord->mUnk_2c->mHeightRange;
    } else if (kind == 1) {
        base = mRecord->mUnk_34->mHeightBase;
        range = mRecord->mUnk_34->mHeightRange;
    } else if (kind - 2 <= 1) {
        record = mRecord->mUnk_30;
        base = record->mHeightBase;
        range = record->mHeightRange;
    }
    if (range != 0) {
        range = MapRandomBelow(range);
    }
    return (base + range) << 9;
}
