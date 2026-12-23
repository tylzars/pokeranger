#pragma once

#include "types.h"
#include "Character/character_mgr.h"

struct CharacterHandle;
class Character;
class Map;

BOOL IsCharacterControlDone(CharacterHandle *handle);
void SetCharacterPolygonId(CharacterHandle *handle, s32 polygonId);
void SetCharacterOrangeOutline(CharacterHandle *handle, BOOL enable);
void SetCharacterCyanOutline(CharacterHandle *handle, BOOL enable);
void SetCharacterKindOutline(CharacterHandle *handle, BOOL enable);
s32 GetCharacterNameNo(CharacterHandle *handle);
BOOL HasCharacterFinishedForcedLeave(CharacterHandle *handle);
void StartCharacterForcedLeave(CharacterHandle *handle);
BOOL IsCharacterStillBusy(CharacterHandle *handle);
BOOL HasCharacterFinishedApproachAction(CharacterHandle *handle);
void TryStartCharacterReaction(CharacterHandle *handle, s32 listId, s32 amount, s32 playerIndex);
void StartCharacterApproachAction(CharacterHandle *handle);
void CancelCharacterApproach(CharacterHandle *handle);
BOOL HasCharacterFinishedApproach(CharacterHandle *handle);
void StartCharacterApproach(CharacterHandle *handle, Character *target, s32 slotIndex);
void GetCharacterLineType(CharacterHandle *handle);
s32 GetCharacterWazaLevel(CharacterHandle *handle);
s32 GetCharacterWazaKind(CharacterHandle *handle);

void SetCharacterHandle(CharacterHandle *handle, Character *object);
BOOL IsCharacterHandleValid(CharacterHandle *handle);

Vec3 *GetCharacterHandlePosition(CharacterHandle *handle);

u16 GetCharacterHandleSpawnCharacterId(CharacterHandle *handle);
s32 GetCharacterHandleTypeId(CharacterHandle *handle);
s32 GetCharacterHandleKind(CharacterHandle *handle);
Map *GetCharacterHandleMap(CharacterHandle *handle);
