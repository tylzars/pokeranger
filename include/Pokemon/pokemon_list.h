#pragma once

#include "types.h"

struct PokemonList;

void FreeStaggerNumber(PokemonList *list, u32 number);

s32 AllocStaggerNumber(PokemonList *list);

class Pokemon;

void UpdatePokemonList(PokemonList *list);
void AnimatePokemonList(PokemonList *list);
void UpdatePokemonMovement(PokemonList *list);
void PlacePokemonBillboards(PokemonList *list);
void DrawPokemonList(PokemonList *list);
void DrawPokemonOverCover(PokemonList *list);
void DrawPokemonDiscs(PokemonList *list);
void DrawPokemonShadows(PokemonList *list);
BOOL IsOnlyAssistActive(PokemonList *list);
void UpdateDiscLatch(PokemonList *list);
void ResetFollowersOnPartyChange(PokemonList *list);
