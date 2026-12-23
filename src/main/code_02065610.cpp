#include "main/code_02065610.h"

#pragma thumb off

void CallOwnerOnHit(HitArea *area, Character *target) {
    Character *owner = IsCharacterHandleValid(&area->mOwner) ? area->mOwner.mCharacter : NULL;
    if (owner != NULL) {
        owner->RunTowardHitSource(area, target);
    }
}
