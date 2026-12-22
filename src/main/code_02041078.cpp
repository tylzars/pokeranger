#include "main/code_02041078.h"

Vec3 UnkStruct_020346f0::GetFacingPointOffset(u32 facing) {
    Vec3 offset;
    Unk0203f27cE *record;
    switch (facing) {
        case 0:
        case 1:
            offset.x = mUnk_4b8->mUnk_28->mUnk_0c[facing].mUnk_00 << 9;
            offset.y = mUnk_4b8->mUnk_28->mUnk_0c[facing].mUnk_01 << 9;
            offset.z = mUnk_4b8->mUnk_28->mUnk_0c[facing].mUnk_02 << 9;
            break;
        case 2:
            record = mUnk_4b8->mUnk_28;
            offset.x = -record->mUnk_0c[1].mUnk_00 << 9;
            offset.y = record->mUnk_0c[1].mUnk_01 << 9;
            offset.z = record->mUnk_0c[1].mUnk_02 << 9;
            break;
        case 3:
            record = mUnk_4b8->mUnk_28;
            offset.x = -record->mUnk_0c[0].mUnk_00 << 9;
            offset.y = record->mUnk_0c[0].mUnk_01 << 9;
            offset.z = record->mUnk_0c[0].mUnk_02 << 9;
            break;
    }
    return offset;
}
