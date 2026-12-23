#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_01ff8000.h"
#include "main/code_02008c90.h"

void DrawMapCharacterShadows(CharacterHandle *list);
void DrawMapCharacters(CharacterHandle *list);
void AnimateMapCharacters(CharacterHandle *list);
void UpdateMapCharactersAfterMove(CharacterHandle *list);
void MoveMapCharacters(CharacterHandle *list);
void UpdateMapCharacters(CharacterHandle *list);
