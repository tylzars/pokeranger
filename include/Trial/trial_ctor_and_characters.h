#pragma once

#include "types.h"
#include "Trial/trial_data_tables.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"

class Map;
struct Trial;

u32 GetSpeciesOrPartnerSpecies(Trial *trial, s32 speciesId);
void RemoveDepartedCharacters(Trial *trial);
BOOL IsNoCharacterLeaving(Trial *trial, Map *map);
void StartCharacterLeaving(Trial *trial, Map *map, s32 slot, s32 stateValue);
void UnpinCharacter(Trial *trial, Map *map, s32 slot);
void MoveTrialCharacterToPoint(Trial *trial, Map *map, s32 slot, s32 offsetX, s32 offsetY, s32 commandArg3);
void PinCharacter(Trial *trial, Map *map, s32 slot);
void UpdatePinnedCharacters(Trial *trial);
void InitTrialFields(Trial *trial);

class DemoArrow : public EffectBase {
public:
    DemoArrow();
    virtual ~DemoArrow();

    /* 2b8 */ ObjDescEntry *mStandDesc;
};
