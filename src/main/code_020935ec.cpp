#include "main/code_020935ec.h"
#include "main/code_02003260.h"
#include "main/code_020148d4.h"
#include "main/code_0202c42c.h"
#include "main/code_02044bd4.h"
#include "main/code_02091280.h"
#include "main/code_020346f0.h"
#include "main/code_02006e10.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020450c4.h"
#include "main/code_02044af8.h"
#include "main/code_02045748.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b132c.h"
#include "main/code_020567c4.h"
#include "main/code_0209215c.h"
#include "main/code_020020d4.h"
#include "main/code_01ff8000.h"
#include "main/code_02098a3c.h"
#include "main/code_02048acc.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "main/code_0209442c.h"
#include "main/code_02006dbc.h"
#include "main/code_020147d4.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_020b7ac8.h"
#include "main/code_0200a0d8.h"
#include "main/code_02001afc.h"
#include "main/code_020a604c.h"
#include "main/code_02047210.h"
#include "main/code_0203f27c.h"

#pragma thumb off

s32 Yakumono::GetShownKind() {
    if (mListEntry != 0 && mListEntry->mSpecies != 0) {
        return 3;
    }
    return GetCharacterKind();
}

s32 Yakumono::GetShownId() {
    if (mListEntry != 0 && mListEntry->mSpecies != 0) {
        return mListEntry->mSpecies;
    }
    return GetCharacterId();
}

s32 Yakumono::GetZukanNo() {
    if (mListEntry != 0 && mListEntry->mSpecies != 0) {
        return gPokemonDataTable->mEntries[mListEntry->mSpecies].mRecord->mSpeciesNo;
    }
    return GetNoInKind();
}

s32 Yakumono::GetMapIconKind() {
    if (IsCharacterShownOnMap(this) != 0 && mListEntry != 0) {
        switch (mListEntry->mMapIconKind) {
            case 1:
                if (mListEntry->mSpecies != 0) {
                    return 3;
                }
                return 5;
            case 2:
                return 2;
            case 3:
                return 3;
            case 4:
                return 4;
            case 5:
                return 5;
            case 6:
                return 6;
        }
    }
    return Character::GetMapIconKind();
}

BOOL Yakumono::HasMapIcon() {
    if (mListEntry != 0 && mListEntry->mMapIconKind != 0) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb on

#pragma thumb off

BOOL HasYakumonoSegmentChain(Yakumono *yakumono) {
    return yakumono->mSegmentChain != 0;
}
#pragma thumb on

#pragma thumb off

static inline int HasYakumonoExtras(Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = yakumono->mListEntry;
    if (info != 0) {
        if (info->mExtraKind == 1) {
            result = 1;
        }
    }
    return result;
}

static inline int IsStartSelfSpawning(Yakumono *yakumono) {
    int result = 0;
    YakumonoListEntry *info = *(YakumonoListEntry *const *) &yakumono->mListEntry;
    if (info != 0) {
        if (info->mAutoReacts != 0) {
            result = 1;
        }
    }
    return result;
}

static inline s32 NextRandomBelow(RandomState *random, u32 limit) {
    u32 high;
    random->mValue *= RANDOM_MULTIPLIER;
    high = random->mValue;
    random->mValue *= RANDOM_MULTIPLIER;
    return ((u64) ((high & 0xffff0000) | (random->mValue >> 16)) * limit) >> 32;
}

// Points behind the depth set with the segment chain are not shown
BOOL IsYakumonoPointHidden(Yakumono *yakumono, Vec3 *point) {
    return point->z < yakumono->mClipZ;
}

// For the kind that has a segment chain, builds it and lays its first trail
void InitYakumonoSegmentChain(Yakumono *yakumono) {
    s32 i;
    s32 j;
    s32 z;
    if (yakumono->mListEntry != 0 && yakumono->mListEntry->mExtraKind != 4 && yakumono->mListEntry->mExtraKind == 5) {
        Vec3 start = *yakumono->GetPosition();
        yakumono->mSegmentChain = new SegmentChain((Pokemon *) yakumono, 119);
        if (yakumono->mSegmentChain->mData != 0) {
            yakumono->mSegmentChain->mFlags |= 1;
        } else {
            yakumono->mSegmentChain->mFlags &= ~1;
        }
        Vec3 point = start;
        z = start.z;
        i = 5;
        if (i >= 0) {
            z = start.z;
            do {
                for (j = 3; j >= 0; j--) {
                    s32 angle = j * 0x1922;
                    s32 sine;
                    if (angle >= 0) {
                        sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    point.x = start.x + MUL_FIXED12_ROUNDED(sine, 0x800);
                    point.z = z - (j + (i << 2)) * 0x1800;
                    ExtendTrailTo(yakumono->mSegmentChain, &point);
                }

                i--;
            } while (i >= 0);
        }
        yakumono->mClipZ = z - 0xc000;
    }
}

static inline Map *FindYakumonoMap(Yakumono *yakumono) {
    MapMgr *mapMgr = gMapMgr;
    Vec3 *position = yakumono->GetPosition();
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != 0) {
            if (mapMgr->mMaps[i]->ContainsPoint(position) != 0) {
                return mapMgr->mMaps[i];
            }
        }
    }
    return 0;
}

// Fills the spawn slots: a weighted pick where the map object lists choices, else a fixed species
void InitYakumonoSpawns(Yakumono *yakumono) {
    MapObjectSpawnView *spawn;
    s32 i;
    s32 k;
    spawn = 0;
    if (yakumono->mSpawnId != -1) {
        Map *map = yakumono->MapAccess::mAccessMap;
        if (map == 0) {
            map = FindYakumonoMap(yakumono);
        }
        spawn = FindMapObjectSpawn(map, yakumono->mSpawnId);
    }
    for (i = 0; i < 4; i++) {
        yakumono->mUnk_5d4[i].mUnk_10 = 0;
        yakumono->mUnk_5d4[i].mUnk_12 = 0;
        yakumono->mUnk_5d4[i].mUnk_14 = 0;
        yakumono->mUnk_5d4[i].mUnk_18 = 0;
        yakumono->mUnk_5d4[i].mUnk_1b = 0;
        yakumono->mUnk_5d4[i].mUnk_1a = 0;
        if (yakumono->mListEntry != 0) {
            YakumonoReaction *action = &yakumono->mListEntry->mReactions[i];
            if (action->mSpawnsPokemon != 0) {
                if (spawn != 0 && spawn->mOption != 0) {
                    YakumonoSpawnTable *table = &spawn->mOption[i];
                    if (table->mEntryCount != 0 && (u32) table->mEntries > 0x2000000) {
                        s32 roll = RandomBelow(&gMapMgr->mRandom, table->mTotalWeight);
                        YakumonoSpawnEntry *entry = table->mEntries;
                        for (k = 0; k < table->mEntryCount; entry++, k++) {
                            if (roll > entry->mWeight) {
                                roll -= entry->mWeight;
                            } else {
                                yakumono->mUnk_5d4[i].mUnk_10 = entry->mPokemonId;
                                yakumono->mUnk_5d4[i].mUnk_12 = entry->mUnk_02;
                                yakumono->mUnk_5d4[i].mUnk_14 = table->mTriggerDistance << 9;
                                yakumono->mUnk_5d4[i].mUnk_18 = entry->mDirection;
                                yakumono->mUnk_5d4[i].mUnk_1b = entry->mUnk_09;
                                yakumono->mUnk_5d4[i].mUnk_1a = entry->mStartKind;
                                break;
                            }
                        }
                    }
                } else {
                    s32 fixedId = action->mSpecies;
                    if (fixedId != 0) {
                        yakumono->mUnk_5d4[i].mUnk_10 = fixedId;
                    }
                }
                if (yakumono->mUnk_5d4[i].mUnk_10 != 0) {
                    PokemonRecord *record = gPokemonDataTable->mEntries[yakumono->mUnk_5d4[i].mUnk_10].mRecord;
                    if (yakumono->MapAccess::mAccessMap != 0) {
                        u16 speciesNo = record->mSpeciesNo;
                        u8 *speciesCounts = yakumono->MapAccess::mAccessMap->mSpeciesCaptureCounts;
                        if (speciesCounts != 0) {
                            speciesCounts[speciesNo] &= 1;
                        }
                    }
                }
            }
        }
    }
    yakumono->mSpawnsChosen = 1;
}

void Yakumono::UpdateMoveInput() {
    mMoveInputX = 0;
    mMoveInputY = 0;
}

void StartYakumonoSpawnAction(Yakumono *yakumono) {
    s32 i;
    if (yakumono->mState == YAKUMONO_STATE_REST && yakumono->mListEntry != 0 && yakumono->mYakumonoData != 0) {
        if (IsStartSelfSpawning(yakumono) != 0) {
            for (i = 0; i < 4; i++) {
                YakumonoReaction *action = &yakumono->mListEntry->mReactions[i];
                if (action->mSpecies != 0) {
                    StartYakumonoReaction(yakumono, action, -1);
                    break;
                }
            }
        }
    }
}

Vec3 Yakumono::GetCellRectCorner(s32 corner) {
    Vec3 offset;
    YakumonoListEntry *entry;
    offset.z = 0;
    offset.y = 0;
    offset.x = 0;
    entry = mListEntry;
    if (entry != NULL && entry->mCellRectKind != 0) {
        switch (corner) {
            case 0:
                offset.x = entry->mCellRectMinX << 9;
                offset.z = -(entry->mCellRectMaxZ << 9);
                break;
            case 1:
                offset.x = entry->mCellRectMinX << 9;
                offset.z = -(entry->mCellRectMinZ << 9);
                break;
            case 2:
                offset.x = entry->mCellRectMaxX << 9;
                offset.z = -(entry->mCellRectMinZ << 9);
                break;
            case 3:
                offset.x = entry->mCellRectMaxX << 9;
                offset.z = -(entry->mCellRectMaxZ << 9);
                break;
        }
    }
    return offset;
}

// Starts the action of the first filled slot when a party is near enough
BOOL TryStartNearbyYakumonoAction(Yakumono *yakumono) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (yakumono->mUnk_5d4[i].mUnk_14 > 0 && yakumono->mUnk_5d4[i].mUnk_10 != 0) {
            s32 playerCount = gGameData->mPlayerCount;
            for (j = 0; j < playerCount; j++) {
                Vec3 offset;
                Vec3 position;
                Vec3 *source;
                Party *party = &gGameData->mParties[j];
                Vec3 *partyPosition = &party->mPosition;
                offset.x = partyPosition->x;
                offset.y = partyPosition->y;
                offset.z = partyPosition->z;
                source = yakumono->GetPosition();
                position.x = source->x;
                position.y = source->y;
                position.z = source->z;
                SubtractFromVec(&offset, position);
                if (VEC_Mag(&offset) < yakumono->mUnk_5d4[i].mUnk_14) {
                    YakumonoReaction *action = &yakumono->mListEntry->mReactions[i];
                    ClearYakumonoTotals(yakumono);
                    StartYakumonoReaction(yakumono, action, j);
                    yakumono->mTriggeredByPlayer = 1;
                    return TRUE;
                }
            }
            return FALSE;
        }
    }
    return FALSE;
}

// For the kind with extras, adds a billboard about once a second until there are three
void AdvanceYakumonoExtraSpawn(Yakumono *yakumono) {
    s32 i;
    Billboard *billboard;
    if (HasYakumonoExtras(yakumono) != 0) {
        yakumono->mScatterFrames++;
        if (yakumono->mScatterFrames > 60) {
            for (i = 0; i < 3; i++) {
                if (yakumono->mScatterBillboards[i] == 0) {
                    break;
                }
            }
            if (i < 3) {
                billboard = CreateBillboard(gBillboardPool, yakumono->mObjDescs[0]);
                yakumono->mScatterBillboards[i] = billboard;
                if (billboard != 0) {
                    s32 percent;
                    s32 scale;
                    Vec3 scaleVec;
                    SetBillboardColor(*billboard, 0x7fff);
                    percent = yakumono->mDrawDesc->mScalePercent;
                    if (percent == 100) {
                        scale = 0x1000;
                    } else {
                        scale = (percent << 12) / 100;
                    }
                    SetVec(&scaleVec, scale << 4, scale << 4, 0x1000);
                    billboard->mScale.x = scaleVec.x;
                    billboard->mScale.y = scaleVec.y;
                    billboard->mScale.z = scaleVec.z;
                    Vec3 position = *yakumono->GetPosition();
                    position.x += NextRandomBelow(&gMapMgr->mRandom, 0x7fff) - 0x3fff;
                    position.z += NextRandomBelow(&gMapMgr->mRandom, 0x7fff) - 0x3fff;
                    SetBillboardPosition(*billboard, position);
                    billboard->mPaletteRow = yakumono->mPaletteRow;
                }
            }
            yakumono->mScatterFrames = 0;
        }
    }
}

void AdvanceYakumonoExtras(Yakumono *yakumono) {
    s32 i;
    if (HasYakumonoExtras(yakumono) != 0 && (yakumono->mCharacterFlags & 0x400) != 0) {
        for (i = 0; i < 3; i++) {
            Billboard *billboard = yakumono->mScatterBillboards[i];
            if (billboard != 0) {
                AdvanceBillboardAnim(billboard);
                if (IsAnimEnding(&billboard->mAnim, billboard->Billboard::mData) != 0) {
                    Vec3 position = *yakumono->GetPosition();
                    position.x += NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
                    position.z += NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
                    SetBillboardPosition(*billboard, position);
                }
            }
        }
        if (IsAnimEnding(&yakumono->mAnim, yakumono->Billboard::mData) != 0) {
            yakumono->mShakeX = NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
            yakumono->mShakeZ = NextRandomBelow(&gMapMgr->mRandom, 0x3fff) - 0x1fff;
        }
    }
}

void DrawYakumonoExtras(Yakumono *yakumono) {
    s32 i;
    if (HasYakumonoExtras(yakumono) != 0) {
        for (i = 0; i < 3; i++) {
            if (yakumono->mScatterBillboards[i] != 0) {
                yakumono->mScatterBillboards[i]->Billboard::Draw();
            }
        }
    }
}

void RecordPlayerYakumonoReaction(Yakumono *yakumono, s32 partyIndex) {
    PlayerRecord *player;
    if (partyIndex == -1) {
        return;
    }
    if (yakumono->GetNoInKind() == 0) {
        return;
    }
    player = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[partyIndex]];
    NopRecordYakumonoReaction(player, yakumono->GetNoInKind());
    if (yakumono->mYakumonoData != 0 && yakumono->mYakumonoData->mSecondYakumonoId != 0) {
        NopRecordYakumonoReaction(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[partyIndex]],
                                  yakumono->mYakumonoData->mSecondYakumonoId);
    }
}

void func_020936cc(Yakumono *yakumono, s32 number) {
    if (number < 200) {
        (&yakumono->mFgmHandle)->Play(number);
    } else {
        PlaySharedStream(&yakumono->mStreamSound, number, 1);
    }
}

void func_02093698(Yakumono *yakumono, s32 fadeFrames) {
    (&yakumono->mFgmHandle)->Stop(fadeFrames);
    StopSharedStream(&yakumono->mStreamSound, fadeFrames);
}

enum Unk020935ecA { Unk020935ecA_0 = 10000 };

// Volume falls off with the screen distance from the centre
void SetYakumonoVolumeByDistance(Yakumono *yakumono) {
    ScreenPoint screenPoint = GetMapScreenPosition(&yakumono->MapAccess::mAccessMap, yakumono->GetPosition());
    s32 x = screenPoint.mX - 128;
    s32 y;
    if (x < 0) {
        x = -x;
    }
    y = screenPoint.mY - 96;
    if (y < 0) {
        y = -y;
    }
    if (x <= y) {
        x = y;
    }
    if (x < 80) {
        x = 127;
    } else if (x > 200) {
        x = 0;
    } else {
        Unk020935ecA scale = Unk020935ecA_0;
        x = (x - 200) * 127 * scale / -1200000;
    }
    (&yakumono->mFgmHandle)->SetVolume(x);
}
#pragma thumb on
