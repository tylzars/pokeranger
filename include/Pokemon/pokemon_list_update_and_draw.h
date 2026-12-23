#pragma once

#include "types.h"

struct PokemonList;
class Pokemon;

void UpdatePokemonList(PokemonList *list);
void AnimatePokemonList(PokemonList *list);
void UpdatePokemonMovement(PokemonList *list);
void PlacePokemonSprites(PokemonList *list);
void DrawPokemonList(PokemonList *list);
void DrawFlaggedPokemon(PokemonList *list);
void DrawPokemonDiscs(PokemonList *list);
void DrawPokemonShadows(PokemonList *list);
BOOL IsOnlyAssistActive(PokemonList *list);
void UpdateDiscLatch(PokemonList *list);
void ResetFollowersOnPartyChange(PokemonList *list);
