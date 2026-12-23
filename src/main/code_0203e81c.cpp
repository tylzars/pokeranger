#include "main/code_0203e81c.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_0204307c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0204487c.h"

#pragma thumb on

void Pokemon::RemoveFromPlay() {
    mCharacterFlags &= ~0x10;
    SetState(0x73);
    mCharacterFlags |= 4;
}

int Pokemon::PickOtherInSightState() {
    Pokemon *best = NULL;
    s32 bestDistance = 0x7fffffff;
    for (Pokemon *other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mCharacterFlags & 0x10) && other->mKind == 2 && other->mHiddenInObject == 0 &&
            other->mTransformed == 0) {
            if (GetCharacterId() != other->GetCharacterId()) {
                Vec3 *ownPos = vfunc_08();
                Vec3 *otherPos = other->vfunc_08();
                s32 deltaX = ownPos->x - otherPos->x;
                ownPos = vfunc_08();
                otherPos = other->vfunc_08();
                s32 deltaZ = ownPos->z - otherPos->z;
                s32 distance = ComputeLength2D(deltaX, deltaZ);
                if (distance < GetFarDistance() && distance < bestDistance) {
                    if (IsHeadingInView(WrapRadians(FX_Atan2(deltaX, deltaZ))) != 0) {
                        best = other;
                        bestDistance = distance;
                    }
                }
            }
        }
    }
    if (best != NULL) {
        SetCharacterHandle((CharacterHandle *) &mOtherObject, (Unk02003260A *) best);
        return 55;
    }
    return 0;
}
