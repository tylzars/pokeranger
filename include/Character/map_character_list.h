#pragma once

#include "types.h"
#include "Sprite/billboard_draw.h"
#include "Player/player.h"

void DrawMapCharacterShadows(CharacterList *list);
void DrawMapCharacters(CharacterList *list);
void AnimateMapCharacters(CharacterList *list);
void UpdateMapCharactersAfterMove(CharacterList *list);
void MoveMapCharacters(CharacterList *list);
void UpdateMapCharacters(CharacterList *list);
