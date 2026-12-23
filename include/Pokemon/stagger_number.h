#pragma once

#include "types.h"

struct PokemonList;

void FreeStaggerNumber(PokemonList *list, u32 number);

s32 AllocStaggerNumber(PokemonList *list);
