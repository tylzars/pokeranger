#pragma once

#include "types.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_effect_spawns.h"

struct HitArea;
class Pokemon;

s32 CollidePokemonWithHitAreas(Pokemon *pokemon);
