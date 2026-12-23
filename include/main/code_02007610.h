#pragma once

#include "types.h"
#include "main/code_02003260.h"

BOOL IsCharacterControlDone(CharacterHandle *handle);
void SetCharacterPolygonId(CharacterHandle *handle, s32 polygonId);
void SetCharacterOrangeOutline(CharacterHandle *handle, s32 enable);
void SetCharacterCyanOutline(CharacterHandle *handle, s32 enable);
void SetCharacterKindOutline(CharacterHandle *handle, s32 enable);
s32 GetCharacterSpeciesNo(CharacterHandle *handle);
BOOL HasCharacterFinishedForcedLeave(CharacterHandle *handle);
void StartCharacterForcedLeave(CharacterHandle *handle);
s32 IsCharacterStillBusy(CharacterHandle *handle);
BOOL HasCharacterFinishedApproachAction(CharacterHandle *handle);
void TryStartCharacterReaction(CharacterHandle *handle, s32 listId, s32 amount, s32 playerIndex);
void StartCharacterApproachAction(CharacterHandle *handle);
void CancelCharacterApproach(CharacterHandle *handle);
BOOL HasCharacterFinishedApproach(CharacterHandle *handle);
void StartCharacterApproach(CharacterHandle *handle, Character *target, s32 slotIndex);
void GetCharacterLineType(CharacterHandle *handle);
s32 GetCharacterWazaLevel(CharacterHandle *handle);
s32 GetCharacterWazaKind(CharacterHandle *handle);
