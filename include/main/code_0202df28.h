#pragma once

#include "types.h"

struct HitArea;
class Pokemon;

s32 CollidePokemonWithHitAreas(Pokemon *pokemon);
void ApplyPokemonHitArea(Pokemon *pokemon, HitArea *area);
void RunTowardHitSource(Pokemon *pokemon, HitArea *area, Pokemon *source);
