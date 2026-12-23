#pragma once

#include "types.h"

class Unk02040018E;
struct MapSpawnSlot;
struct CharacterSpawn;
struct MapObjectSpawn;
struct MapSpawnMgr;
struct PlayerSpawn;
class Map;
struct Unk02003260A;

Vec3 GetPartyPosition(s32 party);
Unk02003260A *UpdatePlayerSpawnSlot(MapSpawnSlot *slot, Unk02040018E *map, s32 slotId);
Unk02003260A *SpawnItem(MapSpawnSlot *slot, s32 itemId, s32 x, s32 z, Unk02040018E *map, s32 slotId);
Unk02003260A *SpawnState18Pokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Unk02040018E *map, s32 slotId,
                                  s32 direction);
Unk02003260A *SpawnRaisedPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Unk02040018E *map, s32 slotId,
                                 s32 mode, s32 height);
Unk02003260A *SpawnPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, s32 degrees, Unk02040018E *map, s32 slotId,
                           s32 mode, s32 direction);
Unk02003260A *SpawnYakumono(MapSpawnSlot *slot, s32 yakumonoId, s32 x, s32 z, Unk02040018E *map, s32 slotId,
                            MapSpawnMgr *manager);
Unk02003260A *SpawnGeneListPokemon(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Unk02040018E *map,
                                   s32 slotId);
void InitGeneListSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId);
void *DestructSpawnSlot(MapSpawnSlot *object);
MapSpawnSlot *InitCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, CharacterSpawn *spawn, Map *map,
                                     s32 slotId);
MapSpawnSlot *InitPlayerSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, PlayerSpawn *spawn, Map *map, s32 slotId);
MapSpawnSlot *InitObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map,
                                  s32 slotId);
void InitEmptySpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, s32 slotId);
void ConstructSpawnSlot(MapSpawnSlot *slot);
s32 CheckSpawnSlotPosition(MapSpawnSlot *slot, Map *map, s32 x, s32 z);
s32 GetAngleFromDegrees(s32 degrees);
s32 GetDirectionAngle(s32 direction);
