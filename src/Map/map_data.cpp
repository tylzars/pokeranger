#include "Map/map_data.h"
#include "Map/map_bmp_data.h"
#include "Memory/new_and_block_alloc.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "File/compressible_file_open.h"
#include "Menu/menu_screens.h"
#include "Character/character_mgr.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "File/compressible_file.h"
#include "Memory/new_and_delete.h"
#include "Mission/mission_data_and_triggers.h"
#include "Collision/cell_terrain.h"
#include "Map/map.h"
#include "Runtime/string_append_and_compare.h"

static inline MapTerrainRecord *GetTerrainRecord(s32 terrainIndex) {
    MapMgr *mapMgr = gMapMgr;
    u32 bits = 1 << terrainIndex;
    s32 i;
    if (bits != 0) {
        for (i = 0; i < 32; i++) {
            if ((bits & 1) != 0) {
                return &mapMgr->mAttrParams[i];
            }
            bits >>= 1;
        }
    }
    return NULL;
}

// Finds the tiles, palette and screen inside graphics files that were stored whole, headers and all.
inline void MapData::LocateGraphicsBlocks(const u8 *charFile, const u8 *screenFile, const u8 *paletteFile) {
    const u8 *chunk;
    s32 k;
    s32 chunkCount;
    u8 *charData;
    s32 charSize;
    const u8 *paletteData;
    s32 paletteSize;
    s32 screenWidth;
    s32 screenHeight;
    u16 *screenData;
    if (charFile != NULL && strncmp(charFile, "NCCG", 4) == 0) {
        chunkCount = ((charFile[15] << 8) + charFile[14]);
        chunk = charFile + ((charFile[13] << 8) + charFile[12]);
        for (k = 0; k < chunkCount; k++) {
            if (strncmp(chunk, "CHAR", 4) == 0) {
                u32 widthTiles = (chunk[8] + ((chunk[9] << 8) + ((chunk[11] << 24) + (chunk[10] << 16))));
                u32 heightTiles = (chunk[12] + ((chunk[13] << 8) + ((chunk[15] << 24) + (chunk[14] << 16))));
                charData = (u8 *) (chunk + 20);
                // The colour depth of the tiles decides their size in bytes.
                if ((chunk[16] + ((chunk[17] << 8) + ((chunk[19] << 24) + (chunk[18] << 16)))) == 0) {
                    charSize = (widthTiles * heightTiles) << 5;
                } else {
                    charSize = (widthTiles * heightTiles) << 6;
                }
                break;
            } else if (strncmp(chunk, "ATTR", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "LINK", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "CMNT", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "EXTR", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            }
        }
    }
    if (paletteFile != NULL && strncmp(paletteFile, "NCCL", 4) == 0) {
        chunkCount = ((paletteFile[15] << 8) + paletteFile[14]);
        chunk = paletteFile + ((paletteFile[13] << 8) + paletteFile[12]);
        for (k = 0; k < chunkCount; k++) {
            if (strncmp(chunk, "PALT", 4) == 0) {
                u32 paletteCount = (chunk[12] + ((chunk[13] << 8) + ((chunk[15] << 24) + (chunk[14] << 16))));
                paletteData = chunk + 16;
                if ((chunk[8] + ((chunk[9] << 8) + ((chunk[11] << 24) + (chunk[10] << 16)))) == 0x100 &&
                    paletteCount == 16) {
                    paletteSize = 0x2000;
                } else {
                    paletteSize = 0x200;
                }
                break;
            } else if (strncmp(chunk, "CMNT", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "EXTR", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            }
        }
    }
    if (screenFile != NULL && strncmp(screenFile, "NCSC", 4) == 0) {
        chunkCount = ((screenFile[15] << 8) + screenFile[14]);
        chunk = screenFile + ((screenFile[13] << 8) + screenFile[12]);
        for (k = 0; k < chunkCount; k++) {
            if (strncmp(chunk, "SCRN", 4) == 0) {
                screenWidth = (chunk[8] + ((chunk[9] << 8) + ((chunk[11] << 24) + (chunk[10] << 16))));
                screenHeight = (chunk[12] + ((chunk[13] << 8) + ((chunk[15] << 24) + (chunk[14] << 16))));
                screenData = (u16 *) (chunk + 24);
                break;
            } else if (strncmp(chunk, "CLRF", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "CLRC", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "LINK", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "CMNT", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (strncmp(chunk, "EXTR", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            }
        }
    }
    mBgParts[0].mChars = charData;
    mBgParts[0].mPalette = paletteData;
    mBgParts[0].mScreenMap = screenData;
    mBgParts[0].mCharsSize = charSize;
    mBgParts[0].mPaletteSize = paletteSize;
    mBgParts[0].mMapWidth = screenWidth;
    mBgParts[0].mMapHeight = screenHeight;
    mMapCellWidth = 0;
    mMapCellHeight = 0;
    mCellTiles = 0;
    mCollHeader = NULL;
}

// Loads a map's file: terrain settings, backgrounds, animation scripts and collision.
MapData::MapData(s32 mapId) {
    CompressibleFile mapFile;
    const u8 *charFile;
    const u8 *paletteFile;
    const u8 *screenFile;
    DataFile *dataFile;
    MapParams *mapRecord;
    MapTerrainOverride *overrides;
    s32 i;
    s32 k;
    s32 fileSize;
    s32 blockPixelsOrRows;
    mMapId = mapId;
    // An ID out of range falls back to a fixed map.
    if (mMapId < 0 || mMapId >= 278) {
        mMapId = MAP_FOREST_A;
    }
    if (mMapId == MAP_CSHOAL1 || mMapId == MAP_CWATER1) {
        mDefaultCellAttr.mCollision = 1;
        mDefaultCellAttr.mTerrain = 16;
    } else {
        mDefaultCellAttr.mCollision = 1;
        mDefaultCellAttr.mTerrain = 1;
    }
    mapRecord = &gMapMgr->mMapParams[mMapId];
    for (i = 0; i < 2; i++) {
        mBgParts[i].mScreenMap = 0;
        mBgParts[i].mChars = 0;
        mBgParts[i].mPalette = 0;
    }
    InitFile(&mapFile);
    OpenCompressibleFile(&mapFile, mapRecord->mFileName);
    mMapFile = AllocBlock((GetFileDataSize(&mapFile) + 4) >> 2 << 2);
    ReadFileData(&mapFile, mMapFile, 0);
    DC_FlushRange(mMapFile, GetFileDataSize(&mapFile));
    dataFile = new DataFile;
    if (dataFile != NULL) {
        fileSize = GetFileDataSize(&mapFile);
        void *dataBuffer = mMapFile;
        ClearDataFile(dataFile);
        LoadDataFileData(dataFile, dataBuffer, fileSize);
    }
    mData = dataFile;
    // Start from the common terrain settings, then apply this map's overrides.
    for (i = 0; i < 32; i++) {
        MapTerrainParams *record = &GetTerrainRecord(i)->mParams;
        mTerrainParams[i].mCaptureMapId = record->mCaptureMapId;
        mTerrainParams[i].mFirstStepEffectId = record->mFirstStepEffectId;
        mTerrainParams[i].mSecondStepEffectId = record->mSecondStepEffectId;
        mTerrainParams[i].mStepFgmId = record->mStepFgmId;
        mTerrainParams[i].mSurfaceEffectIds = record->mSurfaceEffectIds;
    }
    overrides = mapRecord->mTerrainOverrides;
    if (overrides != NULL) {
        for (i = 0; overrides[i].mTerrainBit != 0; i++) {
            // The first set bit picks the terrain to override.
            u32 bits = overrides[i].mTerrainBit;
            s32 j;
            for (j = 0; j < 32; j++) {
                u32 bit = bits & 1;
                if (bit != 0) {
                    mTerrainParams[j].mCaptureMapId = overrides[i].mParams.mCaptureMapId;
                    mTerrainParams[j].mFirstStepEffectId = overrides[i].mParams.mFirstStepEffectId;
                    mTerrainParams[j].mSecondStepEffectId = overrides[i].mParams.mSecondStepEffectId;
                    mTerrainParams[j].mStepFgmId = overrides[i].mParams.mStepFgmId;
                    mTerrainParams[j].mSurfaceEffectIds = overrides[i].mParams.mSurfaceEffectIds;
                    break;
                }
                bits >>= 1;
            }
        }
    }
    mAnimScripts = (BgAnimCommand **) FindDataFileEntry(mData, "anim_table");
    mArrowSources = FindDataFileEntry(mData, "arrow_mapcoll");
    if (mArrowSources != NULL) {
        mArrowCount = *(s32 *) FindDataFileEntry(mData, "arrow_mapcoll_max");
    } else {
        mArrowCount = 0;
    }
    // Backgrounds come as a streamed bitmap, ready-made tile data or separate graphics blocks.
    if (mapRecord->mUseBmpData == 1) {
        MapBmpData *bmpData = (MapBmpData *) FindDataFileEntry(mData, "bmpdata");
        mBgParts[0].mCharsSize = 0;
        mBgParts[0].mPaletteSize = bmpData->mColorCount << 1;
        blockPixelsOrRows = bmpData->mBlockTiles << 3;
        k = (bmpData->mWidth + 1) / blockPixelsOrRows;
        blockPixelsOrRows = (bmpData->mHeight + 1) / blockPixelsOrRows;
        mBgParts[0].mChars = bmpData->mChars;
        mBgParts[0].mPalette = bmpData->mPalette;
        mBgParts[0].mMapWidth = (u32) bmpData->mWidth >> 3;
        mBgParts[0].mMapHeight = (u32) bmpData->mHeight >> 3;
        mBgParts[0].mScreenMap =
            (u16 *) AllocBlock(bmpData->mBlockTiles * (bmpData->mBlockTiles * (k * blockPixelsOrRows)) * 2);
        mMapCellWidth = k;
        mMapCellHeight = blockPixelsOrRows;
        mCellTiles = bmpData->mBlockTiles;
        mCollHeader = (MapCollHeader *) FindDataFileEntry(mData, "header_mapcoll");
    } else if (mapRecord->mUseMapCgx == 1) {
        s32 *sizes = (s32 *) FindDataFileEntry(mData, "binsize");
        mBgParts[0].mCharsSize = sizes[0];
        mBgParts[0].mPaletteSize = sizes[1];
        mBgParts[0].mChars = FindDataFileEntry(mData, "map_cgx");
        mBgParts[0].mPalette = FindDataFileEntry(mData, "map_pal");
        u16 *screenHeader = (u16 *) FindDataFileEntry(mData, "map_scr");
        mBgParts[0].mMapWidth = screenHeader[0];
        mBgParts[0].mMapHeight = screenHeader[1];
        mBgParts[0].mScreenMap = screenHeader + 2;
        sizes = (s32 *) FindDataFileEntry(mData, "binsize2");
        if (sizes != NULL) {
            mBgParts[1].mCharsSize = sizes[0];
            mBgParts[1].mPaletteSize = sizes[1];
            mBgParts[1].mChars = FindDataFileEntry(mData, "map2_cgx");
            mBgParts[1].mPalette = FindDataFileEntry(mData, "map2_pal");
            screenHeader = (u16 *) FindDataFileEntry(mData, "map2_scr");
            mBgParts[1].mMapWidth = screenHeader[0];
            mBgParts[1].mMapHeight = screenHeader[1];
            mBgParts[1].mScreenMap = screenHeader + 2;
        }
        mMapCellWidth = 0;
        mMapCellHeight = 0;
        mCellTiles = 0;
        mCollHeader = (MapCollHeader *) FindDataFileEntry(mData, "header_mapcoll");
    } else {
        charFile = FindDataFileEntry(mData, "char");
        screenFile = FindDataFileEntry(mData, "scrn");
        paletteFile = FindDataFileEntry(mData, "pltt");
        LocateGraphicsBlocks(charFile, screenFile, paletteFile);
    }
    MapCollEntry *entry;
    MapCollHeader *header = mCollHeader;
    if (header == NULL || header->mCollEntries == NULL) {
        mCollEntryCount = 0;
    } else {
        // The entries run up to where the cell data starts.
        for (entry = header->mCollEntries; entry != NULL; entry++) {
            if (entry >= (MapCollEntry *) header->mCells) {
                mCollEntryCount = entry - header->mCollEntries;
                break;
            }
        }
    }
    if (IsFileOpen(&mapFile) != FALSE) {
        FS_CloseFile(&mapFile);
    }
}

MapData::~MapData() {
    if (mCellTiles != 0) {
        FreeBlock(mBgParts[0].mScreenMap);
    }
    if (mData != NULL) {
        ::operator delete(mData);
    }
    FreeBlock(mMapFile);
}

MapCollEntry *MapData::GetMapCollEntry(s32 entryIndex) {
    if (mCollHeader != NULL && entryIndex > 0) {
        return mCollHeader->mCollEntries + entryIndex;
    }
    return NULL;
}

s32 MapData::FindMapRecordIndex(const char *name) {
    MapCollHeader *table = mCollHeader;
    if (table != NULL) {
        MapRecord *record = table->mRecords;
        if (record != NULL) {
            u32 i;
            u32 count;
            i = 0;
            count = table->mRecordCount;
            for (; i < count; i++, record++) {
                if (strcmp(record->mName, name) == 0) {
                    return i;
                }
            }
            return 0;
        }
    }
    return 0;
}

MapRecord *MapData::GetMapRecord(s32 index) {
    MapCollHeader *table = mCollHeader;
    if (table != NULL) {
        MapRecord *records = table->mRecords;
        if (records != NULL) {
            return &records[index];
        }
    }
    return NULL;
}

// Fixed record index for four map values.
s32 MapData::LookupMapRecordIndex() {
    s32 value = mMapId;
    if (value == 87) {
        return 11;
    }
    if (value == 177) {
        return 8;
    }
    if (value == 100) {
        return 10;
    }
    if (value == 37) {
        return 7;
    }
    return -1;
}
