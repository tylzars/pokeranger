#pragma once

#include "types.h"
#include "Pokemon/states_fly_away_and_circle.h"

BOOL TryStartSpeciesState(Pokemon *pokemon);
void UpdateDecideState(Pokemon *pokemon);
void SetupInitialState(Pokemon *pokemon);
void UpdateSteeredState(Pokemon *pokemon, Vec3 *velocity);
void UpdateAfterState(Pokemon *pokemon);
BOOL UpdateFootstepShake(Pokemon *pokemon);
void UpdateToonBlinkAndResetScale(Pokemon *pokemon);
