#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_01ff8000.h"
#include "main/code_02008c90.h"

void DrawMapCharacterShadows(CharacterList *list);
void DrawMapCharacters(CharacterList *list);
void AnimateMapCharacters(CharacterList *list);
void UpdateMapCharactersAfterMove(CharacterList *list);
void MoveMapCharacters(CharacterList *list);
void UpdateMapCharacters(CharacterList *list);
