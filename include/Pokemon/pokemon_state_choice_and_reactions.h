#pragma once

#include "types.h"
#include "Pokemon/pokemon.h"

BOOL TryStartSpeciesState(Pokemon *pokemon);
void UpdateDecideState(Pokemon *pokemon);
void SetupInitialState(Pokemon *pokemon);
void UpdateSteeredState(Pokemon *pokemon, Vec3 *velocity);
void UpdateAfterState(Pokemon *pokemon);
BOOL UpdateFootstepShake(Pokemon *pokemon);
void UpdateToonBlinkAndResetScale(Pokemon *pokemon);
