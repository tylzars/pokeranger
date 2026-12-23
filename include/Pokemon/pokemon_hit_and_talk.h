#pragma once

#include "types.h"
#include "Pokemon/follow_hide_and_rest.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/pokemon.h"

struct HitArea;
class Pokemon;

s32 CollidePokemonWithHitAreas(Pokemon *pokemon);
