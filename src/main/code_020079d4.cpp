#include "main/code_020079d4.h"
#include "main/code_0200f410.h"

#pragma thumb off

// Per-frame passes over the characters of a list.
void UpdateMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        character->vfunc_ac();
    }
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        ((UnkStruct_02007bc4 *) character)->CollideWithHitAreas();
    }
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        character->vfunc_108();
    }
}

void MoveMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        character->vfunc_10c();
    }
}

void UpdateMapCharactersAfterMove(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        UpdateCharacterAfterMove(character);
    }
}

void AnimateMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        character->vfunc_114();
    }
}

void DrawMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        character->vfunc_118();
    }
}

void DrawMapCharacterShadows(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mNextCharacter) {
        DrawCharacterShadow(character);
    }
}

ObjDescEntry **Player::GetObjDescs() {
    return mObjDescs;
}

void Player::SetPositionCoords(s32 x, s32 y, s32 z) {
    Vec3 position;
    position.x = x;
    position.y = y;
    position.z = z;
    func_02002474(&position);
}

void Player::SetCharacterPartyIndex(s32 partyIndex) {
    if (mKind != 1) {
        mPartyIndex = partyIndex;
    }
}

s32 Player::GetCharacterPartyIndex() {
    return mPartyIndex;
}

s32 Player::func_020022f0() {
    return 0;
}

s32 Player::GetSpawnId() {
    return mKind == 2 ? mSpawnId : -1;
}

s32 Player::func_020022cc() {
    return 0;
}

s32 Player::GetCharacterId() {
    return mKind == 1 ? (s32) mPlayerIdOrData : mCharacterId;
}

s32 Player::GetCharacterKind() {
    return mKind == 1 ? 1 : 2;
}
