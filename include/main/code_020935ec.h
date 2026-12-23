#pragma once

#include "types.h"
#include "main/code_02092d04.h"

struct Yakumono;
struct Unk020f398cD;

struct YakumonoSpawnEntry {
    /* 00 */ u16 mPokemonId;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mWeight;
    /* 06 */ u16 mDirection;
    /* 08 */ u8 mStartKind;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[2];
};

struct YakumonoSpawnTable {
    /* 00 */ YakumonoSpawnEntry *mEntries;
    /* 04 */ u16 mEntryCount;
    /* 06 */ u16 mTotalWeight;
    /* 08 */ u16 mTriggerDistance;
    /* 0a */ u8 pad_0a[2];
};

struct MapObjectSpawnView {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ YakumonoSpawnTable *mOption;
};

BOOL IsYakumonoPointHidden(Yakumono *yakumono, Vec3 *point);
void InitYakumonoSegmentChain(Yakumono *yakumono);
void InitYakumonoSpawns(Yakumono *yakumono);
void StartYakumonoSpawnAction(Yakumono *yakumono);
BOOL TryStartNearbyYakumonoAction(Yakumono *yakumono);
void AdvanceYakumonoExtraSpawn(Yakumono *yakumono);
void AdvanceYakumonoExtras(Yakumono *yakumono);
void DrawYakumonoExtras(Yakumono *yakumono);
void func_02093704(Yakumono *yakumono, s32 partyIndex);
void func_020936cc(Yakumono *yakumono, s32 number);
void func_02093698(Yakumono *yakumono, s32 fadeFrames);
void SetYakumonoVolumeByDistance(Yakumono *yakumono);

typedef struct Unk020f398cE {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u8 mUnk_0c;
} Unk020f398cE;

typedef struct Unk020f398cC {
    /* 00 */ u8 pad_00[0x2];
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03[0x1f];
    /* 22 */ u16 mSpeciesNo;
    /* 24 */ u8 pad_24[0x8];
    /* 2c */ Unk020f398cD *mWazaData;
    /* 30 */ Unk020f398cE *mUnk_30;
} Unk020f398cC;

typedef struct Unk020942a0 {
    /* 000 */ u8 pad_000[0x4f8];
    /* 4f8 */ s32 mUnk_4f8;
} Unk020942a0;

BOOL HasYakumonoSegmentChain(Yakumono *yakumono);
