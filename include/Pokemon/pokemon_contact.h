#pragma once

#include "types.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/pokemon.h"

struct HitArea;
class Pokemon;

s32 CollidePokemonWithHitAreas(Pokemon *pokemon);
