#include "main/code_0203e81c.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_0204307c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0204487c.h"

#pragma thumb on

void Pokemon::RemoveFromPlay() {
    mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
    SetState(POKEMON_STATE_OUT_OF_PLAY);
    mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
}

// Takes the nearest kind 2 Pokemon of another species in sight; returns the transform state if any, else 0.
s32 Pokemon::PickOtherInSightState() {
    Pokemon *best = NULL;
    s32 bestDistance = 0x7fffffff;
    for (Pokemon *other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
            other->mKind == POKEMON_KIND_CAPTURE && other->mHiddenInObject == 0 && other->mTransformed == 0) {
            if (GetCharacterId() != other->GetCharacterId()) {
                Vec3 *ownPos = GetPosition();
                Vec3 *otherPos = other->GetPosition();
                s32 deltaX = ownPos->x - otherPos->x;
                ownPos = GetPosition();
                otherPos = other->GetPosition();
                s32 deltaZ = ownPos->z - otherPos->z;
                s32 distance = ComputeLength2D(deltaX, deltaZ);
                if (distance < GetFarDistance() && distance < bestDistance) {
                    if (IsHeadingInView(WrapRadians(FX_Atan2(deltaX, deltaZ))) != FALSE) {
                        best = other;
                        bestDistance = distance;
                    }
                }
            }
        }
    }
    if (best != NULL) {
        SetCharacterHandle(&mOtherObject, best);
        return POKEMON_STATE_TRANSFORM;
    }
    return 0;
}
