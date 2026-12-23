#include "main/code_02007610.h"
#include "main/code_02007818.h"

#pragma thumb on

s32 func_020077b8(CharacterHandle *handle) {
    return handle->mCharacter->GetWazaKind();
}

s32 func_020077a8(CharacterHandle *handle) {
    return handle->mCharacter->GetWazaLevel();
}

void func_02007794(CharacterHandle *handle) {
    handle->mCharacter->GetLineType();
}

void StartCharacterApproach(CharacterHandle *handle, Character *b, s32 c) {
    handle->mCharacter->func_02002308(b, c);
}

BOOL HasCharacterFinishedApproach(CharacterHandle *handle) {
    return handle->mCharacter->func_0200230c();
}

void CancelCharacterApproach(CharacterHandle *handle) {
    handle->mCharacter->func_02002310();
}

void StartCharacterApproachAction(CharacterHandle *handle) {
    handle->mCharacter->func_02002314();
}

void func_02007748(CharacterHandle *handle, s32 b, s32 c, s32 d) {
    handle->mCharacter->TryStartReaction(b, c, d);
}

BOOL HasCharacterFinishedApproachAction(CharacterHandle *handle) {
    return handle->mCharacter->func_0200231c();
}

s32 func_02007728(CharacterHandle *handle) {
    return handle->mCharacter->func_02002320();
}

void StartCharacterForcedLeave(CharacterHandle *handle) {
    handle->mCharacter->func_0200232c();
}

BOOL HasCharacterFinishedForcedLeave(CharacterHandle *handle) {
    return handle->mCharacter->func_02002334();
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

void func_02007634(CharacterHandle *handle, s32 b) {
    if (IsCharacterHandleValid(handle) != 0) {
        handle->mCharacter->mPolygonId = b;
    }
}

// An invalid handle counts as done
BOOL IsCharacterControlDone(CharacterHandle *handle) {
    if (IsCharacterHandleValid(handle) == 0 || handle->mCharacter->IsControlDone() != 0) {
        return TRUE;
    }
    return FALSE;
}
