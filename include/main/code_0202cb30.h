#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/hsn.h"

class Pokemon;

void SetPokemonSpecies(Pokemon *pokemon, s32 species);
void DrawPokemon(Pokemon *pokemon);
void DrawPokemonTrailImage(Pokemon *pokemon, s32 framesAgo, s32 alpha);

struct Unk02003260A;
class Map;
struct PokemonSpawnParams;

extern HSN::ObjLink<Pokemon> *gFirstPokemonLink;
extern HSN::ObjLink<Pokemon> *gLastPokemonLink;

extern s32 gPokemonLinkCount;
