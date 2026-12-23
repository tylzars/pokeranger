#include "main/code_02047210.h"

#pragma thumb on

PokemonList *Map::GetPokemonList() {
    return (PokemonList *) &mPokemonList;
}

#pragma thumb off
