#pragma once

#include "types.h"
#include "Yakumono/yakumono_state_update.h"

struct Yakumono;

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
void RecordPlayerYakumonoReaction(Yakumono *yakumono, s32 partyIndex);
void PlayYakumonoSound(Yakumono *yakumono, s32 number);
void StopYakumonoSound(Yakumono *yakumono, s32 fadeFrames);
void SetYakumonoVolumeByDistance(Yakumono *yakumono);

BOOL HasYakumonoSegmentChain(Yakumono *yakumono);
