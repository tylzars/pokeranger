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
void Pokemon::SetGroundEffectLevel(int level) {
    if (IsLargeSize() != FALSE) {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, 0xc1, this, level);
    } else if (IsSmallSize() != FALSE) {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, 0xbf, this, level);
    } else {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, 0xc0, this, level);
    }
}

void Pokemon::SpawnGroundEffect() {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle handle;
    SetVec(&position, forX->x, 0, forZ->z);
    SpawnPlainEffect(&handle, this, 0x21, &position, NULL, NULL, 0xffff);
}

void Pokemon::SpawnEffectBelow(EffectHandle *outHandle) {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    Vec3 direction;
    EffectHandle handle;
    SetVec(&position, forX->x, 0, forZ->z);
    SetVec(&direction, 0, 0, 1);
    SpawnPlainEffect(&handle, this, 0xc3, &position, NULL, &direction, 0xffff);
    outHandle->mEmitter = handle.mEmitter;
    outHandle->mSerial = handle.mSerial;
}

void Pokemon::SpawnFacingRecordEffect() {
    if (IsDeoxysOtherThanN() == FALSE) {
        Vec3 position;
        EffectHandle handle;
        position = GetFacingPointPosition(GetFacing());
        SpawnPlainEffect(&handle, this, mRecord->mAttackParams->mEffectId, &position, NULL, NULL, 0xffff);
    }
}

void Pokemon::SpawnFadeOutEffect() {
    Vec3 *forX = GetPosition();
    Vec3 *forY = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle handle;
    SetVec(&position, forX->x, forY->y, forZ->z + 1);
    SpawnPlainEffect(&handle, this, 0x68, &position, NULL, NULL, 0xffff);
}
