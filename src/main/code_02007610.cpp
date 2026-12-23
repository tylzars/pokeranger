#include "main/code_02007610.h"
#include "main/code_02007818.h"

#pragma thumb on

s32 GetCharacterWazaKind(CharacterHandle *handle) {
    return handle->mCharacter->GetWazaKind();
}

s32 GetCharacterWazaLevel(CharacterHandle *handle) {
    return handle->mCharacter->GetWazaLevel();
}

void GetCharacterLineType(CharacterHandle *handle) {
    handle->mCharacter->GetLineType();
}

void StartCharacterApproach(CharacterHandle *handle, Character *target, s32 slotIndex) {
    handle->mCharacter->StartApproach(target, slotIndex);
}

BOOL HasCharacterFinishedApproach(CharacterHandle *handle) {
    return handle->mCharacter->HasFinishedApproach();
}

void CancelCharacterApproach(CharacterHandle *handle) {
    handle->mCharacter->CancelApproach();
}

void StartCharacterApproachAction(CharacterHandle *handle) {
    handle->mCharacter->StartApproachAction();
}

void TryStartCharacterReaction(CharacterHandle *handle, s32 listId, s32 amount, s32 playerIndex) {
    handle->mCharacter->TryStartReaction(listId, amount, playerIndex);
}

BOOL HasCharacterFinishedApproachAction(CharacterHandle *handle) {
    return handle->mCharacter->HasFinishedApproachAction();
}

s32 IsCharacterStillBusy(CharacterHandle *handle) {
    return handle->mCharacter->IsActionPending();
}

void StartCharacterForcedLeave(CharacterHandle *handle) {
    handle->mCharacter->StartForcedLeave();
}

BOOL HasCharacterFinishedForcedLeave(CharacterHandle *handle) {
    return handle->mCharacter->HasFinishedForcedLeave();
}

s32 GetCharacterSpeciesNo(CharacterHandle *handle) {
    return handle->mCharacter->GetSpeciesNo();
}

void SetCharacterKindOutline(CharacterHandle *handle, s32 enable) {
    if (IsCharacterHandleValid(handle) != 0) {
        Character *character = handle->mCharacter;
        if (enable != 0) {
            character->mCharacterFlags |= 0x20;
        } else {
            character->mCharacterFlags &= ~0x20;
        }
    }
}

void SetCharacterCyanOutline(CharacterHandle *handle, s32 enable) {
    if (IsCharacterHandleValid(handle) != 0) {
        Character *character = handle->mCharacter;
        if (enable != 0) {
            character->mCharacterFlags |= 0x40;
        } else {
            character->mCharacterFlags &= ~0x40;
        }
    }
}

void SetCharacterOrangeOutline(CharacterHandle *handle, s32 enable) {
    if (IsCharacterHandleValid(handle) != 0) {
        Character *character = handle->mCharacter;
        if (enable != 0) {
            character->mCharacterFlags |= 0x80;
        } else {
            character->mCharacterFlags &= ~0x80;
        }
    }
}

void SetCharacterPolygonId(CharacterHandle *handle, s32 polygonId) {
    if (IsCharacterHandleValid(handle) != 0) {
        handle->mCharacter->mPolygonId = polygonId;
    }
}

// An invalid handle counts as done
BOOL IsCharacterControlDone(CharacterHandle *handle) {
    if (IsCharacterHandleValid(handle) == 0 || handle->mCharacter->IsControlDone() != 0) {
        return TRUE;
    }
    return FALSE;
}
