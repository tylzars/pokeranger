#pragma once

#include "types.h"
#include "main/code_02003260.h"

u16 GetCharacterHandleSpawnCharacterId(CharacterHandle *handle);
s32 GetCharacterHandleTypeId(CharacterHandle *handle);
s32 GetCharacterHandleKind(CharacterHandle *handle);
Map *GetCharacterHandleMap(CharacterHandle *handle);
