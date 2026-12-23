#pragma once

#include "types.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"

struct TrialCommand;
struct Unk020f4fbc;
class UnkStruct_0204774c;
struct Trial;

extern Unk020f4fbc *gTrialData;

u32 GetSpeciesOrPartnerSpecies(Trial *trial, s32 speciesId);
void RemoveDepartedCharacters(Trial *trial);
BOOL IsNoCharacterLeaving(Trial *trial, UnkStruct_0204774c *map);
void StartCharacterLeaving(Trial *trial, UnkStruct_0204774c *map, s32 slot, s32 stateValue);
void func_020a8d10(Trial *trial, UnkStruct_0204774c *map, s32 slot);
void func_020a8d60(Trial *trial, UnkStruct_0204774c *map, s32 slot, s32 offsetX, s32 offsetY, s32 commandArg3);
void PinCharacter(Trial *trial, UnkStruct_0204774c *map, s32 slot);
void UpdatePinnedCharacters(Trial *trial);
void func_020a9110(Trial *trial);
Unk020f4fbc *func_020a92b4(Unk020f4fbc *data);
Unk020f4fbc *func_020a92d8(Unk020f4fbc *data);

typedef struct Unk020f4fbcB {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ TrialCommand *mCommands;
    /* 08 */ u8 pad_08[0x2];
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10;
    /* 11 */ u8 mUseFixedSeed;
    /* 12 */ u8 mKeepsStats;
    /* 13 */ u8 pad_13[0x2];
    /* 15 */ u8 mKeepsBestResults;
    /* 16 */ u8 mUseEndEffect;
    /* 17 */ u8 mKeepsDataFiles;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
} Unk020f4fbcB;

typedef struct Unk020f4fbcE {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} Unk020f4fbcE;

class DemoArrow : public EffectBase {
public:
    DemoArrow(char *a);
    virtual ~DemoArrow();

    /* 2b8 */ Unk02007048B *mStandDesc;
};
