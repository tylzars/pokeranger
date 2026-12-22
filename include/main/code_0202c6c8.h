#pragma once

#include "types.h"

struct PokemonList;
class UnkStruct_020346f0;

void UpdatePokemonList(PokemonList *list);
void AnimatePokemonList(PokemonList *list);
void UpdatePokemonMovement(PokemonList *list);
void PlacePokemonSprites(PokemonList *list);
void DrawPokemonList(PokemonList *list);
void DrawFlaggedPokemon(PokemonList *list);
void DrawPokemonDiscs(PokemonList *list);
void DrawPokemonShadows(PokemonList *list);
BOOL IsOnlyKind3Active(PokemonList *list);
void UpdateDiscLatch(PokemonList *list);
void ResetFollowersOnPartyChange(PokemonList *list);
