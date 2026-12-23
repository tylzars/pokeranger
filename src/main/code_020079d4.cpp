#include "main/code_020079d4.h"
#include "main/code_0200f410.h"

#pragma thumb off

// Per-frame passes over the characters of a list.
void UpdateMapCharacters(Unk020519ccK *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->func_020023b8();
    }
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->CollideWithHitAreas();
    }
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->UpdateCollisionPosition();
    }
}

void MoveMapCharacters(Unk020519ccK *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->UpdateMovement();
    }
}

void UpdateMapCharactersAfterMove(Unk020519ccK *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        UpdateCharacterAfterMove(character);
    }
}

void AnimateMapCharacters(Unk020519ccK *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->UpdateAnim();
    }
}

void DrawMapCharacters(Unk020519ccK *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->DrawCharacter();
    }
}

void DrawMapCharacterShadows(Unk020519ccK *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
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
    SetPosition(&position);
}

void Player::SetCharacterPartyIndex(s32 partyIndex) {
    if (mKind != 1) {
        mPartyIndex = partyIndex;
    }
}

s32 Player::GetCharacterPartyIndex() {
    return mPartyIndex;
}

s32 Player::GetSpeciesNo() {
    return 0;
}

s32 Player::GetSpawnId() {
    return mKind == 2 ? mSpawnId : -1;
}

s32 Player::GetNoInKind() {
    return 0;
}

s32 Player::GetCharacterId() {
    return mKind == 1 ? (s32) mPlayerIdOrData : mCharacterId;
}

s32 Player::GetCharacterKind() {
    return mKind == 1 ? 1 : 2;
}
