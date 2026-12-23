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

Vec3 func_0205b12c(s32 a);
Unk02003260A *func_0205a898(MapSpawnSlot *a, Unk02040018E *b, s32 c);
Unk02003260A *func_0205abc8(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f);
Unk02003260A *func_0205ac88(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g);
Unk02003260A *func_0205ad54(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g, s32 h);
Unk02003260A *func_0205ae30(MapSpawnSlot *a, s32 b, s32 c, s32 d, s32 e, Unk02040018E *f, s32 g, s32 h, s32 i);
Unk02003260A *func_0205af0c(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, MapSpawnMgr *g);
Unk02003260A *func_0205afc8(MapSpawnSlot *a, MapSpawnMgr *b, MapObjectSpawn *c, Unk02040018E *d, s32 e);
void func_0205b10c(MapSpawnSlot *a, MapSpawnMgr *b, MapObjectSpawn *c, Map *d, s32 e);
void *func_0205b154(MapSpawnSlot *a);
MapSpawnSlot *func_0205b184(MapSpawnSlot *a, MapSpawnMgr *b, CharacterSpawn *c, Map *d, s32 e);
MapSpawnSlot *func_0205b38c(MapSpawnSlot *a, MapSpawnMgr *b, PlayerSpawn *c, Map *d, s32 e);
MapSpawnSlot *func_0205b3ec(MapSpawnSlot *a, MapSpawnMgr *b, MapObjectSpawn *c, Map *d, s32 e);
void func_0205b5cc(MapSpawnSlot *a, MapSpawnMgr *b, Map *c, s32 d);
void func_0205b5e4(MapSpawnSlot *a);
s32 func_0205b5fc(MapSpawnSlot *a, Map *b, s32 c, s32 d);
s32 func_0205b654(s32 a);
s32 func_0205b688(s32 a);
