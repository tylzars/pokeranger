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
        sizeX = (s32) (((s64) effect->mSizeX * effect->mEffectScaleX + 0x800) >> 12);
    }
    if (effect->mEffectScaleY == 0x1000) {
        sizeY = effect->mSizeY;
    } else {
        sizeY = (s32) (((s64) effect->mSizeY * effect->mEffectScaleY + 0x800) >> 12);
    }
    if (effect->mEffectScaleZ == 0x1000) {
        sizeZ = effect->mSizeZ;
    } else {
        sizeZ = (s32) (((s64) effect->mSizeZ * effect->mEffectScaleZ + 0x800) >> 12);
    }
    effect->mScale.x = sizeX;
    effect->mScale.y = sizeY;
    effect->mScale.z = sizeZ;
}
