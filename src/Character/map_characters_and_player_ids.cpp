#include "Character/map_characters_and_player_ids.h"
#include "Player/player.h"

#pragma thumb off

// Per-frame passes over the characters of a list.
void UpdateMapCharacters(CharacterList *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->UpdateCurrentState();
    }
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->CollideWithHitAreas();
    }
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->UpdateCollisionPosition();
    }
}

void MoveMapCharacters(CharacterList *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->UpdateMovement();
    }
}

void UpdateMapCharactersAfterMove(CharacterList *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        UpdateCharacterAfterMove(character);
    }
}

void AnimateMapCharacters(CharacterList *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->UpdateAnim();
    }
}

void DrawMapCharacters(CharacterList *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        character->DrawCharacter();
    }
}

void DrawMapCharacterShadows(CharacterList *list) {
    Player *character;
    for (character = list->mFirst; character != NULL; character = character->mNextCharacter) {
        DrawCharacterShadow(character);
    }
}

ObjDescEntry **Player::GetObjDescs() {
    return mObjDescs;
}

void Player::SetPosition(s32 x, s32 y, s32 z) {
    Vec3 position;
    position.x = x;
    position.y = y;
    position.z = z;
    SetPosition(&position);
}

void Player::SetCharacterPartyIndex(s32 partyIndex) {
    if (mKind != PLAYER_CHARACTER_PLAYER) {
        mPartyIndex = partyIndex;
    }
}

s32 Player::GetCharacterPartyIndex() {
    return mPartyIndex;
}

s32 Player::GetNameNo() {
    return 0;
}

s32 Player::GetSpawnId() {
    return mKind == PLAYER_CHARACTER_NPC ? mSpawnId : -1;
}

s32 Player::GetNoInKind() {
    return 0;
}

s32 Player::GetCharacterId() {
    return mKind == PLAYER_CHARACTER_PLAYER ? (s32) mPlayerIdOrData : mCharacterId;
}

s32 Player::GetCharacterKind() {
    return mKind == PLAYER_CHARACTER_PLAYER ? CHARACTER_KIND_PLAYER : CHARACTER_KIND_NPC;
}
