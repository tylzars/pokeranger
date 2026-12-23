#include "main/code_020077e0.h"

#pragma thumb on

Map *GetCharacterHandleMap(CharacterHandle *handle) {
    return handle->mCharacter->mUnk_2f8;
}

s32 GetCharacterHandleKind(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_08();
}

s32 GetCharacterHandleTypeId(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_10();
}

u16 GetCharacterHandleCharacterId(CharacterHandle *handle) {
    return handle->mCharacter->mUnk_478;
}
