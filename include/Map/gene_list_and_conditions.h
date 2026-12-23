#pragma once

#include "types.h"
#include "Math/random.h"

class Character;
class Map;
struct GeneList;
#define GENE_CAPTURES_TOTAL 1
#define GENE_CAPTURES_IN_A_ROW 2
struct GeneConditions;
class Map;

void AddGeneConditionHits(GeneConditions *geneState, Character *object, s32 row);
BOOL CanPickGeneListPokemon(GeneConditions *geneState, s32 index);
void AdvanceGeneConditions(GeneConditions *geneState, Map *map);
u32 GetGeneScore(GeneList *list, u32 geneId);
u32 PickGeneListPokemon(GeneList *list, s32 row);
s32 GetTerrainStepFgm(Map **map, u32 mask);
Vec3 GetMapRecordOrCenter(Map **map, s32 unused);
u32 GetMapTintColor3(Map **map);
u32 GetMapTintColor0(Map **map);
s32 GetTerrainDecelScale(Map **map, s32 terrain);
s32 GetTerrainAccelScale(Map **map, s32 terrain);
s32 GetTerrainSpeedScale(Map **map, s32 terrain);

extern GeneList *gGeneList;

struct GenePick {
    /* 0x00 */ u16 mSpecies;
    /* 0x02 */ u16 mWeight;
    /* 0x04 */ u8 pad_04[0x4];
};

struct GeneListEntry {
    /* 0x00 */ s32 mGeneId;
    /* 0x04 */ GenePick *mPicks;
    /* 0x08 */ u8 mCanRepick;
    /* 0x09 */ u8 pad_09[0x1];
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mTideCondition;
    /* 0x0c */ u8 mRequiresCompe;
    /* 0x0d */ u8 mStatCondition;
    /* 0x0e */ u16 mDelaySeconds;
    /* 0x10 */ u16 mRequiredMetSeconds;
    /* 0x12 */ u16 mRequiredIndex;
    /* 0x14 */ u16 mCaptureGeneId;
    /* 0x16 */ u16 mFirstCaptureTypeId;
    /* 0x18 */ u16 mSecondCaptureTypeId;
    /* 0x1a */ u16 mThirdCaptureTypeId;
    /* 0x1c */ u16 mRequiredCaptureCount;
    /* 0x1e */ u8 mCaptureCountMode;
    /* 0x1f */ u8 pad_1f[0x3];
    /* 0x22 */ u16 mBlockGeneId;
    /* 0x24 */ u16 mBlockIndex;
    /* 0x26 */ u16 mRevokeGeneId;
    /* 0x28 */ u16 mRevokeIndex;
    /* 0x2a */ u8 mUnblocksWhenSuppressed;
    /* 0x2b */ u8 mUnrevokesWhenSuppressed;
};

struct GeneScore {
    /* 0x00 */ u16 mGeneId;
    /* 0x02 */ u16 mScore;
};

struct GeneList {
    GeneList();
    ~GeneList();

    /* 0x00 */ RandomState mRandom;
    /* 0x08 */ u8 *mFileData;
    /* 0x0c */ GeneListEntry *mGeneTable;
    /* 0x10 */ GeneScore *mScoreTable;
};

#define GENE_ENTRY_COUNT 36

struct GeneConditionEntry {
    /* 00 */ u8 mInEffect;
    /* 01 */ u8 mActivationPending;
    /* 02 */ u8 mBlocked;
    /* 03 */ u8 mRevoked;
    /* 04 */ u8 mUsedOnMap;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mMetFrames;
    /* 0c */ u16 mCaptureCount;
    /* 0e */ u16 mUpdateCount;
};

struct GeneConditions {
    GeneConditions();
    ~GeneConditions();
    /* 00 */ u32 mElapsedFrames;
    /* 04 */ u8 mStatCondition1Met;
    /* 05 */ u8 mStatCondition2Met;
    /* 06 */ u8 mStatCondition3Met;
    /* 07 */ u8 mStatCondition4Met;
    /* 08 */ GeneConditionEntry mEntries[GENE_ENTRY_COUNT];
};
