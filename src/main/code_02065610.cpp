#include "main/code_02065610.h"

#pragma thumb off

void CallOwnerOnHit(HitArea *area, Character *target) {
    Character *owner = area->mOwner.GetCharacter();
    if (owner != NULL) {
        owner->RunTowardHitSource(area, target);
    }
}
