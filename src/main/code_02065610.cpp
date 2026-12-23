#include "main/code_02065610.h"

#pragma thumb off

void CallOwnerOnHit(HitArea *area, UnkStruct_02007bc4 *target) {
    Unk02003260A *owner = IsCharacterHandleValid(&area->mOwner) ? area->mOwner.mCharacter : NULL;
    if (owner != NULL) {
        ((UnkStruct_02007bc4 *) owner)->vfunc_150(area, target);
    }
}
