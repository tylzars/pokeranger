#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/hsn.h"

class UnkStruct_020346f0;

void SetPokemonSpecies(UnkStruct_020346f0 *pokemon, s32 species);
void DrawPokemon(UnkStruct_020346f0 *pokemon);
void DrawPokemonTrailImage(UnkStruct_020346f0 *pokemon, s32 framesAgo, s32 alpha);

struct Unk02003260A;
class Unk02040018E;
struct Unk02040018S;

class Pokemon;

extern HSN::ObjLink<Pokemon> *gFirstPokemonLink;
extern HSN::ObjLink<Pokemon> *gLastPokemonLink;

extern s32 gPokemonLinkCount;
