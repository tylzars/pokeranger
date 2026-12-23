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
