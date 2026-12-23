#include "main/code_020077e0.h"

#pragma thumb on

Map *GetCharacterHandleMap(CharacterHandle *handle) {
    return handle->mCharacter->mUnk_00;
}

s32 GetCharacterHandleKind(CharacterHandle *handle) {
    return handle->mCharacter->GetCharacterKind();
}

s32 GetCharacterHandleTypeId(CharacterHandle *handle) {
    return handle->mCharacter->GetCharacterId();
}

u16 GetCharacterHandleCharacterId(CharacterHandle *handle) {
    return handle->mCharacter->mSpawnCharacterId;
}
