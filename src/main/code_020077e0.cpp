#include "main/code_020077e0.h"

#pragma thumb on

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
