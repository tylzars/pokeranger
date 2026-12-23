#pragma once

#include "types.h"

class Character;

BOOL IsCharacterOnScreen(Character *character);
void SetCharacterHidden(Character *character, s32 hidden);
void SetCharacterScriptHidden(Character *character, s32 hidden);
