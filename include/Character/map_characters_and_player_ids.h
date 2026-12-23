#pragma once

#include "types.h"
#include "Player/player_states_and_movement.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Player/player_timers_and_step_effects.h"

void DrawMapCharacterShadows(CharacterList *list);
void DrawMapCharacters(CharacterList *list);
void AnimateMapCharacters(CharacterList *list);
void UpdateMapCharactersAfterMove(CharacterList *list);
void MoveMapCharacters(CharacterList *list);
void UpdateMapCharacters(CharacterList *list);
