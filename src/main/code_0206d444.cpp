#include "main/code_0206d444.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RefreshEffectScale(EffectControl *effect) {
    s32 sizeX;
    s32 sizeY;
    s32 sizeZ;
    if (effect->mUnk_2e8 == 0x1000) {
        sizeX = effect->mUnk_2cc;
    } else {
        sizeX = (s32) (((s64) effect->mUnk_2cc * effect->mUnk_2e8 + 0x800) >> 12);
    }
    if (effect->mUnk_2ea == 0x1000) {
        sizeY = effect->mUnk_2d0;
    } else {
        sizeY = (s32) (((s64) effect->mUnk_2d0 * effect->mUnk_2ea + 0x800) >> 12);
    }
    if (effect->mUnk_2ec == 0x1000) {
        sizeZ = effect->mUnk_2d4;
    } else {
        sizeZ = (s32) (((s64) effect->mUnk_2d4 * effect->mUnk_2ec + 0x800) >> 12);
    }
    effect->mUnk_70.x = sizeX;
    effect->mUnk_70.y = sizeY;
    effect->mUnk_70.z = sizeZ;
}
