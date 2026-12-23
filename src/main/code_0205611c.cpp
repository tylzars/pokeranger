#include "main/code_0205611c.h"
#include "main/code_0201a5c8.h"
#include "main/code_020148d4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0206fd84.h"
#include "code_020c833c.h"
#include "file_archive_access_7.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_020027b8.h"
#include "main/code_02007bc4.h"
#include "main/code_020b44a0.h"
#include "main/code_0205b6a0.h"

#pragma thumb on

GeneList *gGeneList;

s32 GetTerrainSpeedScale(Map **map, s32 terrain) {
    return GetMapTerrainSpeedScale(*map, terrain);
}

s32 GetTerrainAccelScale(Map **map, s32 terrain) {
    return GetMapTerrainAccelScale(*map, terrain);
}

s32 GetTerrainDecelScale(Map **map, s32 terrain) {
    return GetMapTerrainDecelScale(*map, terrain);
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

static inline BOOL IsGeneListFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

GeneList::GeneList() {
    CompressibleFile file;
    DataFile dataFile;
    u32 size;
    u8 *data;
    mRandom.mSeed = 7;
    mRandom.mValue = 7;
    mFileData = 0;
    gGeneList = this;
    InitAndOpenFile(&file, "map/gene_csv");
    mFileData = (u8 *) AllocBlock(GetFileDataSize(&file) * (this != 0 ? 1 : 1));
    ReadFileData(&file, mFileData, 0);
    DC_FlushRange(mFileData, GetFileDataSize(&file));
    size = GetFileDataSize(&file);
    data = mFileData;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, data, size);
    mGeneTable = (GeneListEntry *) FindDataFileEntry(&dataFile, "genelist");
    mScoreTable = (GeneScore *) FindDataFileEntry(&dataFile, "SCORE");
    if (IsGeneListFileOpen(&file) != 0) {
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

GeneConditions *InitGeneConditions(GeneConditions *geneState) {
    s32 i;
    geneState->mElapsedFrames = 0;
    for (i = 0; i < GENE_ENTRY_COUNT; i++) {
        geneState->mEntries[i].mInEffect = 0;
        geneState->mEntries[i].mActivationPending = 0;
        geneState->mEntries[i].mBlocked = 0;
        geneState->mEntries[i].mRevoked = 0;
        geneState->mEntries[i].mUsedOnMap = 0;
        geneState->mEntries[i].mUnk_05 = 0;
        geneState->mEntries[i].mMetFrames = 0;
        geneState->mEntries[i].mCaptureCount = 0;
        geneState->mEntries[i].mUpdateCount = 0;
    }
    geneState->mStatCondition2Met = GetStat(gPlayStats, 0x11200018) > 0x1388 ? 1 : 0;
    geneState->mStatCondition1Met = GetStat(gPlayStats, 0x11200016) > 0xdac ? 1 : 0;
    geneState->mStatCondition3Met = GetStat(gPlayStats, 0x11200014) > 0xc350 ? 1 : 0;
    geneState->mStatCondition4Met = GetStat(gPlayStats, 0x1100001c) != 0 ? 1 : 0;
    return geneState;
}

void NopGeneConditions(GeneConditions *geneState) {}

s32 NopIsTideKind2() {
    return 0;
}

s32 NopIsTideKind1() {
    return 0;
}

s32 NopIsTideKind0() {
    return 0;
}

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
                MapSpecial *o = map->mSpecial;
                if ((o != NULL ? o->IsTideKind2() : 0) == 0) {
                    met = 0;
                }
            } else if (row->mTideCondition == 2) {
                MapSpecial *o = map->mSpecial;
                if ((o != NULL ? o->IsTideKind1() : 0) == 0) {
                    met = 0;
                }
            } else if (row->mTideCondition == 3) {
                MapSpecial *o = map->mSpecial;
                if ((o != NULL ? o->IsTideKind0() : 0) == 0) {
                    met = 0;
                }
            }
            if (row->mUnk_0c != 0 && map->mIsCompe == 0) {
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

void AddGeneConditionHits(GeneConditions *geneState, Unk02003260A *object, s32 row) {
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
