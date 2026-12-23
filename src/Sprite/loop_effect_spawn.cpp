#include "Sprite/loop_effect_spawn.h"

#include "fixed_arctangent.h"
#include "Map/map.h"

#pragma thumb off

// Sends particles from a newly drawn loop toward the Pokemon inside it.
extern "C" void SpawnLoopEffects(CaptureLine *line, Pokemon *pokemon) {
    Vec3 pokemonPos, destPos;
    Vec3 *worldPos;
    u8 particleKind;
    s32 stepX, stepY;
    s16 particleX, particleY;
    s32 offsetX, offsetY;
    s32 distance;
    s32 loopIndex, viewX, viewY, walkedLength, k, startSpawnLength, segmentEnd, currentLength, nextSpawnLength,
        currentX, currentY, segmentAngle, offsetAngle;
    s16 pokemonX, pokemonY, x, y;
    s32 deltaX, deltaY;
    s32 originX, originZ;
    s32 destX, destY;

    loopIndex = line->mLoopIndex;
    particleKind = pokemon->IgnoresLoops() == 1 ? 8 : 7;
    const Vec3 &viewOrigin = GetViewOrigin();
    originX = viewOrigin.x;
    originZ = viewOrigin.z;
    worldPos = pokemon->GetShapePosition();
    pokemonPos.x = worldPos->x;
    pokemonPos.y = worldPos->y;
    pokemonPos.z = worldPos->z;
    viewX = ((pokemonPos.x - originX - 0x1000) >> 9) - 0x80;
    viewY = ((pokemonPos.z - pokemonPos.y - originZ - 0x600) >> 9) - 0x60;
    pokemonX = viewX << 5;
    pokemonY = viewY << 5;
    walkedLength = 0;
    startSpawnLength = 0x10000;
    // One particle for every 16 pixels of the loop's length.
    for (k = 1; k <= line->mLoops[loopIndex].mPointCount; k++) {
        segmentEnd = walkedLength + line->mLoopPoints[loopIndex][k].mLength;
        if (segmentEnd >= 0x10000) {
            x = (line->mLoopPoints[loopIndex][k - 1].mSignedX - 0x80) << 5;
            y = (line->mLoopPoints[loopIndex][k - 1].mSignedY - 0x60) << 5;
            deltaX = x - (s16) ((line->mLoopPoints[loopIndex][k].mSignedX - 0x80) << 5);
            deltaY = y - (s16) ((line->mLoopPoints[loopIndex][k].mSignedY - 0x60) << 5);
            currentLength = walkedLength;
            walkedLength = segmentEnd;
            nextSpawnLength = startSpawnLength;
            currentX = x << 12;
            currentY = y << 12;
            segmentAngle = FX_Atan2Idx(deltaX, deltaY) >> 4;
            stepX = -(gSinCosTable[segmentAngle * 2] << 5);
            stepY = -(gSinCosTable[segmentAngle * 2 + 1] << 5);
            while (currentLength <= segmentEnd) {
                currentLength += 0x1000;
                currentX += stepX;
                currentY += stepY;
                if (currentLength >= nextSpawnLength) {
                    particleX = currentX >> 12;
                    particleY = currentY >> 12;
                    walkedLength -= 0x10000;
                    offsetX = particleX - pokemonX;
                    offsetY = particleY - pokemonY;
                    nextSpawnLength += 0x10000;
                    distance = (u16) (FX_Sqrt((offsetX * offsetX + offsetY * offsetY) << 2) << 4 >> 16);
                    offsetAngle = FX_Atan2Idx(offsetX, offsetY) >> 4;
                    if (SpawnLineParticle(line, particleKind, particleX, particleY,
                                          -(gSinCosTable[offsetAngle * 2] >> 5),
                                          -(gSinCosTable[offsetAngle * 2 + 1] >> 5), distance >> 2) == -1) {
                        break;
                    }
                }
            }
        } else {
            walkedLength = segmentEnd;
        }
    }
    // A Pokemon that counts loops also sends a flying effect to the HP gauge.
    if (pokemon->IgnoresLoops() == 0) {
        GetHpGaugeDiskPosition(&gMenuMgr->mHpGauge, &destX, &destY);
        destX = originX + ((destX + 8) << 9);
        destY = originZ + ((destY + 3) << 9);
        SetVec(&destPos, destX, 0, destY);
        line->mFlyingEffects.StartNextEffect(&pokemonPos, &destPos);
    }
}
