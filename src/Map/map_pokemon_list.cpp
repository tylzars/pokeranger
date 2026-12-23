#include "Map/map.h"

#pragma thumb on

PokemonList *Map::GetPokemonList() {
    return &mPokemonList;
}

#pragma thumb off
