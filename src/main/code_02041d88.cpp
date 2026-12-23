#include "main/code_02041d88.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fdf4.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02042d84.h"
#include "main/code_0206b98c.h"
#include "main/code_02047210.h"

#pragma thumb on

// Passes the fade level on to the ground effect.
void UnkStruct_020346f0::SetGroundEffectLevel(int level) {
    if (IsLargeSize() != 0) {
        SetEffectAlphaMaxByIdOwner(&mUnk_2f8->mUnk_19b0, 0xc1, this, level);
    } else if (IsSmallSize() != 0) {
        SetEffectAlphaMaxByIdOwner(&mUnk_2f8->mUnk_19b0, 0xbf, this, level);
    } else {
        SetEffectAlphaMaxByIdOwner(&mUnk_2f8->mUnk_19b0, 0xc0, this, level);
    }
}

void UnkStruct_020346f0::func_02041e98() {
    Vec3 *forX = vfunc_76();
    Vec3 *forZ = vfunc_76();
    Vec3 position;
    Unk0206a318C handle;
    SetVec(&position, forX->x, 0, forZ->z);
    SpawnPlainEffect(&handle, this, 0x21, &position, NULL, NULL, 0xffff);
}

void UnkStruct_020346f0::SpawnEffectBelow(Unk0206a318C *outHandle) {
    Vec3 *forX = vfunc_76();
    Vec3 *forZ = vfunc_76();
    Vec3 position;
    Vec3 direction;
    Unk0206a318C handle;
    SetVec(&position, forX->x, 0, forZ->z);
    SetVec(&direction, 0, 0, 1);
    SpawnPlainEffect(&handle, this, 0xc3, &position, NULL, &direction, 0xffff);
    outHandle->mUnk_00 = handle.mUnk_00;
    outHandle->mUnk_04 = handle.mUnk_04;
}

void UnkStruct_020346f0::SpawnFacingRecordEffect() {
    if (func_0203fdf4() == 0) {
        Vec3 position;
        Unk0206a318C handle;
        position = GetFacingPointPosition(GetFacing());
        SpawnPlainEffect(&handle, this, mRecord->mUnk_28->mEffectId, &position, NULL, NULL, 0xffff);
    }
}

void UnkStruct_020346f0::func_02041d88() {
    Vec3 *forX = vfunc_76();
    Vec3 *forY = vfunc_76();
    Vec3 *forZ = vfunc_76();
    Vec3 position;
    Unk0206a318C handle;
    SetVec(&position, forX->x, forY->y, forZ->z + 1);
    SpawnPlainEffect(&handle, this, 0x68, &position, NULL, NULL, 0xffff);
}
