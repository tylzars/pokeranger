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

static inline s32 IsMapFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline Unk02003260X *GetTerrainRecord(s32 terrainIndex) {
    MapMgr *mapMgr = data_020f44bc;
    u32 bits = 1 << terrainIndex;
    s32 i;
    if (bits != 0) {
        for (i = 0; i < 32; i++) {
            if ((bits & 1) != 0) {
                return &mapMgr->mUnk_6f3c[i];
            }
            bits >>= 1;
        }
    }
    return NULL;
}

inline void MapData::func_020569d0_inline3(const u8 *q, const u8 *w, const u8 *r) {
    const u8 *x;
    s32 k;
    s32 d;
    s32 s8;
    s32 s1;
    s32 s10;
    s32 s14;
    s32 s18;
    s32 s1c;
    s32 s20;
    if (q != NULL && func_020d57d8(q, "NCCG", 4) == 0) {
        d = ((q[15] << 8) + q[14]);
        x = q + ((q[13] << 8) + q[12]);
        for (k = 0; k < d; k++) {
            if (func_020d57d8(x, "CHAR", 4) == 0) {
                u32 b0 = (x[8] + ((x[9] << 8) + ((x[11] << 24) + (x[10] << 16))));
                u32 b1 = (x[12] + ((x[13] << 8) + ((x[15] << 24) + (x[14] << 16))));
                s8 = (s32) (x + 20);
                if ((x[16] + ((x[17] << 8) + ((x[19] << 24) + (x[18] << 16)))) == 0) {
                    s1 = (b0 * b1) << 5;
                } else {
                    s1 = (b0 * b1) << 6;
                }
                break;
            } else if (func_020d57d8(x, "ATTR", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "LINK", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "CMNT", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "EXTR", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            }
        }
    }
    if (r != NULL && func_020d57d8(r, "NCCL", 4) == 0) {
        d = ((r[15] << 8) + r[14]);
        x = r + ((r[13] << 8) + r[12]);
        for (k = 0; k < d; k++) {
            if (func_020d57d8(x, "PALT", 4) == 0) {
                u32 b1 = (x[12] + ((x[13] << 8) + ((x[15] << 24) + (x[14] << 16))));
                s10 = (s32) (x + 16);
                if ((x[8] + ((x[9] << 8) + ((x[11] << 24) + (x[10] << 16)))) == 0x100 && b1 == 16) {
                    s14 = 0x2000;
                } else {
                    s14 = 0x200;
                }
                break;
            } else if (func_020d57d8(x, "CMNT", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "EXTR", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            }
        }
    }
    if (w != NULL && func_020d57d8(w, "NCSC", 4) == 0) {
        d = ((w[15] << 8) + w[14]);
        x = w + ((w[13] << 8) + w[12]);
        for (k = 0; k < d; k++) {
            if (func_020d57d8(x, "SCRN", 4) == 0) {
                s18 = (x[8] + ((x[9] << 8) + ((x[11] << 24) + (x[10] << 16))));
                s1c = (x[12] + ((x[13] << 8) + ((x[15] << 24) + (x[14] << 16))));
                s20 = (s32) (x + 24);
                break;
            } else if (func_020d57d8(x, "CLRF", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "CLRC", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "LINK", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "CMNT", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            } else if (func_020d57d8(x, "EXTR", 4) == 0) {
                x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
            }
        }
    }
    mUnk_0318[0].mUnk_04 = s8;
    mUnk_0318[0].mUnk_08 = s10;
    mUnk_0318[0].mUnk_00 = s20;
    mUnk_0318[0].mUnk_10 = s1;
    mUnk_0318[0].mUnk_14 = s14;
    mUnk_0318[0].mUnk_0c = s18;
    mUnk_0318[0].mUnk_0e = s1c;
    mUnk_0348 = 0;
    mUnk_034a = 0;
    mUnk_034c = 0;
    mUnk_0350 = NULL;
}

MapData::MapData(s32 mapId) {
    FSFile mapFile;
    const u8 *charFile;
    const u8 *paletteFile;
    const u8 *screenFile;
    Unk020b4f84 *dataFile;
    Unk02003260P *mapRecord;
    Unk02003260U *overrides;
    s32 i;
    s32 k;
    s32 fileSize;
    s32 blockPixelsOrRows;
    mUnk_04 = mapId;
    if (mUnk_04 < 0 || mUnk_04 >= 278) {
        mUnk_04 = 29;
    }
    if (mUnk_04 == 149 || mUnk_04 == 153) {
        mUnk_0008 = 1;
        mUnk_000c = 16;
    } else {
        mUnk_0008 = 1;
        mUnk_000c = 1;
    }
    mapRecord = &data_020f44bc->mUnk_6f38[mUnk_04];
    for (i = 0; i < 2; i++) {
        mUnk_0318[i].mUnk_00 = 0;
        mUnk_0318[i].mUnk_04 = 0;
        mUnk_0318[i].mUnk_08 = 0;
    }
    InitFile(&mapFile);
    func_020b45b8(&mapFile, mapRecord->mUnk_00);
    mUnk_0310 = func_020b20e8((func_020b4554(&mapFile) + 4) >> 2 << 2);
    func_020b44a0(&mapFile, mUnk_0310, 0);
    DC_FlushRange(mUnk_0310, func_020b4554(&mapFile));
    dataFile = (Unk020b4f84 *) ::operator new(0x3c);
    if (dataFile != NULL) {
        fileSize = func_020b4554(&mapFile);
        void *dataBuffer = mUnk_0310;
        func_020b5124(dataFile);
        func_020b5148(dataFile, dataBuffer, fileSize);
    }
    mUnk_0314 = dataFile;
    for (i = 0; i < 32; i++) {
        Unk02003260V *record = &GetTerrainRecord(i)->mUnk_0c;
        mUnk_0010[i].mUnk_00 = record->mUnk_00;
        mUnk_0010[i].mUnk_02 = record->mUnk_02;
        mUnk_0010[i].mUnk_04 = record->mUnk_04;
        mUnk_0010[i].mUnk_06 = record->mUnk_06;
        mUnk_0010[i].mUnk_08 = record->mUnk_08;
    }
    overrides = mapRecord->mUnk_20;
    if (overrides != NULL) {
        for (i = 0; overrides[i].mUnk_00 != 0; i++) {
            u32 bits = overrides[i].mUnk_00;
            s32 j;
            for (j = 0; j < 32; j++) {
                u32 bit = bits & 1;
                if (bit != 0) {
                    mUnk_0010[j].mUnk_00 = overrides[i].mUnk_04.mUnk_00;
                    mUnk_0010[j].mUnk_02 = overrides[i].mUnk_04.mUnk_02;
                    mUnk_0010[j].mUnk_04 = overrides[i].mUnk_04.mUnk_04;
                    mUnk_0010[j].mUnk_06 = overrides[i].mUnk_04.mUnk_06;
                    mUnk_0010[j].mUnk_08 = overrides[i].mUnk_04.mUnk_08;
                    break;
                }
                bits >>= 1;
            }
        }
    }
    mUnk_035c = (s32) func_020b4fb0(mUnk_0314, "anim_table");
    mUnk_0354 = func_020b4fb0(mUnk_0314, "arrow_mapcoll");
    if (mUnk_0354 != NULL) {
        mUnk_0358 = *(s32 *) func_020b4fb0(mUnk_0314, "arrow_mapcoll_max");
    } else {
        mUnk_0358 = 0;
    }
    if (mapRecord->mUnk_0e == 1) {
        MapBmpData *bmpData = (MapBmpData *) func_020b4fb0(mUnk_0314, "bmpdata");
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
            (s32) func_020b20e8(bmpData->mBlockTiles * (bmpData->mBlockTiles * (k * blockPixelsOrRows)) * 2);
        mUnk_0348 = k;
        mUnk_034a = blockPixelsOrRows;
        mUnk_034c = bmpData->mBlockTiles;
        mUnk_0350 = (Unk020519ccS *) func_020b4fb0(mUnk_0314, "header_mapcoll");
    } else if (mapRecord->mUnk_0c == 1) {
        s32 *sizes = (s32 *) func_020b4fb0(mUnk_0314, "binsize");
        mUnk_0318[0].mUnk_10 = sizes[0];
        mUnk_0318[0].mUnk_14 = sizes[1];
        mUnk_0318[0].mUnk_04 = (s32) func_020b4fb0(mUnk_0314, "map_cgx");
        mUnk_0318[0].mUnk_08 = (s32) func_020b4fb0(mUnk_0314, "map_pal");
        u16 *screenHeader = (u16 *) func_020b4fb0(mUnk_0314, "map_scr");
        mUnk_0318[0].mUnk_0c = screenHeader[0];
        mUnk_0318[0].mUnk_0e = screenHeader[1];
        mUnk_0318[0].mUnk_00 = (s32) (screenHeader + 2);
        sizes = (s32 *) func_020b4fb0(mUnk_0314, "binsize2");
        if (sizes != NULL) {
            mUnk_0318[1].mUnk_10 = sizes[0];
            mUnk_0318[1].mUnk_14 = sizes[1];
            mUnk_0318[1].mUnk_04 = (s32) func_020b4fb0(mUnk_0314, "map2_cgx");
            mUnk_0318[1].mUnk_08 = (s32) func_020b4fb0(mUnk_0314, "map2_pal");
            screenHeader = (u16 *) func_020b4fb0(mUnk_0314, "map2_scr");
            mUnk_0318[1].mUnk_0c = screenHeader[0];
            mUnk_0318[1].mUnk_0e = screenHeader[1];
            mUnk_0318[1].mUnk_00 = (s32) (screenHeader + 2);
        }
        mUnk_0348 = 0;
        mUnk_034a = 0;
        mUnk_034c = 0;
        mUnk_0350 = (Unk020519ccS *) func_020b4fb0(mUnk_0314, "header_mapcoll");
    } else {
        charFile = func_020b4fb0(mUnk_0314, "char");
        screenFile = func_020b4fb0(mUnk_0314, "scrn");
        paletteFile = func_020b4fb0(mUnk_0314, "pltt");
        func_020569d0_inline3(charFile, screenFile, paletteFile);
    }
    Unk020519ccM *entry;
    Unk020519ccS *header = mUnk_0350;
    if (header == NULL || header->mUnk_10 == NULL) {
        mUnk_0360 = 0;
    } else {
        for (entry = header->mUnk_10; entry != NULL; entry++) {
            if (entry >= header->mUnk_00) {
                mUnk_0360 = entry - header->mUnk_10;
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
        func_020b20b0((void *) mUnk_0318[0].mUnk_00);
    }
    if (mUnk_0314 != NULL) {
        ::operator delete(mUnk_0314);
    }
    func_020b20b0(mUnk_0310);
}

Unk020519ccM *MapData::func_020568dc(s32 a) {
    if (mUnk_0350 != NULL && a > 0) {
        return mUnk_0350->mUnk_10 + a;
    }
    return NULL;
}
