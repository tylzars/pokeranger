#pragma once

#include "types.h"
#include "main/code_02003260.h"

BOOL IsCharacterControlDone(CharacterHandle *handle);
void func_02007634(CharacterHandle *handle, s32 b);
void SetCharacterOrangeOutline(CharacterHandle *handle, s32 enable);
void SetCharacterCyanOutline(CharacterHandle *handle, s32 enable);
void SetCharacterKindOutline(CharacterHandle *handle, s32 enable);
s32 GetCharacterSpeciesNo(CharacterHandle *handle);
BOOL HasCharacterFinishedForcedLeave(CharacterHandle *handle);
void StartCharacterForcedLeave(CharacterHandle *handle);
s32 func_02007728(CharacterHandle *handle);
BOOL HasCharacterFinishedApproachAction(CharacterHandle *handle);
void func_02007748(CharacterHandle *handle, s32 b, s32 c, s32 d);
void StartCharacterApproachAction(CharacterHandle *handle);
void CancelCharacterApproach(CharacterHandle *handle);
BOOL HasCharacterFinishedApproach(CharacterHandle *handle);
void StartCharacterApproach(CharacterHandle *handle, Character *b, s32 c);
void func_02007794(CharacterHandle *handle);
s32 func_020077a8(CharacterHandle *handle);
s32 func_020077b8(CharacterHandle *handle);
