#include "main/code_020568dc.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_0206fd84.h"
#include "main/code_02003260.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20b0.h"

#pragma thumb on

static inline BOOL IsMapFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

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

inline void MapData::LocateGraphicsBlocks(const u8 *charFile, const u8 *screenFile, const u8 *paletteFile) {
    const u8 *chunk;
    s32 k;
    s32 chunkCount;
    s32 charData;
    s32 charSize;
    const u8 *paletteData;
    s32 paletteSize;
    s32 screenWidth;
    s32 screenHeight;
    s32 screenData;
    if (charFile != NULL && func_020d57d8(charFile, "NCCG", 4) == 0) {
        chunkCount = ((charFile[15] << 8) + charFile[14]);
        chunk = charFile + ((charFile[13] << 8) + charFile[12]);
        for (k = 0; k < chunkCount; k++) {
            if (func_020d57d8(chunk, "CHAR", 4) == 0) {
                u32 widthTiles = (chunk[8] + ((chunk[9] << 8) + ((chunk[11] << 24) + (chunk[10] << 16))));
                u32 heightTiles = (chunk[12] + ((chunk[13] << 8) + ((chunk[15] << 24) + (chunk[14] << 16))));
                charData = (s32) (chunk + 20);
                if ((chunk[16] + ((chunk[17] << 8) + ((chunk[19] << 24) + (chunk[18] << 16)))) == 0) {
                    charSize = (widthTiles * heightTiles) << 5;
                } else {
                    charSize = (widthTiles * heightTiles) << 6;
                }
                break;
            } else if (func_020d57d8(chunk, "ATTR", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "LINK", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "CMNT", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "EXTR", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            }
        }
    }
    if (paletteFile != NULL && func_020d57d8(paletteFile, "NCCL", 4) == 0) {
        chunkCount = ((paletteFile[15] << 8) + paletteFile[14]);
        chunk = paletteFile + ((paletteFile[13] << 8) + paletteFile[12]);
        for (k = 0; k < chunkCount; k++) {
            if (func_020d57d8(chunk, "PALT", 4) == 0) {
                u32 paletteCount = (chunk[12] + ((chunk[13] << 8) + ((chunk[15] << 24) + (chunk[14] << 16))));
                paletteData = chunk + 16;
                if ((chunk[8] + ((chunk[9] << 8) + ((chunk[11] << 24) + (chunk[10] << 16)))) == 0x100 &&
                    paletteCount == 16) {
                    paletteSize = 0x2000;
                } else {
                    paletteSize = 0x200;
                }
                break;
            } else if (func_020d57d8(chunk, "CMNT", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "EXTR", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            }
        }
    }
    if (screenFile != NULL && func_020d57d8(screenFile, "NCSC", 4) == 0) {
        chunkCount = ((screenFile[15] << 8) + screenFile[14]);
        chunk = screenFile + ((screenFile[13] << 8) + screenFile[12]);
        for (k = 0; k < chunkCount; k++) {
            if (func_020d57d8(chunk, "SCRN", 4) == 0) {
                screenWidth = (chunk[8] + ((chunk[9] << 8) + ((chunk[11] << 24) + (chunk[10] << 16))));
                screenHeight = (chunk[12] + ((chunk[13] << 8) + ((chunk[15] << 24) + (chunk[14] << 16))));
                screenData = (s32) (chunk + 24);
                break;
            } else if (func_020d57d8(chunk, "CLRF", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "CLRC", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "LINK", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "CMNT", 4) == 0) {
                chunk += (chunk[4] + ((chunk[5] << 8) + ((chunk[7] << 24) + (chunk[6] << 16))));
            } else if (func_020d57d8(chunk, "EXTR", 4) == 0) {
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
    if (mMapId < 0 || mMapId >= 278) {
        mMapId = 29;
    }
    if (mMapId == 149 || mMapId == 153) {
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
            (s32) AllocBlock(bmpData->mBlockTiles * (bmpData->mBlockTiles * (k * blockPixelsOrRows)) * 2);
        mMapCellWidth = k;
        mMapCellHeight = blockPixelsOrRows;
        mCellTiles = bmpData->mBlockTiles;
        mCollHeader = (MapCollHeader *) FindDataFileEntry(mData, "header_mapcoll");
    } else if (mapRecord->mUseMapCgx == 1) {
        s32 *sizes = (s32 *) FindDataFileEntry(mData, "binsize");
        mBgParts[0].mCharsSize = sizes[0];
        mBgParts[0].mPaletteSize = sizes[1];
        mBgParts[0].mChars = (s32) FindDataFileEntry(mData, "map_cgx");
        mBgParts[0].mPalette = FindDataFileEntry(mData, "map_pal");
        u16 *screenHeader = (u16 *) FindDataFileEntry(mData, "map_scr");
        mBgParts[0].mMapWidth = screenHeader[0];
        mBgParts[0].mMapHeight = screenHeader[1];
        mBgParts[0].mScreenMap = (s32) (screenHeader + 2);
        sizes = (s32 *) FindDataFileEntry(mData, "binsize2");
        if (sizes != NULL) {
            mBgParts[1].mCharsSize = sizes[0];
            mBgParts[1].mPaletteSize = sizes[1];
            mBgParts[1].mChars = (s32) FindDataFileEntry(mData, "map2_cgx");
            mBgParts[1].mPalette = FindDataFileEntry(mData, "map2_pal");
            screenHeader = (u16 *) FindDataFileEntry(mData, "map2_scr");
            mBgParts[1].mMapWidth = screenHeader[0];
            mBgParts[1].mMapHeight = screenHeader[1];
            mBgParts[1].mScreenMap = (s32) (screenHeader + 2);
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
        for (entry = header->mCollEntries; entry != NULL; entry++) {
            if (entry >= (MapCollEntry *) header->mCells) {
                mCollEntryCount = entry - header->mCollEntries;
                break;
            }
        }
    }
    if (IsMapFileOpen(&mapFile) != 0) {
        FS_CloseFile(&mapFile);
    }
}

#pragma thumb on

MapData::~MapData() {
    if (mCellTiles != 0) {
        FreeBlock((void *) mBgParts[0].mScreenMap);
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
