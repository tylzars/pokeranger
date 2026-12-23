#include "Map/terrain_params_and_gene_lists.h"
#include "Save/play_stats_get.h"
#include "Save/game_data.h"
#include "Math/random_below.h"
#include "Memory/new_and_block_alloc.h"
#include "Memory/new_and_delete.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Menu/menu_screens.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "file_open_read_and_seek.h"
#include "Character/character_mgr.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map.h"
#include "Map/spawn_slot.h"
#include "Character/script_control_create.h"
#include "Player/player_states_and_movement.h"
#include "File/compressible_file.h"
#include "Map/map_special.h"

#pragma thumb on

GeneList *gGeneList;

s32 GetTerrainSpeedScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainSpeedScale(terrain);
}

s32 GetTerrainAccelScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainAccelScale(terrain);
}

s32 GetTerrainDecelScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainDecelScale(terrain);
}

u32 GetMapTintColor0(Map **map) {
    if (*map != NULL) {
        return GetMapDarkTintColor(*map);
    }
    return 0x7fff;
}

u32 GetMapTintColor3(Map **map) {
    if (*map != NULL) {
        return GetMapExtraTintColor(*map);
    }
    return 0x7fff;
}

Vec3 GetMapRecordOrCenter(Map **map, s32 unused) {
    return ComputeMapRecordOrCenter(*map);
}

s32 GetTerrainStepFgm(Map **map, u32 mask) {
    return GetMapTerrainStepFgm(*map, mask);
}

GeneList::GeneList() {
    CompressibleFile file;
    DataFile dataFile;
    u32 size;
    u8 *data;
    mRandom.mSeed = 7;
    mRandom.mValue = 7;
    mFileData = NULL;
    gGeneList = this;
    InitAndOpenFile(&file, "map/gene_csv");
    mFileData = (u8 *) AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mFileData, 0);
    DC_FlushRange(mFileData, GetFileDataSize(&file));
    size = GetFileDataSize(&file);
    data = mFileData;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, data, size);
    mGeneTable = (GeneListEntry *) FindDataFileEntry(&dataFile, "genelist");
    mScoreTable = (GeneScore *) FindDataFileEntry(&dataFile, "SCORE");
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

GeneList::~GeneList() {
    gGeneList = NULL;
    if (mFileData != NULL) {
        FreeBlock(mFileData);
    }
}

u32 PickGeneListItem(GeneList *list, s32 row) {
    s32 total = 0;
    s32 roll;
    GeneListEntry *entry = &list->mGeneTable[row];
    GenePick *item = entry->mPicks;
    GenePick *pick;
    while (item->mPokemonId != 0) {
        total += item->mWeight;
        item++;
    }

    roll = RandomBelow(&list->mRandom, total);
    for (pick = entry->mPicks; pick->mPokemonId != 0; pick++) {
        if (roll > pick->mWeight) {
            roll -= pick->mWeight;
        } else {
            return pick->mPokemonId;
        }
    }

    return 0;
}

u32 GetGeneScore(GeneList *list, u32 geneId) {
    GeneScore *entry = list->mScoreTable;
    if (entry != NULL) {
        while (entry->mGeneId != 0) {
            if (entry->mGeneId == geneId) {
                return entry->mScore;
            }
            entry++;
        }
    }
    return 0;
}

GeneConditions::GeneConditions() {
    s32 i;
    mElapsedFrames = 0;
    for (i = 0; i < GENE_ENTRY_COUNT; i++) {
        mEntries[i].mInEffect = 0;
        mEntries[i].mActivationPending = 0;
        mEntries[i].mBlocked = 0;
        mEntries[i].mRevoked = 0;
        mEntries[i].mUsedOnMap = 0;
        mEntries[i].mUnk_05 = 0;
        mEntries[i].mMetFrames = 0;
        mEntries[i].mCaptureCount = 0;
        mEntries[i].mUpdateCount = 0;
    }
    mStatCondition2Met = GetStat(gPlayStats, 0x11200018) > 0x1388 ? 1 : 0;
    mStatCondition1Met = GetStat(gPlayStats, 0x11200016) > 0xdac ? 1 : 0;
    mStatCondition3Met = GetStat(gPlayStats, 0x11200014) > 0xc350 ? 1 : 0;
    mStatCondition4Met = GetStat(gPlayStats, 0x1100001c) != 0 ? 1 : 0;
}

GeneConditions::~GeneConditions() {}

// A gene list row whose conditions hold long enough takes effect and blocks or revokes the rows it names
void AdvanceGeneConditions(GeneConditions *geneState, Map *map) {
    GeneListEntry *row;
    s32 activated = 0;
    s32 anyBlocked = 0;
    s32 i;
    s32 j;
    s32 slot;
    geneState->mElapsedFrames++;
    for (i = 0; i < GENE_ENTRY_COUNT; i++) {
        GeneConditionEntry *entry = &geneState->mEntries[i];
        if (entry->mUsedOnMap != 0 && entry->mInEffect == 0 && entry->mRevoked == 0) {
            s32 met = 1;
            row = &gGeneList->mGeneTable[i];
            if (row->mUnk_0a != 0 && entry->mUnk_05 == 0) {
                met = 0;
            }
            if (row->mStatCondition == 1) {
                if (geneState->mStatCondition1Met == 0) {
                    met = 0;
                }
            } else if (row->mStatCondition == 2) {
                if (geneState->mStatCondition2Met == 0) {
                    met = 0;
                }
            } else if (row->mStatCondition == 3) {
                if (geneState->mStatCondition3Met == 0) {
                    met = 0;
                }
            } else if (row->mStatCondition == 4) {
                if (geneState->mStatCondition4Met == 0) {
                    met = 0;
                }
            }
            if (row->mTideCondition == 1) {
                MapSpecial *special = map->mSpecial;
                if ((special != NULL ? special->IsTideKind2() : 0) == 0) {
                    met = 0;
                }
            } else if (row->mTideCondition == 2) {
                MapSpecial *special = map->mSpecial;
                if ((special != NULL ? special->IsTideKind1() : 0) == 0) {
                    met = 0;
                }
            } else if (row->mTideCondition == 3) {
                MapSpecial *special = map->mSpecial;
                if ((special != NULL ? special->IsTideKind0() : 0) == 0) {
                    met = 0;
                }
            }
            if (row->mRequiresCompe != 0 && map->mIsCompe == 0) {
                met = 0;
            }
            if (row->mRequiredIndex != 0 && geneState->mEntries[row->mRequiredIndex].mInEffect == 0) {
                met = 0;
            }
            if (row->mRequiredCaptureCount != 0 && row->mCaptureCountMode != 0 &&
                row->mRequiredCaptureCount > entry->mCaptureCount) {
                met = 0;
            }
            if (row->mDelaySeconds != 0 && row->mDelaySeconds * 60 > geneState->mElapsedFrames) {
                met = 0;
            }
            if (met != 0) {
                entry->mMetFrames++;
            } else {
                entry->mMetFrames = 0;
            }
            if (row->mRequiredMetSeconds != 0 && row->mRequiredMetSeconds * 60 > entry->mMetFrames) {
                met = 0;
            }
            if (met != 0) {
                entry->mActivationPending = 1;
                entry->mCaptureCount = 0;
                entry->mMetFrames = 0;
                activated = 1;
            }
        }
    }
    if (activated != 0) {
        for (slot = 0; slot < GENE_ENTRY_COUNT; slot++) {
            GeneConditionEntry *entry = &geneState->mEntries[slot];
            if (entry->mActivationPending != 0) {
                row = &gGeneList->mGeneTable[slot];
                if (row->mBlockGeneId != 0) {
                    for (s32 other = 0; other < GENE_ENTRY_COUNT; other++) {
                        s32 geneId = gGeneList->mGeneTable[other].mGeneId;
                        if (geneId == row->mBlockGeneId) {
                            geneState->mEntries[other].mBlocked = 1;
                            anyBlocked = 1;
                        }
                    }
                }
                if (row->mBlockIndex != 0) {
                    geneState->mEntries[row->mBlockIndex].mBlocked = 1;
                    anyBlocked = 1;
                }
                if (row->mRevokeGeneId != 0) {
                    for (s32 other = 0; other < GENE_ENTRY_COUNT; other++) {
                        s32 geneId = gGeneList->mGeneTable[other].mGeneId;
                        if (geneId == row->mRevokeGeneId) {
                            geneState->mEntries[other].mRevoked = 1;
                            anyBlocked = 1;
                        }
                    }
                }
                if (row->mRevokeIndex != 0) {
                    geneState->mEntries[row->mRevokeIndex].mRevoked = 1;
                    anyBlocked = 1;
                }
                entry->mBlocked = 0;
                entry->mInEffect = 1;
                entry->mActivationPending = 0;
                entry->mUpdateCount++;
            }
        }
    }
    if (anyBlocked != 0) {
        for (j = 0; j < GENE_ENTRY_COUNT; j++) {
            GeneConditionEntry *entry = &geneState->mEntries[j];
            if (entry->mInEffect != 0) {
                if (entry->mBlocked != 0 || entry->mRevoked != 0) {
                    row = &gGeneList->mGeneTable[j];
                    if (row->mUnblocksWhenSuppressed != 0) {
                        if (row->mBlockGeneId != 0) {
                            for (s32 other = 0; other < GENE_ENTRY_COUNT; other++) {
                                s32 geneId = gGeneList->mGeneTable[other].mGeneId;
                                if (geneId == row->mBlockGeneId) {
                                    geneState->mEntries[other].mBlocked = 0;
                                }
                            }
                        }
                        if (row->mBlockIndex != 0) {
                            geneState->mEntries[row->mBlockIndex].mBlocked = 0;
                        }
                    }
                    if (row->mUnrevokesWhenSuppressed != 0) {
                        if (row->mRevokeGeneId != 0) {
                            for (s32 other = 0; other < GENE_ENTRY_COUNT; other++) {
                                s32 geneId = gGeneList->mGeneTable[other].mGeneId;
                                if (geneId == row->mRevokeGeneId) {
                                    geneState->mEntries[other].mRevoked = 0;
                                }
                            }
                        }
                        if (row->mRevokeIndex != 0) {
                            geneState->mEntries[row->mRevokeIndex].mRevoked = 0;
                        }
                    }
                }
                if (entry->mRevoked != 0) {
                    entry->mInEffect = 0;
                }
                entry->mUpdateCount++;
            }
        }
    }
    if (geneState->mElapsedFrames % 60 == 0) {
        for (i = 0; i < GENE_ENTRY_COUNT; i++) {
            if (geneState->mEntries[i].mUpdateCount > 5) {
                break;
            }
        }
        for (j = 0; j < GENE_ENTRY_COUNT; j++) {
            geneState->mEntries[j].mUpdateCount = 0;
        }
    }
}

BOOL CanPickGeneListItem(GeneConditions *geneState, s32 index) {
    if (geneState->mEntries[index].mInEffect != 0 && geneState->mEntries[index].mBlocked == 0) {
        if (gGeneList->mGeneTable[index].mCanRepick != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void AddGeneConditionHits(GeneConditions *geneState, Character *object, s32 row) {
    s32 kind = object->GetCharacterId();
    u32 geneId = gGeneList->mGeneTable[row].mGeneId;
    s32 i;
    for (i = 0; i < GENE_ENTRY_COUNT; i++) {
        GeneConditionEntry *entry = &geneState->mEntries[i];
        if (entry->mUsedOnMap != 0) {
            GeneListEntry *entryRow = &gGeneList->mGeneTable[i];
            if (entryRow->mCaptureCountMode == GENE_CAPTURES_TOTAL) {
                u16 wanted = entryRow->mCaptureGeneId;
                if ((wanted != 0 && wanted == geneId) || entryRow->mFirstCaptureTypeId == kind ||
                    entryRow->mSecondCaptureTypeId == kind || entryRow->mThirdCaptureTypeId == kind) {
                    entry->mCaptureCount++;
                }
            } else if (entryRow->mCaptureCountMode == GENE_CAPTURES_IN_A_ROW) {
                u16 wanted = entryRow->mCaptureGeneId;
                if ((wanted != 0 && wanted == geneId) || entryRow->mFirstCaptureTypeId == kind ||
                    entryRow->mSecondCaptureTypeId == kind || entryRow->mThirdCaptureTypeId == kind) {
                    entry->mCaptureCount++;
                } else {
                    entry->mCaptureCount = 0;
                }
            }
        }
    }
}
