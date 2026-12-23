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

static inline s32 IsMapFileOpen(CompressibleFile *file) {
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
    mUnk_0318[0].mUnk_04 = charData;
    mUnk_0318[0].mUnk_08 = paletteData;
    mUnk_0318[0].mUnk_00 = screenData;
    mUnk_0318[0].mUnk_10 = charSize;
    mUnk_0318[0].mUnk_14 = paletteSize;
    mUnk_0318[0].mUnk_0c = screenWidth;
    mUnk_0318[0].mUnk_0e = screenHeight;
    mUnk_0348 = 0;
    mUnk_034a = 0;
    mUnk_034c = 0;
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
        mUnk_0008.mCollision = 1;
        mUnk_0008.mTerrain = 16;
    } else {
        mUnk_0008.mCollision = 1;
        mUnk_0008.mTerrain = 1;
    }
    mapRecord = &gMapMgr->mMapParams[mMapId];
    for (i = 0; i < 2; i++) {
        mUnk_0318[i].mUnk_00 = 0;
        mUnk_0318[i].mUnk_04 = 0;
        mUnk_0318[i].mUnk_08 = 0;
    }
    InitFile(&mapFile);
    OpenCompressibleFile(&mapFile, mapRecord->mFileName);
    mUnk_0310 = AllocBlock((GetFileDataSize(&mapFile) + 4) >> 2 << 2);
    ReadFileData(&mapFile, mUnk_0310, 0);
    DC_FlushRange(mUnk_0310, GetFileDataSize(&mapFile));
    dataFile = new DataFile;
    if (dataFile != NULL) {
        fileSize = GetFileDataSize(&mapFile);
        void *dataBuffer = mUnk_0310;
        ClearDataFile(dataFile);
        LoadDataFileData(dataFile, dataBuffer, fileSize);
    }
    mData = dataFile;
    for (i = 0; i < 32; i++) {
        MapTerrainParams *record = &GetTerrainRecord(i)->mParams;
        mUnk_0010[i].mCaptureMapId = record->mCaptureMapId;
        mUnk_0010[i].mFirstStepEffectId = record->mFirstStepEffectId;
        mUnk_0010[i].mSecondStepEffectId = record->mSecondStepEffectId;
        mUnk_0010[i].mStepFgmId = record->mStepFgmId;
        mUnk_0010[i].mSurfaceEffectIds = record->mSurfaceEffectIds;
    }
    overrides = mapRecord->mTerrainOverrides;
    if (overrides != NULL) {
        for (i = 0; overrides[i].mTerrainBit != 0; i++) {
            u32 bits = overrides[i].mTerrainBit;
            s32 j;
            for (j = 0; j < 32; j++) {
                u32 bit = bits & 1;
                if (bit != 0) {
                    mUnk_0010[j].mCaptureMapId = overrides[i].mParams.mCaptureMapId;
                    mUnk_0010[j].mFirstStepEffectId = overrides[i].mParams.mFirstStepEffectId;
                    mUnk_0010[j].mSecondStepEffectId = overrides[i].mParams.mSecondStepEffectId;
                    mUnk_0010[j].mStepFgmId = overrides[i].mParams.mStepFgmId;
                    mUnk_0010[j].mSurfaceEffectIds = overrides[i].mParams.mSurfaceEffectIds;
                    break;
                }
                bits >>= 1;
            }
        }
    }
    mUnk_035c = (BgAnimCommand **) FindDataFileEntry(mData, "anim_table");
    mUnk_0354 = FindDataFileEntry(mData, "arrow_mapcoll");
    if (mUnk_0354 != NULL) {
        mUnk_0358 = *(s32 *) FindDataFileEntry(mData, "arrow_mapcoll_max");
    } else {
        mUnk_0358 = 0;
    }
    if (mapRecord->mUseBmpData == 1) {
        MapBmpData *bmpData = (MapBmpData *) FindDataFileEntry(mData, "bmpdata");
        mUnk_0318[0].mUnk_10 = 0;
        mUnk_0318[0].mUnk_14 = bmpData->mColorCount << 1;
        blockPixelsOrRows = bmpData->mBlockTiles << 3;
        k = (bmpData->mWidth + 1) / blockPixelsOrRows;
        blockPixelsOrRows = (bmpData->mHeight + 1) / blockPixelsOrRows;
        mUnk_0318[0].mUnk_04 = bmpData->mChars;
        mUnk_0318[0].mUnk_08 = bmpData->mPalette;
        mUnk_0318[0].mUnk_0c = (u32) bmpData->mWidth >> 3;
        mUnk_0318[0].mUnk_0e = (u32) bmpData->mHeight >> 3;
        mUnk_0318[0].mUnk_00 =
            (s32) AllocBlock(bmpData->mBlockTiles * (bmpData->mBlockTiles * (k * blockPixelsOrRows)) * 2);
        mUnk_0348 = k;
        mUnk_034a = blockPixelsOrRows;
        mUnk_034c = bmpData->mBlockTiles;
        mCollHeader = (MapCollHeader *) FindDataFileEntry(mData, "header_mapcoll");
    } else if (mapRecord->mUseMapCgx == 1) {
        s32 *sizes = (s32 *) FindDataFileEntry(mData, "binsize");
        mUnk_0318[0].mUnk_10 = sizes[0];
        mUnk_0318[0].mUnk_14 = sizes[1];
        mUnk_0318[0].mUnk_04 = (s32) FindDataFileEntry(mData, "map_cgx");
        mUnk_0318[0].mUnk_08 = FindDataFileEntry(mData, "map_pal");
        u16 *screenHeader = (u16 *) FindDataFileEntry(mData, "map_scr");
        mUnk_0318[0].mUnk_0c = screenHeader[0];
        mUnk_0318[0].mUnk_0e = screenHeader[1];
        mUnk_0318[0].mUnk_00 = (s32) (screenHeader + 2);
        sizes = (s32 *) FindDataFileEntry(mData, "binsize2");
        if (sizes != NULL) {
            mUnk_0318[1].mUnk_10 = sizes[0];
            mUnk_0318[1].mUnk_14 = sizes[1];
            mUnk_0318[1].mUnk_04 = (s32) FindDataFileEntry(mData, "map2_cgx");
            mUnk_0318[1].mUnk_08 = FindDataFileEntry(mData, "map2_pal");
            screenHeader = (u16 *) FindDataFileEntry(mData, "map2_scr");
            mUnk_0318[1].mUnk_0c = screenHeader[0];
            mUnk_0318[1].mUnk_0e = screenHeader[1];
            mUnk_0318[1].mUnk_00 = (s32) (screenHeader + 2);
        }
        mUnk_0348 = 0;
        mUnk_034a = 0;
        mUnk_034c = 0;
        mCollHeader = (MapCollHeader *) FindDataFileEntry(mData, "header_mapcoll");
    } else {
        charFile = FindDataFileEntry(mData, "char");
        screenFile = FindDataFileEntry(mData, "scrn");
        paletteFile = FindDataFileEntry(mData, "pltt");
        LocateGraphicsBlocks(charFile, screenFile, paletteFile);
    }
    Unk020519ccM *entry;
    MapCollHeader *header = mCollHeader;
    if (header == NULL || header->mUnk_10 == NULL) {
        mCollEntryCount = 0;
    } else {
        for (entry = header->mUnk_10; entry != NULL; entry++) {
            if (entry >= (Unk020519ccM *) header->mCells) {
                mCollEntryCount = entry - header->mUnk_10;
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
    if (mUnk_034c != 0) {
        FreeBlock((void *) mUnk_0318[0].mUnk_00);
    }
    if (mData != NULL) {
        ::operator delete(mData);
    }
    FreeBlock(mUnk_0310);
}

Unk020519ccM *MapData::GetMapCollEntry(s32 entryIndex) {
    if (mCollHeader != NULL && entryIndex > 0) {
        return mCollHeader->mUnk_10 + entryIndex;
    }
    return NULL;
}
