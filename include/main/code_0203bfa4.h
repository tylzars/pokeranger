#pragma once

#include "types.h"
#include "main/code_020346f0.h"

BOOL TryStartSpeciesState(Pokemon *pokemon);
void UpdateDecideState(Pokemon *pokemon);
void SetupInitialState(Pokemon *pokemon);
void UpdateSteeredState(Pokemon *pokemon, Vec3 *velocity);
void UpdateAfterState(Pokemon *pokemon);
BOOL UpdateFootstepShake(Pokemon *pokemon);
void UpdateToonBlinkAndResetScale(Pokemon *pokemon);
