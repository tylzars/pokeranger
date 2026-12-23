#include "Character/character_handle.h"
#include "Character/character_handle_set.h"
#include "Character/character_handle_queries.h"
#include "Character/character_handle_position.h"

void SetCharacterHandle(CharacterHandle *handle, Character *object) {
    handle->mCharacter = object;
    if (object != NULL) {
        handle->mSerial = object->CharacterHandleKey::mSerial;
    }
}

BOOL IsCharacterHandleValid(void *self) {
    CharacterHandle *handle = (CharacterHandle *) self;
    BOOL valid = FALSE;
    if (handle->mCharacter != NULL) {
        if (handle->mSerial == handle->mCharacter->CharacterHandleKey::mSerial) {
            valid = TRUE;
        }
    }
    return valid;
}

Map *GetCharacterHandleMap(CharacterHandle *handle) {
    return handle->mCharacter->mAccessMap;
}

s32 GetCharacterHandleKind(CharacterHandle *handle) {
    return handle->mCharacter->GetCharacterKind();
}

s32 GetCharacterHandleTypeId(CharacterHandle *handle) {
    return handle->mCharacter->GetCharacterId();
}

u16 GetCharacterHandleSpawnCharacterId(CharacterHandle *handle) {
    return handle->mCharacter->mSpawnCharacterId;
}

Vec3 *GetCharacterHandlePosition(CharacterHandle *handle) {
    return handle->mCharacter->GetPosition();
}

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

BOOL IsCharacterStillBusy(CharacterHandle *handle) {
    return handle->mCharacter->IsActionPending();
}

void StartCharacterForcedLeave(CharacterHandle *handle) {
    handle->mCharacter->StartForcedLeave();
}

BOOL HasCharacterFinishedForcedLeave(CharacterHandle *handle) {
    return handle->mCharacter->HasFinishedForcedLeave();
}

s32 GetCharacterNameNo(CharacterHandle *handle) {
    return handle->mCharacter->GetNameNo();
}

void SetCharacterKindOutline(CharacterHandle *handle, BOOL enable) {
    if (IsCharacterHandleValid(handle) != FALSE) {
        Character *character = handle->mCharacter;
        if (enable != 0) {
            character->mCharacterFlags |= CHARACTER_FLAG_KIND_OUTLINE;
        } else {
            character->mCharacterFlags &= ~CHARACTER_FLAG_KIND_OUTLINE;
        }
    }
}

void SetCharacterCyanOutline(CharacterHandle *handle, BOOL enable) {
    if (IsCharacterHandleValid(handle) != FALSE) {
        Character *character = handle->mCharacter;
        if (enable != 0) {
            character->mCharacterFlags |= CHARACTER_FLAG_CYAN_OUTLINE;
        } else {
            character->mCharacterFlags &= ~CHARACTER_FLAG_CYAN_OUTLINE;
        }
    }
}

void SetCharacterOrangeOutline(CharacterHandle *handle, BOOL enable) {
    if (IsCharacterHandleValid(handle) != FALSE) {
        Character *character = handle->mCharacter;
        if (enable != 0) {
            character->mCharacterFlags |= CHARACTER_FLAG_ORANGE_OUTLINE;
        } else {
            character->mCharacterFlags &= ~CHARACTER_FLAG_ORANGE_OUTLINE;
        }
    }
}

void SetCharacterPolygonId(CharacterHandle *handle, s32 polygonId) {
    if (IsCharacterHandleValid(handle) != FALSE) {
        handle->mCharacter->mPolygonId = polygonId;
    }
}

// An invalid handle counts as done
BOOL IsCharacterControlDone(CharacterHandle *handle) {
    if (IsCharacterHandleValid(handle) == FALSE || handle->mCharacter->IsControlDone() != FALSE) {
        return TRUE;
    }
    return FALSE;
}
