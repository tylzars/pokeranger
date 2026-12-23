#pragma once

#include "types.h"
#include "Character/character_mgr.h"

u16 GetCharacterHandleSpawnCharacterId(CharacterHandle *handle);
s32 GetCharacterHandleTypeId(CharacterHandle *handle);
s32 GetCharacterHandleKind(CharacterHandle *handle);
Map *GetCharacterHandleMap(CharacterHandle *handle);
