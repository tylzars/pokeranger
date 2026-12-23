#pragma once

#include "types.h"

class Map;
struct MapSpawnSlot;
struct CharacterSpawn;
struct MapObjectSpawn;
struct MapSpawnMgr;
struct PlayerSpawn;
class Map;
class Character;
class Pokemon;
class Item;

Vec3 GetPartyPosition(s32 party);
Character *UpdatePlayerSpawnSlot(MapSpawnSlot *slot, Map *map, s32 slotId);
Item *SpawnItem(MapSpawnSlot *slot, s32 itemId, s32 x, s32 z, Map *map, s32 slotId);
Pokemon *SpawnJumpAheadPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId, s32 direction);
Pokemon *SpawnRaisedPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId, s32 mode,
                            s32 height);
Pokemon *SpawnPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, s32 degrees, Map *map, s32 slotId, s32 mode,
                      s32 direction);
Character *SpawnYakumono(MapSpawnSlot *slot, s32 yakumonoId, s32 x, s32 z, Map *map, s32 slotId, MapSpawnMgr *manager);
Character *SpawnGeneListPokemon(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId);
void InitGeneListSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId);
MapSpawnSlot *InitCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, CharacterSpawn *spawn, Map *map,
                                     s32 slotId);
MapSpawnSlot *InitPlayerSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, PlayerSpawn *spawn, Map *map, s32 slotId);
MapSpawnSlot *InitObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map,
                                  s32 slotId);
void InitEmptySpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, s32 slotId);
BOOL CheckSpawnSlotPosition(MapSpawnSlot *slot, Map *map, s32 x, s32 z);
s32 GetAngleFromDegrees(s32 degrees);
s32 GetDirectionAngle(s32 direction);
