#pragma once

#include "types.h"
#define CHARACTER_SCRIPT_FIRST_BUILTIN 0x8000
#define CHARACTER_SCRIPT_WAIT 0x8000
#define CHARACTER_SCRIPT_RANDOM_DIR 0x8001
#define CHARACTER_SCRIPT_LOOK_PLAYER 0x8002
#define CHARACTER_SCRIPT_RANDOM_WALK 0x8003
#include "Character/character_script_remove.h"

struct CharacterMgr;

void SetCharacterScript(CharacterMgr *manager, Character *character, s32 scriptId);
