#include "main/code_0206d444.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RefreshEffectScale(EffectControl *effect) {
    s32 sizeX;
    s32 sizeY;
    s32 sizeZ;
    if (effect->mEffectScaleX == 0x1000) {
        sizeX = effect->mSizeX;
    } else {
        sizeX = MUL_FIXED12_ROUNDED(effect->mSizeX, effect->mEffectScaleX);
    }
    if (effect->mEffectScaleY == 0x1000) {
        sizeY = effect->mSizeY;
    } else {
        sizeY = MUL_FIXED12_ROUNDED(effect->mSizeY, effect->mEffectScaleY);
    }
    if (effect->mEffectScaleZ == 0x1000) {
        sizeZ = effect->mSizeZ;
    } else {
        sizeZ = MUL_FIXED12_ROUNDED(effect->mSizeZ, effect->mEffectScaleZ);
    }
    effect->mScale.x = sizeX;
    effect->mScale.y = sizeY;
    effect->mScale.z = sizeZ;
}
