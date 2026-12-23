#pragma once

#include "types.h"

class Map;
struct CharacterMgr;

s32 SpawnItemAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point);
s32 SpawnYakumonoAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point);
s32 SpawnPokemonAtPoint(CharacterMgr *mgr, u32 characterId, Vec3 *point);
s32 FindPokemonIndex(CharacterMgr *mgr, u32 characterId);
