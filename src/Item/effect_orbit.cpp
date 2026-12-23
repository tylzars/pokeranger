#include "Sound/sound_mgr.h"
#include "Effect/effect_mgr_picked_effects.h"
#include "Effect/effect_ids.h"

#pragma thumb on

EffectOrbit::EffectOrbit() {
    mOrbitFrames = 0;
    mCount = 0;
}

EffectOrbit::~EffectOrbit() {
    StopEffectOrbit(this);
}

// Moves a character's orbiting effects: spiral in, circle, swell, fall in, ten frames apart.
void UpdateEffectOrbit(EffectOrbit *orbit) {
    s32 frame = orbit->mOrbitFrames;
    s32 remaining;
    s32 scale;
    u16 alpha;
    u16 rotation;
    EffectControl *effectObj;
    s32 i;
    s32 characterX;
    s32 characterZ;
    s32 framesLeft;
    EffectHandle *effect;
    u32 orbitEnd;
    s32 tableIndex;
    s32 growAngle;
    u16 angle;
    Vec3 position;
    Vec3 *source;
    u32 spiralEnd;
    s32 blend;
    for (i = 0; i < orbit->mCount; i++) {
        effect = &orbit->mSlots[i].mEffect;
        if (IsEffectAlive(effect) != FALSE && frame >= 0) {
            effectObj = FindFirstEffectBySerial(&GetCharacterHandleMap(&orbit->mCharacter)->mEffectMgr, effect);
            if (effectObj == NULL) {
                continue;
            }
            source = GetCharacterHandleMap(&orbit->mCharacter)->GetLookAt();
            position.x = source->x;
            position.y = source->y;
            position.z = source->z;
            source = GetCharacterHandlePosition(&orbit->mCharacter);
            characterX = source->x;
            characterZ = source->z;
            position.z -= 0x1000;
            angle = i * orbit->mAngleSpacing;
            if (orbit->mCount == 2) {
                angle += 0xc000;
            }
            scale = 0x1000;
            alpha = 30;
            rotation = effectObj->mAngle;
            // Spiral inward while fading in.
            if (frame < 30) {
                remaining = 30 - frame;
                angle += ((u32) (remaining * remaining) << 20) >> 16;
                tableIndex = (angle >> 4) << 1;
                position.x += MUL_FIXED12_ROUNDED_S64(gSinCosTable[tableIndex], remaining * remaining * 0x40 + 0x8000);
                position.z -=
                    MUL_FIXED12_ROUNDED_S64(gSinCosTable[tableIndex + 1], remaining * remaining * 0x40 + 0x8000);
                alpha = (frame * 30) / 30;
                rotation = remaining << 11;
                orbit->mSpiralEndFrame = orbit->mOrbitFrames + 1;
                if (frame == 29) {
                    orbit->mFgm.Play(SE_RESULT_STAR);
                }
            } else {
                spiralEnd = orbit->mSpiralEndFrame;
                if (frame < spiralEnd + 50) {
                    // Hold the circle.
                    tableIndex = (angle >> 4) << 1;
                    position.x += MUL_FIXED12_ROUNDED(gSinCosTable[tableIndex], 0x8000);
                    position.z -= MUL_FIXED12_ROUNDED(gSinCosTable[tableIndex + 1], 0x8000);
                    rotation = 0;
                } else {
                    orbitEnd = spiralEnd;
                    orbitEnd += 60;
                    if (frame < orbitEnd) {
                        tableIndex = (angle >> 4) << 1;
                        position.x += MUL_FIXED12_ROUNDED(gSinCosTable[tableIndex], 0x8000);
                        position.z -= MUL_FIXED12_ROUNDED(gSinCosTable[tableIndex + 1], 0x8000);
                        // Swell once and shrink back.
                        growAngle = (u16) ((((s32) orbitEnd - frame) << 15) / 10);
                        growAngle = growAngle >> 4;
                        scale = 0x1000;
                        scale += gSinCosTable[growAngle * 2];
                        rotation = rotation - 0x800;
                    } else if (frame < spiralEnd + 100) {
                        // Close in on the character and shrink.
                        framesLeft = (spiralEnd + 100) - frame;
                        tableIndex = (angle >> 4) << 1;
                        position.x += MUL_FIXED12_ROUNDED(gSinCosTable[tableIndex], 0x8000);
                        position.z -= MUL_FIXED12_ROUNDED(gSinCosTable[tableIndex + 1], 0x8000);
                        blend = 40 - framesLeft;
                        position.x = (position.x * framesLeft + characterX * blend) / 40;
                        position.z = (position.z * framesLeft + (characterZ - 0x1000) * blend) / 40;
                        scale = (framesLeft << 12) / 40;
                        rotation = rotation - 0x800;
                    }
                }
            }
            SetEffectPos(effect, &position);
            SetEffectUniformScale(effect, scale);
            SetEffectAlphaMax(&orbit->mSlots[i].mEffect, alpha);
            effectObj->mAngle = rotation;
            if (frame == orbit->mSpiralEndFrame + 100) {
                StopEffect(effect);
            }
        }
        angle = angle + orbit->mAngleSpacing;
        frame -= 10;
    }
    orbit->mOrbitFrames = orbit->mOrbitFrames + 1;
}

void StartEffectOrbit(EffectOrbit *orbit, Character *character, u32 count) {
    u32 i;
    s32 spawnArg;
    EffectHandle effect;
    EffectEmitter *spawned;
    EffectOrbitSlot *slot;
    s32 viewCull;
    s32 alphaMax;
    s32 viewCullAgain;
    if (count > 20) {
        count = 20;
    }
    StopEffectOrbit(orbit);
    orbit->mCount = count;
    orbit->mAngleSpacing = 0x10000 / count;
    SetCharacterHandle(&orbit->mCharacter, character);
    i = 0;
    orbit->mOrbitFrames = i;
    orbit->mSpiralEndFrame = i;
    spawnArg = 0;
    viewCull = 0;
    alphaMax = 0;
    viewCullAgain = 0;
    for (; i < count; i++) {
        spawned = SpawnEffect(&GetCharacterHandleMap(&orbit->mCharacter)->mEffectMgr, EFFECT_ID_RANGER_HOSHI_L, NULL,
                              NULL, NULL, NULL, 0xffff, spawnArg, spawnArg, 6);
        SetEffectHandle(&effect, spawned);
        slot = &orbit->mSlots[i];
        slot->mEffect = effect;
        SetEffectViewCull(&slot->mEffect, viewCull);
        SetEffectAlphaMax(&slot->mEffect, alphaMax);
        SetEffectViewCull(&slot->mEffect, viewCullAgain);
    }
}

BOOL IsEffectOrbitFinished(EffectOrbit *orbit) {
    s16 count = orbit->mCount;
    if (count == 0) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= orbit->mSpiralEndFrame + 100 + (count - 1) * 10) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsEffectOrbitPast60Frames(EffectOrbit *orbit) {
    if (IsEffectOrbitFinished(orbit)) {
        return TRUE;
    }
    if (orbit->mOrbitFrames >= 60) {
        return TRUE;
    }
    return FALSE;
}

void StopEffectOrbit(EffectOrbit *orbit) {
    u32 i;
    EffectOrbitSlot *slot;
    for (i = 0; i < 20; i++) {
        slot = &orbit->mSlots[i];
        if (IsEffectAlive(&slot->mEffect)) {
            StopEffect(&slot->mEffect);
        }
    }
}
