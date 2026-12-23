#pragma once

#include "types.h"
#include "Yakumono/yakumono_state_update.h"
#include "Graphics/shadow_settings.h"
#include "Character/character_visibility.h"
#include "Map/map.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Yakumono/yakumono_draw_and_hit_checks.h"

void DrawAllYakumonoShadows(MapYakumonoList *list);
void DrawAllYakumono(MapYakumonoList *list);
void AnimateAllYakumono(MapYakumonoList *list);
void AdvanceAllYakumono(MapYakumonoList *list);
void ReleaseYakumonoAbility(Yakumono *yakumono);
void FinishYakumonoAbility(Yakumono *yakumono, Character *user);
BOOL IsYakumonoAbilityDone(Yakumono *yakumono);
void StartYakumonoAbility(Yakumono *yakumono, Character *user);
Vec3 InitYakumonoAbility(Yakumono *yakumono, Pokemon *pokemon);
BOOL RestoreYakumonoCells(Yakumono *yakumono);
