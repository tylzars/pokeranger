#include "main/code_0205f778.h"
#include "main/code_02003260.h"
#include "main/code_02053a20.h"
#include "main/code_02007558.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b5bec.h"
#include "main/code_020b60f8.h"
#include "main/code_020b62ac.h"
#include "main/code_020b45b8.h"
#include "main/code_020d580c.h"
#include "main/code_020621c0.h"
#include "main/code_020b2690.h"
#include "main/code_020b46fc.h"
#include "code_020c3de4.h"
#include "code_020c1734.h"
#include "registers.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"
#include "main/code_02000b88.h"
#include "code_020cbe2c.h"
#include "main/code_020b2bb8.h"
#include "code_020c39b8.h"
#include "fixed_vector_math_4.h"
#include "main/code_02048acc.h"
#include "main/code_0205f738.h"

static KomorebiBeam gKomorebiBeams[KOMOREBI_BEAM_COUNT] = {
    {-112, 8, 10, 8, 3276, 4096}, {-96, -20, 12, 6, 1638, 4096}, {-48, -2, 16, 10, 2457, 4096},
    {16, 2, 10, 8, 3276, 4096},   {8, -64, 28, 10, 0, 4096},     {56, -48, 24, 8, 819, 4096},
};
static s32 gPulseKiriTintAlphaMin = 15;
static s32 gPulseKiriTintAlphaMax = 25;
static s32 gPulseKiriAlphaMax = 30;
static s32 gPulseKiriAlphaMin = 30;
static s32 gPulsePauseFrameCount = 180;
static s32 gPulseAnglePerFrame = 364;

enum Unk0206118cA { Unk0206118cA_0 };

enum Unk02060df4A { Unk02060df4A_0 };

static inline void SubtractSmokePosition(MapWeatherSmokeWhite *smoke, Vec3 *vector);

enum Unk02060a94A { Unk02060a94A_0 };

static inline void WriteZentaiTexCoord(s16 coordS, s16 coordT);

static inline void WriteZentaiVtx(s16 x, s16 y, s16 z);

static inline void WriteZentaiVtxXY(s16 x, s16 y);

static inline BOOL IsWipeFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

// Returns the buffer for a wipe file name, evicting the least recently used of five when full.
void *FindOrAddWipeFileBuffer(MapWeatherSet *set, const char *name, u32 size) {
    s32 i;
    s32 slot;
    s32 oldestTimer;
    s32 count;
    s32 j;
    HeapByteSwap swap;
    HeapView *heap;

    if ((size & 3) != 0) {
        size += 4 - (size & 3);
    }
    i = 0;
    count = set->mFileCount;
    for (; i < count; i++) {
        if (func_020d580c(set->mFiles[i].mName, name) == 0) {
            set->mFiles[i].mTimer = WIPE_FILE_TIMER_MAX;
            return set->mFiles[i].mData;
        }
    }
    slot = -1;
    if (count == 5) {
        oldestTimer = 21;
        for (j = 0; j < count; j++) {
            if (oldestTimer > set->mFiles[j].mTimer) {
                oldestTimer = set->mFiles[j].mTimer;
                slot = j;
            }
        }
        if (slot == -1) {
            return NULL;
        }
        FreeBlock(set->mFiles[slot].mData);
    } else {
        slot = count;
        set->mFileCount++;
    }
    swap.mSecondByte = 0;
    heap = gHeapMgr->mCurrentHeap;
    swap.mHeap = heap;
    swap.mFirstByte = 4;
    swap.mOldFirstByte = ExchangeFirstByte(&heap->mAlignment, &swap.mFirstByte);
    swap.mOldSecondByte = ExchangeSecondByte(&heap->mAllocFromLow, &swap.mSecondByte);
    set->mFiles[slot].mName = name;
    set->mFiles[slot].mTimer = WIPE_FILE_TIMER_MAX;
    set->mFiles[slot].mData = AllocBlock(size);
    swap.mHeap->mAllocFromLow = swap.mOldSecondByte;
    swap.mHeap->mAlignment = swap.mOldFirstByte;
    return set->mFiles[slot].mData;
}

void UpdateWipeFileBuffers(MapWeatherSet *set) {
    s32 i;
    s32 j;

    for (i = 0; i < set->mFileCount; i++) {
        if (set->mFiles[i].mTimer > 0) {
            set->mFiles[i].mTimer--;
        }
    }
    for (j = 0; j < set->mFileCount; j++) {
        if (set->mFiles[j].mTimer == 0) {
            FreeBlock(set->mFiles[j].mData);
            while (j < set->mFileCount - 1) {
                set->mFiles[j].mName = set->mFiles[j + 1].mName;
                set->mFiles[j].mData = set->mFiles[j + 1].mData;
                set->mFiles[j].mTimer = set->mFiles[j + 1].mTimer;
                j++;
            }
            set->mFileCount--;
            return;
        }
    }
}

void LoadWipeTexture(MapWeatherSet *set, Unk020b63a0 *texture, const char *path, s32 format) {
    CompressibleFile file;
    DataFile archive;
    void *data;
    u8 *texels;
    u32 texelSize;
    u32 paletteSize;
    u32 fileSize;
    u8 *paletteData;

    InitFile(&file);
    OpenCompressibleFile(&file, path);
    fileSize = GetFileDataSize(&file);
    data = FindOrAddWipeFileBuffer(set, path, fileSize);
    ReadFileData(&file, data, 0);
    DC_FlushRange(data, fileSize);
    fileSize = GetFileDataSize(&file);
    ClearDataFile(&archive);
    LoadDataFileData(&archive, data, fileSize);
    texels = FindDataFileEntry(&archive, "texel");
    paletteData = FindDataFileEntry(&archive, "palette");
    texelSize = *(u32 *) FindDataFileEntry(&archive, "texsize");
    paletteSize = *(u32 *) FindDataFileEntry(&archive, "pltsize");
    if ((texelSize & 3) != 0) {
        texelSize += 4 - (texelSize & 3);
    }
    if ((paletteSize & 3) != 0) {
        paletteSize += 4 - (paletteSize & 3);
    }
    AllocTextureVram(texture, texelSize, paletteSize);
    func_020b5fcc(texture, format, texels, texelSize, 0, 0);
    func_020b5f7c(texture, paletteData, paletteSize);
    if (IsWipeFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

MapWeatherKomorebi *InitMapWeatherKomorebi(MapWeatherKomorebi *komorebi, Map *map) {
    s32 i;

    komorebi->mMap = map;
    ConstructTextureVram(&komorebi->mKomorebiDat);
    komorebi->mRandom.mSeed = 7;
    komorebi->mRandom.mValue = 7;
    komorebi->mLoaded = FALSE;
    komorebi->mLevel = 0;
    komorebi->mOffsetX = 0;
    komorebi->mOffsetY = 0;
    komorebi->mBeamStates = (KomorebiBeamState *) AllocBlock(KOMOREBI_BEAM_COUNT * sizeof(KomorebiBeamState));
    for (i = 0; (u32) i < KOMOREBI_BEAM_COUNT; i++) {
        komorebi->mBeamStates[i].mJitterFrames = RandomBelow(&komorebi->mRandom, 100);
        komorebi->mBeamStates[i].mTexOffsetX = RandomBelow(&komorebi->mRandom, 8);
        komorebi->mBeamStates[i].mAlpha = 0;
    }
    return komorebi;
}

MapWeatherKomorebi *ReleaseMapWeatherKomorebi(MapWeatherKomorebi *komorebi) {
    if (komorebi->mBeamStates != NULL) {
        FreeBlock(komorebi->mBeamStates);
    }
    DestructTextureVram(&komorebi->mKomorebiDat);
    return komorebi;
}

void NopMapWeatherKomorebi(MapWeatherKomorebi *komorebi) {}

void AnimateMapWeatherKomorebi(MapWeatherKomorebi *komorebi) {
    s32 i;

    if (komorebi->mLevel != 0 && komorebi->mLoaded != 0 && komorebi->mBeamStates != NULL) {
        for (i = 0; (u32) i < KOMOREBI_BEAM_COUNT; i++) {
            komorebi->mBeamStates[i].mJitterFrames++;
            if ((komorebi->mBeamStates[i].mJitterFrames & 15) == 0) {
                komorebi->mBeamStates[i].mTexOffsetX = RandomBelow(&komorebi->mRandom, 8);
            }
        }
    }
}

// Komorebi (sunlight through leaves): six slanted beams, each fading in over its own range of the level.
void DrawMapWeatherKomorebi(MapWeatherKomorebi *layer) {
    s32 i;
    s32 level;
    s32 offsetX;
    s32 offsetY;
    s32 x;
    s32 y;
    s32 z;
    s32 width;
    s32 jitter;
    s32 alpha;
    u32 texels;
    u32 palette;
    u32 texLeft;
    u32 bottomBits;
    u32 topBits;
    u32 texRight;
    KomorebiBeam *beam;

    if (layer->mLevel == 0) {
        return;
    }
    if (layer->mLoaded == 0) {
        LoadWipeTexture(&layer->mMap->mUnk_0374, &layer->mKomorebiDat, "wipe/komorebi.dat", 1);
        layer->mLoaded = TRUE;
    }
    level = layer->mLevel;
    for (i = 0; (u32) i < KOMOREBI_BEAM_COUNT; i++) {
        beam = &gKomorebiBeams[i];
        if (level > beam->mFullLevel) {
            layer->mBeamStates[i].mAlpha = beam->mAlpha << 12;
        } else if (level < beam->mStartLevel) {
            layer->mBeamStates[i].mAlpha = 0;
        } else {
            alpha = DivideFixed(level - beam->mStartLevel, beam->mFullLevel - beam->mStartLevel);
            layer->mBeamStates[i].mAlpha = alpha * beam->mAlpha;
        }
    }
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    texels = GetVramTextureOffset(&layer->mKomorebiDat);
    palette = GetVramPaletteOffset(&layer->mKomorebiDat);
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x45210000;
    reg_G3_TEXPLTT_BASE = palette >> 4;
    reg_G3_COLOR = 0x7fff;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    offsetX = layer->mOffsetX;
    offsetY = layer->mOffsetY;
    for (i = 0; (u32) i < KOMOREBI_BEAM_COUNT; i++) {
        alpha = layer->mBeamStates[i].mAlpha >> 12;
        if (alpha > 0) {
            reg_G3_POLYGON_ATTR = (alpha << 16) | 0x010000c0;
            reg_G3_BEGIN_VTXS = 1;
            beam = &gKomorebiBeams[i];
            x = (offsetX + beam->mX) << 21 >> 16;
            y = (offsetY + beam->mY) << 21 >> 16;
            width = beam->mWidth;
            z = (s16) (x + (width << 5));
            jitter = layer->mBeamStates[i].mTexOffsetX << 12;
            texLeft = (u16) (jitter << 8 >> 16);
            reg_G3_TEXCOORD = texLeft | 0x02000000;
            topBits = (u16) y << 16;
            reg_G3_VTX_16 = (u16) x | topBits;
            reg_G3_VTX_16 = 0;
            texLeft |= 0xfe000000;
            reg_G3_TEXCOORD = texLeft;
            bottomBits = (u16) (s16) (y + 0x2000) << 16;
            reg_G3_VTX_XY = (u16) (s16) (x + 0x1ac0) | bottomBits;
            texRight = (u16) (jitter + (width << 13) << 8 >> 16);
            reg_G3_TEXCOORD = texRight | 0xfe000000;
            reg_G3_VTX_XY = (u16) (s16) (z + 0x1ac0) | bottomBits;
            reg_G3_TEXCOORD = texRight | 0x02000000;
            reg_G3_VTX_XY = (u16) z | topBits;
            reg_G3_END_VTXS = 0;
        }
    }
    reg_G3_MTX_POP = 1;
}

MapWeatherKiri *InitMapWeatherKiri(MapWeatherKiri *kiri, Map *map, s32 color, s32 kiriAlpha, s32 zentaiAlpha) {
    kiri->mMap = map;
    ConstructTextureVram(&kiri->mKiri3Dat);
    ConstructTextureVram(&kiri->mKiriZentaiDat);
    kiri->mVisible = FALSE;
    kiri->mLevel = 0;
    kiri->mTexOffsetX = 0;
    kiri->mTexOffsetY = 0;
    kiri->mLoaded = FALSE;
    kiri->mColor = color;
    if (kiriAlpha == -1) {
        kiri->mKiri3Alpha = 25;
    } else {
        kiri->mKiri3Alpha = kiriAlpha;
    }
    if (zentaiAlpha == -1) {
        kiri->mKiriZentaiAlpha = 30;
    } else {
        kiri->mKiriZentaiAlpha = zentaiAlpha;
    }
    return kiri;
}

MapWeatherKiriWhite *InitMapWeatherKiriWhite(MapWeatherKiriWhite *kiri, Map *map, s32 color, s32 kiriAlpha,
                                             s32 zentaiAlpha) {
    kiri->mMap = map;
    ConstructTextureVram(&kiri->mKiri3Dat);
    ConstructTextureVram(&kiri->mKiriZentaiDat);
    kiri->mVisible = FALSE;
    kiri->mLevel = 0;
    kiri->mTexOffsetX = 0;
    kiri->mTexOffsetY = 0;
    kiri->mLoaded = FALSE;
    kiri->mColor = color;
    if (kiriAlpha == -1) {
        kiri->mKiri3Alpha = 25;
    } else {
        kiri->mKiri3Alpha = kiriAlpha;
    }
    if (zentaiAlpha == -1) {
        kiri->mKiriZentaiAlpha = 30;
    } else {
        kiri->mKiriZentaiAlpha = zentaiAlpha;
    }
    return kiri;
}

MapWeatherKiriWhite *ReleaseMapWeatherKiriWhite(MapWeatherKiriWhite *kiri) {
    DestructTextureVram(&kiri->mKiriZentaiDat);
    DestructTextureVram(&kiri->mKiri3Dat);
    return kiri;
}

MapWeatherKiri *ReleaseMapWeatherKiri(MapWeatherKiri *kiri) {
    DestructTextureVram(&kiri->mKiriZentaiDat);
    DestructTextureVram(&kiri->mKiri3Dat);
    return kiri;
}

void ScrollMapWeatherKiri(MapWeatherKiri *kiri) {
    if (kiri->mVisible != 0) {
        kiri->mTexOffsetX += WIPE_SCROLL_PER_FRAME;
        if (kiri->mTexOffsetX > WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetX -= WIPE_SCROLL_WRAP;
        } else if (kiri->mTexOffsetX < -WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetX += WIPE_SCROLL_WRAP;
        }
        kiri->mTexOffsetY += WIPE_SCROLL_PER_FRAME;
        if (kiri->mTexOffsetY > WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetY -= WIPE_SCROLL_WRAP;
        } else if (kiri->mTexOffsetY < -WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetY += WIPE_SCROLL_WRAP;
        }
    }
}

void NopMapWeatherKiri(MapWeatherKiri *kiri) {}

// Kiri (mist) layer: a scrolling kiri3 quad and a kiri_zentai (whole-screen mist) pattern around the focus point.
void DrawMapWeatherKiri(MapWeatherKiri *kiri) {
    UnkStruct_02053f40 *camera;
    s32 alpha;
    s32 level;
    s32 fullAlpha;
    s32 ratio;
    s32 x;
    s32 y;
    s32 quadX;
    s32 quadZ;
    u32 texels;
    u32 palette;
    u32 farRow;
    u32 texLeft;
    u32 rowBits;
    u32 texRight;
    u32 bits;
    u32 leftX;
    u32 midCorner;
    u32 midRow;
    u32 leftCorner;
    u32 rightX;
    u32 rightCorner;

    if (kiri->mVisible == 0 || kiri->mLevel <= 0) {
        return;
    }
    if (kiri->mLoaded == 0) {
        LoadWipeTexture(&kiri->mMap->mUnk_0374, &kiri->mKiriZentaiDat, "wipe/kiri_zentai.dat", 6);
        LoadWipeTexture(&kiri->mMap->mUnk_0374, &kiri->mKiri3Dat, "wipe/kiri3.dat", 6);
        kiri->mLoaded = TRUE;
    }
    camera = data_020f44bc->mUnk_6f18;
    if (camera == NULL) {
        return;
    }
    Vec3 focus = func_02053e88(camera);
    Vec3 view = func_02053dd0(camera, kiri->mMap);
    level = kiri->mLevel;
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = kiri->mColor;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    alpha = 0;
    if (level > 0x800) {
        alpha = kiri->mKiri3Alpha;
    } else if (level >= 0) {
        ratio = DivideFixed(level, 0x800);
        fullAlpha = kiri->mKiri3Alpha;
        alpha = (s32) (((s64) fullAlpha * ratio + 0x800) >> 12);
        if (alpha > fullAlpha) {
            alpha = fullAlpha;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha > 0) {
        texels = GetVramTextureOffset(&kiri->mKiri3Dat);
        palette = GetVramPaletteOffset(&kiri->mKiri3Dat);
        reg_G3_POLYGON_ATTR = (alpha << 16) | 0x020000c0;
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x5a430000;
        reg_G3_TEXPLTT_BASE = palette >> 4;
        x = ((view.x >> 9) % 128 << 12) + kiri->mTexOffsetX;
        y = ((view.z >> 9) % 128 << 12) + kiri->mTexOffsetY;
        reg_G3_BEGIN_VTXS = 1;
        rowBits = (u16) (y << 8 >> 16) << 16;
        texLeft = (u16) (x << 8 >> 16);
        reg_G3_TEXCOORD = texLeft | rowBits;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        texRight = (u16) ((x + 0x100000) << 8 >> 16);
        reg_G3_TEXCOORD = texRight | rowBits;
        reg_G3_VTX_XY = 0x10001000;
        bits = (u16) ((y + 0x100000) << 8 >> 16) << 16;
        reg_G3_TEXCOORD = texRight | bits;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = texLeft | bits;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
    alpha = kiri->mKiriZentaiAlpha;
    if (alpha > 0) {
        if (level > 0x1000) {
        } else if (level < 0) {
            alpha = 0;
        } else {
            ratio = DivideFixed(level, 0x1000);
            fullAlpha = kiri->mKiriZentaiAlpha;
            alpha = (s32) (((s64) fullAlpha * ratio + 0x800) >> 12);
            if (alpha > fullAlpha) {
                alpha = fullAlpha;
            } else if (alpha < 0) {
                alpha = 0;
            }
        }
        if (alpha > 0) {
            texels = GetVramTextureOffset(&kiri->mKiriZentaiDat);
            palette = GetVramPaletteOffset(&kiri->mKiriZentaiDat);
            reg_G3_POLYGON_ATTR = (alpha << 16) | 0x010000c0;
            reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x5a400000;
            reg_G3_TEXPLTT_BASE = palette >> 4;
            quadX = -((view.x - focus.x) >> 9) << 5;
            quadZ = ((view.z - focus.z) >> 9) << 5;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_TEXCOORD = 0xf800f800;
            rowBits = (u16) (s16) (quadZ + 0x2000) << 16;
            leftX = (u16) (s16) (quadX - 0x2000);
            reg_G3_VTX_16 = leftX | rowBits;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0xf8000800;
            bits = (u16) (s16) quadX;
            midCorner = bits | rowBits;
            reg_G3_VTX_XY = midCorner;
            reg_G3_TEXCOORD = 0x08000800;
            midRow = (u16) (s16) quadZ << 16;
            reg_G3_VTX_XY = bits | midRow;
            reg_G3_TEXCOORD = 0x0800f800;
            leftCorner = leftX | midRow;
            reg_G3_VTX_XY = leftCorner;
            reg_G3_TEXCOORD = 0xf8000800;
            reg_G3_VTX_16 = midCorner;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0xf800f800;
            rightX = (u16) (s16) (quadX + 0x2000);
            reg_G3_VTX_XY = rightX | rowBits;
            reg_G3_TEXCOORD = 0x0800f800;
            rightCorner = rightX | midRow;
            reg_G3_VTX_XY = rightCorner;
            reg_G3_TEXCOORD = 0x08000800;
            reg_G3_VTX_XY = bits | midRow;
            reg_G3_TEXCOORD = 0x0800f800;
            reg_G3_VTX_16 = leftCorner;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x08000800;
            reg_G3_VTX_XY = bits | midRow;
            reg_G3_TEXCOORD = 0xf8000800;
            farRow = (u16) (s16) (quadZ - 0x2000) << 16;
            reg_G3_VTX_XY = bits | farRow;
            reg_G3_TEXCOORD = 0xf800f800;
            reg_G3_VTX_XY = leftX | farRow;
            reg_G3_TEXCOORD = 0x08000800;
            reg_G3_VTX_16 = bits | midRow;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x0800f800;
            reg_G3_VTX_XY = rightCorner;
            reg_G3_TEXCOORD = 0xf800f800;
            reg_G3_VTX_XY = rightX | farRow;
            reg_G3_TEXCOORD = 0xf8000800;
            reg_G3_VTX_XY = bits | farRow;
            reg_G3_END_VTXS = 0;
        }
    }
}

MapWeatherKiri *InitMapWeatherKiriBlack(MapWeatherKiri *kiri, Map *map) {
    InitMapWeatherKiri(kiri, map, 0, 12, 0);
    return kiri;
}

MapWeatherKiri3 *InitMapWeatherKiri3(MapWeatherKiri3 *kiri, Map *map) {
    kiri->mMap = map;
    ConstructTextureVram(&kiri->mKiri3Dat);
    kiri->mFadeLevel = 0;
    kiri->mFadeTargetLevel = 0;
    kiri->mTexOffsetX = 0;
    kiri->mTexOffsetY = 0;
    kiri->mLoaded = FALSE;
    return kiri;
}

MapWeatherKiri3 *ReleaseMapWeatherKiri3(MapWeatherKiri3 *kiri) {
    DestructTextureVram(&kiri->mKiri3Dat);
    return kiri;
}

void FadeInMapWeatherKiri3(MapWeatherKiri3 *kiri, s32 frames) {
    if (frames == 0) {
        kiri->mFadeTargetLevel = 0x1000;
        kiri->mFadeLevel = kiri->mFadeTargetLevel;
        return;
    }
    kiri->mFadeStartLevel = kiri->mFadeLevel;
    kiri->mFadeTargetLevel = 0x1000;
    kiri->mFadeFrames = 0;
    kiri->mFadeFrameCount = frames;
}

void FadeOutMapWeatherKiri3(MapWeatherKiri3 *kiri, s32 frames) {
    if (frames == 0) {
        kiri->mFadeTargetLevel = 0;
        kiri->mFadeLevel = kiri->mFadeTargetLevel;
        return;
    }
    kiri->mFadeStartLevel = kiri->mFadeLevel;
    kiri->mFadeTargetLevel = 0;
    kiri->mFadeFrames = 0;
    kiri->mFadeFrameCount = frames;
}

void UpdateMapWeatherKiri3(MapWeatherKiri3 *kiri) {
    s32 start;
    s32 ratio;
    s64 delta;

    if (kiri->mFadeLevel != kiri->mFadeTargetLevel) {
        kiri->mFadeFrames++;
        if (kiri->mFadeFrames >= kiri->mFadeFrameCount) {
            kiri->mFadeLevel = kiri->mFadeTargetLevel;
        } else {
            start = kiri->mFadeStartLevel;
            ratio = (kiri->mFadeFrames << 12) / kiri->mFadeFrameCount;
            delta = kiri->mFadeTargetLevel - start;
            kiri->mFadeLevel = start + (s32) ((delta * ratio + 0x800) >> 12);
            if (kiri->mFadeLevel > 0x1000) {
                kiri->mFadeLevel = 0x1000;
            } else if (kiri->mFadeLevel < 0) {
                kiri->mFadeLevel = 0;
            }
        }
    }
    if (kiri->mFadeLevel > 0 && kiri->mLoaded == 0) {
        LoadWipeTexture(&kiri->mMap->mUnk_0374, &kiri->mKiri3Dat, "wipe/kiri3.dat", 6);
        kiri->mLoaded = TRUE;
    }
}

void AnimateMapWeatherKiri3(MapWeatherKiri3 *kiri) {
    if (kiri->mFadeLevel > 0) {
        kiri->mTexOffsetX += WIPE_SCROLL_PER_FRAME;
        if (kiri->mTexOffsetX > WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetX -= WIPE_SCROLL_WRAP;
        } else if (kiri->mTexOffsetX < -WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetX += WIPE_SCROLL_WRAP;
        }
        kiri->mTexOffsetY += WIPE_SCROLL_PER_FRAME;
        if (kiri->mTexOffsetY > WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetY -= WIPE_SCROLL_WRAP;
        } else if (kiri->mTexOffsetY < -WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetY += WIPE_SCROLL_WRAP;
        }
    }
}

void DrawKiriQuad(Map *map, Unk020b63a0 *texture, u32 color, s32 level, s32 maxAlpha, s32 offsetX, s32 offsetY) {
    u32 texels;
    u32 palette;
    s32 alpha;
    s32 x;
    s32 y;
    u32 texLeft;
    u32 topBits;
    u32 texRight;
    u32 bottomBits;
    UnkStruct_02053f40 *camera;

    if (level > 0) {
        camera = data_020f44bc->mUnk_6f18;
        if (camera != NULL) {
            Vec3 view = func_02053dd0(camera, map);
            reg_G3_VIEWPORT = 0xbfff0000;
            reg_G3_COLOR = color;
            reg_G3_MTX_MODE = 0;
            G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
            reg_G3_MTX_STORE = 0;
            reg_G3_MTX_PUSH = 0;
            reg_G3_MTX_MODE = 2;
            reg_G3_MTX_IDENTITY = 0;
            alpha = 0;
            if (level > 0x1000) {
                alpha = maxAlpha;
            } else if (level >= 0) {
                alpha = (s32) (((s64) maxAlpha * level + 0x800) >> 12);
                if (alpha > maxAlpha) {
                    alpha = maxAlpha;
                } else if (alpha < 0) {
                    alpha = 0;
                }
            }
            if (alpha > 0) {
                texels = GetVramTextureOffset(texture);
                palette = GetVramPaletteOffset(texture);
                reg_G3_POLYGON_ATTR = (alpha << 16) | 0x010000c0;
                reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x5a430000;
                reg_G3_TEXPLTT_BASE = palette >> 4;
                x = ((view.x >> 9) % 128 << 12) + offsetX;
                y = ((view.z >> 9) % 128 << 12) + offsetY;
                reg_G3_BEGIN_VTXS = 1;
                topBits = (u16) (y << 8 >> 16) << 16;
                texLeft = (u16) (x << 8 >> 16);
                reg_G3_TEXCOORD = texLeft | topBits;
                reg_G3_VTX_16 = 0x1000f000;
                reg_G3_VTX_16 = 0;
                texRight = (u16) ((x + 0x100000) << 8 >> 16);
                reg_G3_TEXCOORD = texRight | topBits;
                reg_G3_VTX_XY = 0x10001000;
                bottomBits = (u16) ((y + 0x100000) << 8 >> 16) << 16;
                reg_G3_TEXCOORD = texRight | bottomBits;
                reg_G3_VTX_XY = 0xf0001000;
                reg_G3_TEXCOORD = texLeft | bottomBits;
                reg_G3_VTX_XY = 0xf000f000;
                reg_G3_END_VTXS = 0;
            }
        }
    }
}

void DrawMapWeatherKiri3(MapWeatherKiri3 *kiri) {
    if (kiri->mFadeLevel > 0) {
        DrawKiriQuad(kiri->mMap, &kiri->mKiri3Dat, 0x7fff, kiri->mFadeLevel, 25, kiri->mTexOffsetX, kiri->mTexOffsetY);
    }
}

MapWeatherPulseKiri *InitMapWeatherPulseKiri(MapWeatherPulseKiri *kiri, Map *map) {
    kiri->mMap = map;
    ConstructTextureVram(&kiri->mKiri3Dat);
    kiri->mFadeLevel = 0;
    kiri->mFadeTargetLevel = 0;
    kiri->mTexOffsetX = 0;
    kiri->mTexOffsetY = 0;
    kiri->mPulseAngle = 0;
    kiri->mPulsePauseTimer = 0;
    kiri->mLoaded = FALSE;
    kiri->mFastScroll = FALSE;
    return kiri;
}

MapWeatherPulseKiri *ReleaseMapWeatherPulseKiri(MapWeatherPulseKiri *kiri) {
    DestructTextureVram(&kiri->mKiri3Dat);
    return kiri;
}

void FadeInMapWeatherPulseKiri(MapWeatherPulseKiri *view, s32 frames) {
    if (frames == 0) {
        view->mFadeTargetLevel = 0x1000;
        view->mFadeLevel = view->mFadeTargetLevel;
    } else {
        view->mFadeStartLevel = view->mFadeLevel;
        view->mFadeTargetLevel = 0x1000;
        view->mFadeFrames = 0;
        view->mFadeFrameCount = frames;
    }
    view->mFastScroll = FALSE;
}

void FadeOutMapWeatherPulseKiri(MapWeatherPulseKiri *view, s32 frames) {
    if (frames == 0) {
        view->mFadeTargetLevel = 0;
        view->mFadeLevel = view->mFadeTargetLevel;
    } else {
        view->mFadeStartLevel = view->mFadeLevel;
        view->mFadeTargetLevel = 0;
        view->mFadeFrames = 0;
        view->mFadeFrameCount = frames;
    }
    view->mFastScroll = FALSE;
}

static inline void WriteCircleTexCoord(s16 texS, s16 texT) {
    reg_G3_TEXCOORD = (u16) texS | (u16) texT << 16;
}
static inline void WriteCircleVtxXY(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | (u16) y << 16;
}
static inline void WriteCircleVtx(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = (u16) x | (u16) y << 16;
    reg_G3_VTX_16 = z;
}
// The fast scroll does not run: mFastScroll is only ever set to FALSE.
void UpdateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri) {
    s32 start;

    if (kiri->mFadeLevel != kiri->mFadeTargetLevel) {
        kiri->mFadeFrames++;
        if (kiri->mFadeFrames >= kiri->mFadeFrameCount) {
            kiri->mFadeLevel = kiri->mFadeTargetLevel;
        } else {
            start = kiri->mFadeStartLevel;
            kiri->mFadeLevel =
                start +
                (s32) (((s64) (kiri->mFadeTargetLevel - start) * ((kiri->mFadeFrames << 12) / kiri->mFadeFrameCount) +
                        0x800) >>
                       12);
            if (kiri->mFadeLevel > 0x1000) {
                kiri->mFadeLevel = 0x1000;
            } else if (kiri->mFadeLevel < 0) {
                kiri->mFadeLevel = 0;
            }
        }
    }
    if (kiri->mFadeLevel > 0) {
        if (kiri->mLoaded == 0) {
            LoadWipeTexture(&kiri->mMap->mUnk_0374, &kiri->mKiri3Dat, "wipe/kiri3.dat", 6);
            kiri->mLoaded = TRUE;
        }
        if (kiri->mFastScroll != 0) {
            kiri->mExtraScrollPerFrame = kiri->mExtraScrollPerFrame + 150;
            if (kiri->mExtraScrollPerFrame > KIRI_FAST_SCROLL_MAX) {
                kiri->mExtraScrollPerFrame = KIRI_FAST_SCROLL_MAX;
            }
        }
    }
}

void AnimateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri) {
    Unk0206118cA angle;
    s32 speedX;
    s32 speedY;
    s32 extra;

    if (kiri->mFadeLevel != kiri->mFadeTargetLevel) {
        angle = (Unk0206118cA) gPulseAnglePerFrame;
        angle = (Unk0206118cA) (s32) (kiri->mPulseAngle + (s32) angle);
        if ((s32) angle > 0xffff) {
            kiri->mPulseAngle = 0;
        } else {
            kiri->mPulseAngle = (s32) angle;
        }
        kiri->mPulsePauseTimer = 0;
    }
    if (kiri->mPulsePauseTimer != 0) {
        if (kiri->mFadeLevel == 0x1000) {
            kiri->mPulsePauseTimer--;
        }
    } else {
        angle = (Unk0206118cA) gPulseAnglePerFrame;
        angle = (Unk0206118cA) (s32) (kiri->mPulseAngle + (s32) angle);
        if ((s32) angle > 0xffff) {
            kiri->mPulseAngle = 0;
            kiri->mPulsePauseTimer = gPulsePauseFrameCount;
        } else {
            kiri->mPulseAngle = (s32) angle;
        }
    }
    if (kiri->mFadeLevel > 0) {
        speedX = WIPE_SCROLL_PER_FRAME;
        speedY = speedX;
        if (kiri->mFastScroll != 0) {
            extra = kiri->mExtraScrollPerFrame;
            speedX = speedX + extra;
            if (speedX > KIRI_FAST_SCROLL_MAX) {
                speedX = KIRI_FAST_SCROLL_MAX;
            }
            speedY = speedY + extra;
            if (speedY > KIRI_FAST_SCROLL_MAX) {
                speedY = KIRI_FAST_SCROLL_MAX;
            }
        }
        kiri->mTexOffsetX = kiri->mTexOffsetX + speedX;
        if (kiri->mTexOffsetX > WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetX = kiri->mTexOffsetX - WIPE_SCROLL_WRAP;
        } else if (kiri->mTexOffsetX < -WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetX = kiri->mTexOffsetX + WIPE_SCROLL_WRAP;
        }
        kiri->mTexOffsetY = kiri->mTexOffsetY + speedY;
        if (kiri->mTexOffsetY > WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetY = kiri->mTexOffsetY - WIPE_SCROLL_WRAP;
        } else if (kiri->mTexOffsetY < -WIPE_SCROLL_WRAP) {
            kiri->mTexOffsetY = kiri->mTexOffsetY + WIPE_SCROLL_WRAP;
        }
    }
}

void DrawMapWeatherPulseKiri(MapWeatherPulseKiri *kiri) {
    s32 swing;
    s32 alpha;
    s32 tintMax;
    s32 tintAlpha;

    if (kiri->mLoaded != 0 && kiri->mFadeLevel > 0) {
        swing = (0x1000 - gSinCosTable[((kiri->mPulseAngle >> 4) << 1) + 1]) >> 1;
        alpha = gPulseKiriAlphaMax;
        if (swing > 0) {
            alpha = alpha - ((swing * (alpha - gPulseKiriAlphaMin)) >> 12);
        }
        DrawKiriQuad(kiri->mMap, &kiri->mKiri3Dat, 0x7fff, kiri->mFadeLevel, alpha, kiri->mTexOffsetX,
                     kiri->mTexOffsetY);
        tintMax = gPulseKiriTintAlphaMax;
        if (swing > 0) {
            tintMax = tintMax - ((swing * (tintMax - gPulseKiriTintAlphaMin)) >> 12);
        }
        if (kiri->mFadeLevel > 0x1000) {
            tintAlpha = tintMax;
        } else if (kiri->mFadeLevel < 0) {
            tintAlpha = 0;
        } else {
            tintAlpha = (s32) (((s64) tintMax * kiri->mFadeLevel + 0x800) >> 12);
            if (tintAlpha > tintMax) {
                tintAlpha = tintMax;
            } else if (tintAlpha < 0) {
                tintAlpha = 0;
            }
        }
        if (tintAlpha > 0) {
            reg_G3_COLOR = 0x7fff;
            reg_G3_POLYGON_ATTR = (tintAlpha << 16) | 0x020000c0;
            reg_G3_TEXIMAGE_PARAM = 0x20000000;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = 0x1000f000;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = 0x10001000;
            reg_G3_VTX_XY = 0xf0001000;
            reg_G3_VTX_XY = 0xf000f000;
            reg_G3_END_VTXS = 0;
        }
    }
}

MapWeatherSmoke::MapWeatherSmoke(Map *map) {
    ConstructTextureVram(&mKiri3Dat);
    mMap = map;
    mFadeLevel = 0;
    mFadeTargetLevel = 0;
    mProximityLevel = 0x1000;
    mTexOffsetX = 0;
    mTexOffsetY = 0;
    mPulseAngle = 0;
    mPulsePauseTimer = 0;
    mLoaded = FALSE;
    mColor = 0x7fff;
    mScrollXPerFrame = WIPE_SCROLL_PER_FRAME;
    mScrollYPerFrame = WIPE_SCROLL_PER_FRAME;
    mPulseKiriAlphaMin = 30;
    mPulseKiriAlphaMax = 30;
    mKiriAlpha = 30;
    mPulseTintAlphaMin = 15;
    mPulseTintAlphaMax = 25;
    mTintAlpha = 20;
    mPulses = FALSE;
    mDrawsTint = TRUE;
}

MapWeatherSmoke::~MapWeatherSmoke() {
    DestructTextureVram(&mKiri3Dat);
}

void MapWeatherSmoke::StartFadeIn(s32 frames) {
    if (frames == 0) {
        mFadeTargetLevel = 0x1000;
        mFadeLevel = mFadeTargetLevel;
    } else {
        mFadeStartLevel = mFadeLevel;
        mFadeTargetLevel = 0x1000;
        mFadeFrames = 0;
        mFadeFrameCount = frames;
    }
}

void MapWeatherSmoke::StartFadeOut(s32 frames) {
    if (frames == 0) {
        mFadeTargetLevel = 0;
        mFadeLevel = mFadeTargetLevel;
    } else {
        mFadeStartLevel = mFadeLevel;
        mFadeTargetLevel = 0;
        mFadeFrames = 0;
        mFadeFrameCount = frames;
    }
}

void MapWeatherSmoke::Update() {
    s32 start;

    if (mFadeLevel != mFadeTargetLevel) {
        mFadeFrames++;
        if (mFadeFrames >= mFadeFrameCount) {
            mFadeLevel = mFadeTargetLevel;
        } else {
            start = mFadeStartLevel;
            mFadeLevel =
                start +
                (s32) (((s64) (mFadeTargetLevel - start) * ((mFadeFrames << 12) / mFadeFrameCount) + 0x800) >> 12);
            if (mFadeLevel > 0x1000) {
                mFadeLevel = 0x1000;
            } else if (mFadeLevel < 0) {
                mFadeLevel = 0;
            }
        }
    }
    if (mFadeLevel > 0 && mLoaded == 0) {
        LoadWipeTexture(&mMap->mUnk_0374, &mKiri3Dat, "wipe/kiri3.dat", 6);
        mLoaded = TRUE;
    }
}

void MapWeatherSmoke::Animate() {
    Unk02060df4A angle;

    if (mFadeLevel != mFadeTargetLevel) {
        angle = (Unk02060df4A) gPulseAnglePerFrame;
        angle = (Unk02060df4A) (s32) (mPulseAngle + (s32) angle);
        if ((s32) angle > 0xffff) {
            mPulseAngle = 0;
        } else {
            mPulseAngle = (s32) angle;
        }
        mPulsePauseTimer = 0;
    }
    if (mPulsePauseTimer != 0) {
        if (mFadeLevel == 0x1000) {
            mPulsePauseTimer--;
        }
    } else {
        angle = (Unk02060df4A) gPulseAnglePerFrame;
        angle = (Unk02060df4A) (s32) (mPulseAngle + (s32) angle);
        if ((s32) angle > 0xffff) {
            mPulseAngle = 0;
            mPulsePauseTimer = gPulsePauseFrameCount;
        } else {
            mPulseAngle = (s32) angle;
        }
    }
    if (mFadeLevel > 0) {
        mTexOffsetX = mTexOffsetX + mScrollXPerFrame;
        if (mTexOffsetX > WIPE_SCROLL_WRAP) {
            mTexOffsetX = mTexOffsetX - WIPE_SCROLL_WRAP;
        } else if (mTexOffsetX < -WIPE_SCROLL_WRAP) {
            mTexOffsetX = mTexOffsetX + WIPE_SCROLL_WRAP;
        }
        mTexOffsetY = mTexOffsetY + mScrollYPerFrame;
        if (mTexOffsetY > WIPE_SCROLL_WRAP) {
            mTexOffsetY = mTexOffsetY - WIPE_SCROLL_WRAP;
        } else if (mTexOffsetY < -WIPE_SCROLL_WRAP) {
            mTexOffsetY = mTexOffsetY + WIPE_SCROLL_WRAP;
        }
    }
}

void MapWeatherSmoke::Draw() {
    s32 blend;
    s32 alpha;
    s32 fullTintAlpha;
    s32 tintAlpha;
    s32 cosine;

    if (mLoaded == 0) {
        return;
    }
    if (mFadeLevel <= 0) {
        return;
    }
    cosine = gSinCosTable[((mPulseAngle >> 4) << 1) + 1];
    blend = (0x1000 - cosine) >> 1;
    if (mPulses != 0) {
        if (blend > 0) {
            alpha = mPulseKiriAlphaMax - ((blend * (mPulseKiriAlphaMax - mPulseKiriAlphaMin)) >> 12);
        } else {
            alpha = mPulseKiriAlphaMax;
        }
    } else {
        alpha = mKiriAlpha;
    }
    if (mProximityLevel < 0x1000) {
        alpha = (alpha * mProximityLevel) >> 12;
    }
    DrawKiriQuad(mMap, &mKiri3Dat, mColor, mFadeLevel, alpha, mTexOffsetX, mTexOffsetY);
    if (mDrawsTint != 0) {
        if (mPulses != 0) {
            if (blend > 0) {
                fullTintAlpha = mPulseTintAlphaMax - ((blend * (mPulseTintAlphaMax - mPulseTintAlphaMin)) >> 12);
            } else {
                fullTintAlpha = mPulseTintAlphaMax;
            }
        } else {
            fullTintAlpha = mTintAlpha;
        }
        if (mFadeLevel > 0x1000) {
            tintAlpha = fullTintAlpha;
        } else if (mFadeLevel < 0) {
            tintAlpha = 0;
        } else {
            tintAlpha = (s32) (((s64) fullTintAlpha * mFadeLevel + 0x800) >> 12);
            if (tintAlpha > fullTintAlpha) {
                tintAlpha = fullTintAlpha;
            } else if (tintAlpha < 0) {
                tintAlpha = 0;
            }
        }
        if (mProximityLevel < 0x1000) {
            tintAlpha = (tintAlpha * mProximityLevel) >> 12;
        }
        if (tintAlpha > 0) {
            reg_G3_COLOR = mColor;
            reg_G3_POLYGON_ATTR = (tintAlpha << 16) | 0x020000c0;
            reg_G3_TEXIMAGE_PARAM = 0x20000000;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = 0x1000f000;
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = 0x10001000;
            reg_G3_VTX_XY = 0xf0001000;
            reg_G3_VTX_XY = 0xf000f000;
            reg_G3_END_VTXS = 0;
        }
    }
}

MapWeatherSmokeWhite::MapWeatherSmokeWhite(Map *map, s32 color) : MapWeatherSmoke(map) {
    mColor = color;
    mAutoFadeOut = FALSE;
    mHasPosition = FALSE;
    mHoldTimer = 0;
}

MapWeatherSmokeWhite::~MapWeatherSmokeWhite() {}

// A smoke with a position thins out as the view point moves away from it.
void MapWeatherSmokeWhite::Update() {
    Vec3 fromSmoke;
    UnkStruct_02053f40 *camera;
    s32 level;
    s32 distance;
    s32 delta;

    if (mHasPosition != 0) {
        camera = data_020f44bc->mUnk_6f18;
        if (camera != NULL) {
            const Vec3 &view = func_02053dd0(camera, mMap);
            fromSmoke = view;
            SubtractSmokePosition(this, &fromSmoke);
            distance = VEC_Mag(&fromSmoke);
            if (distance < SMOKE_NEAR_DISTANCE) {
                level = 0x1000;
            } else if (distance > SMOKE_FAR_DISTANCE) {
                level = 0;
            } else {
                level = 0x1000 - DivideFixed(distance - SMOKE_NEAR_DISTANCE, 0x10000);
            }
        } else {
            level = 0x1000;
        }
        delta = level - mProximityLevel;
        if (delta > SMOKE_PROXIMITY_CHANGE_MAX) {
            level = mProximityLevel + SMOKE_PROXIMITY_CHANGE_MAX;
        } else if (delta < -SMOKE_PROXIMITY_CHANGE_MAX) {
            level = mProximityLevel - SMOKE_PROXIMITY_CHANGE_MAX;
        }
        mProximityLevel = level;
    } else {
        mProximityLevel = 0x1000;
    }
    if (mAutoFadeOut != 0) {
        if (mFadeLevel == 0x1000) {
            if (mHoldTimer > 0) {
                mHoldTimer--;
                if (mHoldTimer == 0) {
                    StartFadeOut(0x2d0);
                }
            }
        }
    }
    MapWeatherSmoke::Update();
}

MapWeatherKaze *InitMapWeatherKaze(MapWeatherKaze *kaze, Map *map) {
    s32 i;
    MapWeatherKaze *slot;

    kaze->mMap = map;
    kaze->mRandom.mSeed = 7;
    kaze->mRandom.mValue = 7;
    ConstructTextureVram(&kaze->mKaze4Dat);
    ConstructTextureVram(&kaze->mKazeBgDat);
    kaze->mState = MAP_WEATHER_FADE_OFF;
    kaze->mBackScroll = 0;
    kaze->mFadeFrames = 0;
    kaze->mFadeFrameCount = 0;
    kaze->mStrength = 30;
    kaze->mLoaded = FALSE;
    kaze->mAngle = 0;
    kaze->mSin = gSinCosTable[0];
    kaze->mCos = gSinCosTable[1];
    for (i = 0; i < KAZE_STREAK_COUNT; i++) {
        Unk02060a94A offset = (Unk02060a94A) (i * 12);
        s16 startX = RandomSigned(&kaze->mRandom, 0x1680);
        slot = (MapWeatherKaze *) ((u8 *) kaze + (s32) offset);
        slot->mStreaks[0].mX = startX;
        slot->mStreaks[0].mY = RandomSigned(&kaze->mRandom, 0xc00);
        slot->mStreaks[0].mTravel = RandomBelow(&kaze->mRandom, 0x78) << 12;
        if (i < 3) {
            slot->mStreaks[0].mTravelPerFrame = 0x1000;
        } else if (i < 6) {
            slot->mStreaks[0].mTravelPerFrame = 0xaaa;
        } else {
            slot->mStreaks[0].mTravelPerFrame = 0x800;
        }
    }
    return kaze;
}

MapWeatherKaze *ReleaseMapWeatherKaze(MapWeatherKaze *kaze) {
    DestructTextureVram(&kaze->mKazeBgDat);
    DestructTextureVram(&kaze->mKaze4Dat);
    return kaze;
}

void StartMapWeatherKaze(MapWeatherKaze *kaze, s32 frames) {
    if (kaze->mState != MAP_WEATHER_FADE_ON) {
        kaze->mState = (frames > 0) ? MAP_WEATHER_FADE_IN : MAP_WEATHER_FADE_ON;
        kaze->mFadeFrames = 0;
        kaze->mFadeFrameCount = frames;
    }
}

void StopMapWeatherKaze(MapWeatherKaze *kaze, s32 frames) {
    if (kaze->mState != MAP_WEATHER_FADE_OFF) {
        kaze->mState = (frames > 0) ? MAP_WEATHER_FADE_OUT : MAP_WEATHER_FADE_OFF;
        kaze->mFadeFrames = 0;
        kaze->mFadeFrameCount = frames;
    }
}

void UpdateMapWeatherKaze(MapWeatherKaze *kaze) {
    if (kaze->mFadeFrames < kaze->mFadeFrameCount) {
        kaze->mFadeFrames++;
        if (kaze->mFadeFrames == kaze->mFadeFrameCount) {
            if (kaze->mState == MAP_WEATHER_FADE_IN) {
                kaze->mState = MAP_WEATHER_FADE_ON;
            } else {
                kaze->mState = MAP_WEATHER_FADE_OFF;
            }
            kaze->mFadeFrameCount = 0;
            kaze->mFadeFrames = kaze->mFadeFrameCount;
        }
    }
    if (kaze->mState != MAP_WEATHER_FADE_OFF && kaze->mLoaded == 0) {
        LoadWipeTexture(&kaze->mMap->mUnk_0374, &kaze->mKaze4Dat, "wipe/kaze4.dat", 6);
        LoadWipeTexture(&kaze->mMap->mUnk_0374, &kaze->mKazeBgDat, "wipe/kaze_bg.dat", 6);
        kaze->mLoaded = TRUE;
    }
}

static inline void SubtractSmokePosition(MapWeatherSmokeWhite *smoke, Vec3 *vector) {
    Vec3 position;
    position = smoke->mPosition;
    SubtractFromVec(vector, &position);
}

void AnimateMapWeatherKaze(MapWeatherKaze *kaze) {
    s32 i;

    if (kaze->mState != MAP_WEATHER_FADE_OFF) {
        for (i = 0; i < KAZE_STREAK_COUNT; i++) {
            kaze->mStreaks[i].mTravel = kaze->mStreaks[i].mTravel + kaze->mStreaks[i].mTravelPerFrame;
            if (kaze->mStreaks[i].mTravel >> 12 > 120) {
                kaze->mStreaks[i].mX = -0xe80;
                kaze->mStreaks[i].mY = RandomSigned(&kaze->mRandom, 0xc00);
                kaze->mStreaks[i].mTravel = 0;
            }
        }
        kaze->mBackScroll = kaze->mBackScroll + 0x3000;
        if (kaze->mBackScroll > WIPE_SCROLL_WRAP) {
            kaze->mBackScroll = kaze->mBackScroll - WIPE_SCROLL_WRAP;
        }
    }
}

// Kaze (wind): ten rotated streaks over a scrolling background.
void DrawMapWeatherKaze(MapWeatherKaze *kaze) {
    s32 alpha;
    s32 ratio;
    s32 streakAlpha;
    s32 i;
    s32 scroll;
    UnkStruct_02053f40 *camera;
    Vec3 view;
    Vec3 view2;
    u32 texels;
    u32 palette;
    s32 left;
    s32 top;
    u32 leftBits;
    u32 topBits;
    u32 rightBits;
    u32 bottomBits;
    u32 texLeft;
    u32 texRight;

    if (kaze->mLoaded == 0) {
        return;
    }
    if (kaze->mState == MAP_WEATHER_FADE_OFF) {
        return;
    }
    if (kaze->mState == MAP_WEATHER_FADE_ON) {
        alpha = 0x1000;
    } else if (kaze->mState == MAP_WEATHER_FADE_IN) {
        if (kaze->mFadeFrames == kaze->mFadeFrameCount) {
            alpha = 0x1000;
        } else {
            alpha = (kaze->mFadeFrames << 12) / kaze->mFadeFrameCount;
        }
    } else if (kaze->mState == MAP_WEATHER_FADE_OUT) {
        if (kaze->mFadeFrames == kaze->mFadeFrameCount) {
            alpha = 0;
        } else {
            alpha = 0x1000 - (kaze->mFadeFrames << 12) / kaze->mFadeFrameCount;
        }
    } else {
        alpha = 0;
    }
    if (kaze->mStrength < 1) {
        alpha = 0;
    } else if (kaze->mStrength < 31) {
        ratio = (kaze->mStrength << 12) / 30;
        alpha = (s32) (((s64) alpha * ratio + 0x800) >> 12);
        if (alpha > 0x1000) {
            alpha = 0x1000;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    camera = data_020f44bc->mUnk_6f18;
    if (camera == NULL) {
        return;
    }
    view = func_02053dd0(camera, kaze->mMap);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    G3_RotZ(-kaze->mSin, kaze->mCos);
    if (alpha == 0) {
        streakAlpha = 0;
    } else if (alpha == 0x1000) {
        streakAlpha = 30;
    } else {
        streakAlpha = (s32) (((s64) alpha * 30 + 0x800) >> 12);
        if (streakAlpha > 30) {
            streakAlpha = 30;
        } else if (streakAlpha < 0) {
            streakAlpha = 0;
        }
    }
    if (streakAlpha > 0) {
        reg_G3_POLYGON_ATTR = (streakAlpha << 16) | 0x01000080;
        texels = GetVramTextureOffset(&kaze->mKaze4Dat);
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x59330000;
        palette = GetVramPaletteOffset(&kaze->mKaze4Dat);
        reg_G3_TEXPLTT_BASE = palette >> 4;
        reg_G3_BEGIN_VTXS = 1;
        for (i = 0; i < KAZE_STREAK_COUNT; i++) {
            left = (s16) (kaze->mStreaks[i].mX - 0x3c00 + ((kaze->mStreaks[i].mTravel >> 12) << 8));
            top = kaze->mStreaks[i].mY;
            reg_G3_TEXCOORD = 0x01000000;
            topBits = (u16) top << 16;
            leftBits = (u16) left;
            reg_G3_VTX_16 = leftBits | topBits;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x01000400;
            rightBits = (u16) (s16) (left + 0x800);
            reg_G3_VTX_XY = rightBits | topBits;
            reg_G3_TEXCOORD = 0x400;
            bottomBits = (u16) (s16) (top + 0x200) << 16;
            reg_G3_VTX_XY = rightBits | bottomBits;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_XY = leftBits | bottomBits;
        }
        reg_G3_END_VTXS = 0;
    }
    if (alpha == 0) {
        alpha = 0;
    } else if (alpha == 0x1000) {
        alpha = 16;
    } else {
        alpha = (s32) (((s64) alpha * 16 + 0x800) >> 12);
        if (alpha > 16) {
            alpha = 16;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    view2 = func_02053dd0(camera, kaze->mMap);
    reg_G3_POLYGON_ATTR = (alpha << 16) | 0x02000080;
    texels = GetVramTextureOffset(&kaze->mKazeBgDat);
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x5a430000;
    palette = GetVramPaletteOffset(&kaze->mKazeBgDat);
    reg_G3_TEXPLTT_BASE = palette >> 4;
    scroll = WIPE_SCROLL_WRAP - kaze->mBackScroll;
    reg_G3_BEGIN_VTXS = 1;
    texLeft = (u16) (scroll << 8 >> 16);
    reg_G3_TEXCOORD = texLeft;
    reg_G3_VTX_16 = 0x1800e000;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = texLeft | 0x18000000;
    reg_G3_VTX_XY = 0xe800e000;
    texRight = (u16) ((scroll + 0x200000) << 8 >> 16);
    reg_G3_TEXCOORD = texRight | 0x18000000;
    reg_G3_VTX_XY = 0xe8002000;
    reg_G3_TEXCOORD = texRight;
    reg_G3_VTX_XY = 0x18002000;
    reg_G3_END_VTXS = 0;
}

MapWeatherSandstorm *InitMapWeatherSandstorm(MapWeatherSandstorm *sandstorm, Map *map) {
    sandstorm->mMap = map;
    sandstorm->mRandom.mSeed = 7;
    sandstorm->mRandom.mValue = 7;
    ConstructTextureVram(&sandstorm->mSandstormDat);
    sandstorm->mState = MAP_WEATHER_FADE_OFF;
    sandstorm->mScroll = 0;
    sandstorm->mFadeFrames = 0;
    sandstorm->mFadeFrameCount = 0;
    sandstorm->mStrength = 30;
    sandstorm->mLoaded = FALSE;
    sandstorm->mAngle = 0;
    sandstorm->mSin = gSinCosTable[0];
    sandstorm->mCos = gSinCosTable[1];
    sandstorm->mScrollScale = 0x1000;
    return sandstorm;
}

MapWeatherSandstorm *ReleaseMapWeatherSandstorm(MapWeatherSandstorm *sandstorm) {
    DestructTextureVram(&sandstorm->mSandstormDat);
    return sandstorm;
}

// Nothing here starts this layer: mState stays 0 after init.
void UpdateMapWeatherSandstorm(MapWeatherSandstorm *layer) {
    if (layer->mFadeFrames < layer->mFadeFrameCount) {
        layer->mFadeFrames++;
        if (layer->mFadeFrames == layer->mFadeFrameCount) {
            if (layer->mState == MAP_WEATHER_FADE_IN) {
                layer->mState = MAP_WEATHER_FADE_ON;
            } else {
                layer->mState = MAP_WEATHER_FADE_OFF;
            }
            layer->mFadeFrameCount = 0;
            layer->mFadeFrames = layer->mFadeFrameCount;
        }
    }
    if (layer->mState != MAP_WEATHER_FADE_OFF && layer->mLoaded == 0) {
        layer->mLoaded = TRUE;
        LoadWipeTexture(&layer->mMap->mUnk_0374, &layer->mSandstormDat, "wipe/sandstorm.dat", 6);
    }
}

void AnimateMapWeatherSandstorm(MapWeatherSandstorm *sandstorm) {
    if (sandstorm->mState != MAP_WEATHER_FADE_OFF) {
        sandstorm->mScroll = sandstorm->mScroll + (s32) (((s64) sandstorm->mScrollScale * 0x3000 + 0x800) >> 12);
        if (sandstorm->mScroll > WIPE_SCROLL_WRAP) {
            sandstorm->mScroll = sandstorm->mScroll - WIPE_SCROLL_WRAP;
        }
    }
}

void DrawMapWeatherSandstorm(MapWeatherSandstorm *sandstorm) {
    s32 alpha;
    s32 ratio;
    UnkStruct_02053f40 *camera;
    Vec3 view;
    Vec3 view2;
    u32 texels;
    u32 palette;
    s32 scroll;
    u32 texLeft;
    u32 texRight;

    if (sandstorm->mLoaded == 0) {
        return;
    }
    if (sandstorm->mState == MAP_WEATHER_FADE_OFF) {
        return;
    }
    if (sandstorm->mState == MAP_WEATHER_FADE_ON) {
        alpha = 0x1000;
    } else if (sandstorm->mState == MAP_WEATHER_FADE_IN) {
        if (sandstorm->mFadeFrames == sandstorm->mFadeFrameCount) {
            alpha = 0x1000;
        } else {
            alpha = (sandstorm->mFadeFrames << 12) / sandstorm->mFadeFrameCount;
        }
    } else if (sandstorm->mState == MAP_WEATHER_FADE_OUT) {
        if (sandstorm->mFadeFrames == sandstorm->mFadeFrameCount) {
            alpha = 0;
        } else {
            alpha = 0x1000 - (sandstorm->mFadeFrames << 12) / sandstorm->mFadeFrameCount;
        }
    } else {
        alpha = 0;
    }
    if (sandstorm->mStrength < 1) {
        alpha = 0;
    } else if (sandstorm->mStrength < 31) {
        ratio = (sandstorm->mStrength << 12) / 30;
        alpha = (s32) (((s64) alpha * ratio + 0x800) >> 12);
        if (alpha > 0x1000) {
            alpha = 0x1000;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    camera = data_020f44bc->mUnk_6f18;
    if (camera == NULL) {
        return;
    }
    view = func_02053dd0(camera, sandstorm->mMap);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    G3_RotZ(-sandstorm->mSin, sandstorm->mCos);
    if (alpha == 0) {
        alpha = 0;
    } else if (alpha == 0x1000) {
        alpha = 16;
    } else {
        alpha = (s32) (((s64) alpha * 16 + 0x800) >> 12);
        if (alpha > 16) {
            alpha = 16;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    view2 = func_02053dd0(camera, sandstorm->mMap);
    reg_G3_POLYGON_ATTR = (alpha << 16) | 0x02000080;
    texels = GetVramTextureOffset(&sandstorm->mSandstormDat);
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x5a430000;
    palette = GetVramPaletteOffset(&sandstorm->mSandstormDat);
    reg_G3_TEXPLTT_BASE = palette >> 4;
    scroll = WIPE_SCROLL_WRAP - sandstorm->mScroll;
    reg_G3_BEGIN_VTXS = 1;
    texLeft = (u16) (scroll << 8 >> 16);
    reg_G3_TEXCOORD = texLeft;
    reg_G3_VTX_16 = 0x1800e000;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = texLeft | 0x18000000;
    reg_G3_VTX_XY = 0xe800e000;
    texRight = (u16) ((scroll + 0x200000) << 8 >> 16);
    reg_G3_TEXCOORD = texRight | 0x18000000;
    reg_G3_VTX_XY = 0xe8002000;
    reg_G3_TEXCOORD = texRight;
    reg_G3_VTX_XY = 0x18002000;
    reg_G3_END_VTXS = 0;
}

MapWeatherWCircle *InitMapWeatherWCircle(MapWeatherWCircle *circle, Map *map) {
    circle->mMap = map;
    ConstructTextureVram(&circle->mWCircleDat);
    circle->mRunning = FALSE;
    circle->mFadeToBlack = FALSE;
    circle->mLoaded = FALSE;
    circle->mCenter.x = 0x80;
    circle->mCenter.y = 0x60;
    return circle;
}

MapWeatherWCircle *ReleaseMapWeatherWCircle(MapWeatherWCircle *circle) {
    DestructTextureVram(&circle->mWCircleDat);
    return circle;
}

// The circle texture plays, then white holds and fades. mFadeToBlack is never set, so no black follows.
void UpdateMapWeatherWCircle(MapWeatherWCircle *circle) {
    if (circle->mRunning != 0) {
        circle->mFrames++;
        if (circle->mFadeToBlack == 0) {
            if (circle->mFrames == WCIRCLE_WHITE_END_FRAME) {
                circle->mRunning = FALSE;
            }
        } else if (circle->mFrames == WCIRCLE_BLACK_END_FRAME) {
            circle->mRunning = FALSE;
        }
    }
}

void NopMapWeatherWCircle(MapWeatherWCircle *circle) {}

void SetupWCircleDraw(MapWeatherWCircle *circle, s32 color) {
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = color;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
}

void DrawMapWeatherWCircle(MapWeatherWCircle *circle) {
    s32 level;
    s32 color;
    u32 texels;
    u32 palette;
    s16 x;
    s16 y;
    s16 texEdge;
    u32 frame;

    if (circle->mRunning == 0) {
        if (circle->mLoaded != 0) {
            circle->mLoaded = FALSE;
            ReleaseTextureVram(&circle->mWCircleDat);
        }
        return;
    }
    frame = circle->mFrames;
    if (frame < WCIRCLE_WHITE_FRAME) {
        if (circle->mLoaded == 0) {
            circle->mLoaded = TRUE;
            LoadWipeTexture(&circle->mMap->mUnk_0374, &circle->mWCircleDat, "wipe/w_circle.dat", 6);
        }
        level = 0x1000 - circle->mFrames * 0x88;
        SetupWCircleDraw(circle, 0x7fff);
        texels = GetVramTextureOffset(&circle->mWCircleDat);
        palette = GetVramPaletteOffset(&circle->mWCircleDat);
        reg_G3_POLYGON_ATTR = 0x021f0080;
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x59200000;
        reg_G3_TEXPLTT_BASE = palette >> 4;
        CircleCenter center = circle->mCenter;
        x = (center.x - 0x80) << 13 >> 8;
        y = -(center.y - 0x60) << 13 >> 8;
        reg_G3_BEGIN_VTXS = 1;
        texEdge = level * 0x300 >> 8;
        WriteCircleTexCoord(texEdge, texEdge);
        WriteCircleVtx(x - 0x2d00, x + 0x2d00, 0);
        WriteCircleTexCoord(texEdge, 0);
        WriteCircleVtxXY(x - 0x2d00, y);
        WriteCircleTexCoord(0, 0);
        WriteCircleVtxXY(x, y);
        WriteCircleTexCoord(0, texEdge);
        WriteCircleVtxXY(x, y + 0x2d00);
        WriteCircleTexCoord(texEdge, 0);
        WriteCircleVtx(x - 0x2d00, y, 0);
        WriteCircleTexCoord(texEdge, texEdge);
        WriteCircleVtxXY(x - 0x2d00, y - 0x2d00);
        WriteCircleTexCoord(0, texEdge);
        WriteCircleVtxXY(x, y - 0x2d00);
        WriteCircleTexCoord(0, 0);
        WriteCircleVtxXY(x, y);
        WriteCircleTexCoord(0, texEdge);
        WriteCircleVtx(x, y + 0x2d00, 0);
        WriteCircleTexCoord(0, 0);
        WriteCircleVtxXY(x, y);
        WriteCircleTexCoord(texEdge, 0);
        WriteCircleVtxXY(x + 0x2d00, y);
        WriteCircleTexCoord(texEdge, texEdge);
        WriteCircleVtxXY(x + 0x2d00, y + 0x2d00);
        WriteCircleTexCoord(0, 0);
        WriteCircleVtx(x, y, 0);
        WriteCircleTexCoord(0, texEdge);
        WriteCircleVtxXY(x, y - 0x2d00);
        WriteCircleTexCoord(texEdge, texEdge);
        WriteCircleVtxXY(x + 0x2d00, y - 0x2d00);
        WriteCircleTexCoord(texEdge, 0);
        WriteCircleVtxXY(x + 0x2d00, y);
        reg_G3_END_VTXS = 0;
        return;
    }
    if (frame < WCIRCLE_WHITE_FADE_FRAME) {
        level = 31;
        color = 0x7fff;
    } else if (frame < WCIRCLE_WHITE_END_FRAME) {
        level = (0x1000 - ((s32) ((frame - WCIRCLE_WHITE_FADE_FRAME) << 12) / 30)) * 31 >> 12;
        color = 0x7fff;
    } else if (frame < WCIRCLE_BLACK_PEAK_FRAME) {
        level = (s32) ((frame - WCIRCLE_WHITE_END_FRAME) << 12) / 10 * 8 >> 12;
        color = 0;
    } else if (frame < WCIRCLE_BLACK_END_FRAME) {
        level = -(((s32) ((frame - WCIRCLE_BLACK_PEAK_FRAME) << 12) / 0x262) * 8) >> 12;
        level += 8;
        color = 0;
    }
    if (level > 31) {
        level = 31;
    }
    if (level > 0) {
        SetupWCircleDraw(circle, color);
        reg_G3_POLYGON_ATTR = (level << 16) | 0x020000c0;
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

void StartMapWeatherWCircle(MapWeatherWCircle *circle) {
    circle->mRunning = TRUE;
    circle->mFrames = 0;
}

s32 IsMapWeatherWCircleWhite(MapWeatherWCircle *circle) {
    if (circle->mRunning != 0) {
        if (circle->mFrames >= WCIRCLE_WHITE_FRAME && circle->mFrames <= WCIRCLE_WHITE_FADE_FRAME) {
            return TRUE;
        }
    }
    return FALSE;
}

MapWeatherKiriZentai *InitMapWeatherKiriZentai(MapWeatherKiriZentai *kiri, Map *map) {
    kiri->mMap = map;
    ConstructTextureVram(&kiri->mKiriZentaiDat);
    kiri->mVisible = FALSE;
    kiri->mLoaded = FALSE;
    kiri->mCornerTexOffset = KIRI_ZENTAI_REST_CORNER;
    kiri->mZoomTimer = 0;
    return kiri;
}

MapWeatherKiriZentai *ReleaseMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    DestructTextureVram(&kiri->mKiriZentaiDat);
    return kiri;
}

void UpdateMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    if (kiri->mVisible != 0) {
        if (kiri->mZoomTimer > 0) {
            kiri->mZoomTimer = kiri->mZoomTimer - 1;
        }
    }
}

// While mZoomTimer runs the texture corner moves out to the zoom position, then back to rest.
void AnimateMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    s32 goal;
    s32 delta;

    if (kiri->mVisible != 0) {
        if (kiri->mZoomTimer > 0) {
            goal = -KIRI_ZENTAI_ZOOM_CORNER;
        } else {
            goal = KIRI_ZENTAI_REST_CORNER;
        }
        delta = goal - kiri->mCornerTexOffset;
        if (delta > KIRI_ZENTAI_CORNER_PER_FRAME) {
            kiri->mCornerTexOffset = kiri->mCornerTexOffset + KIRI_ZENTAI_CORNER_PER_FRAME;
            return;
        }
        if (delta < KIRI_ZENTAI_CORNER_PER_FRAME) {
            kiri->mCornerTexOffset = kiri->mCornerTexOffset - KIRI_ZENTAI_CORNER_PER_FRAME;
            return;
        }
        kiri->mCornerTexOffset = goal;
    }
}

void DrawMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    UnkStruct_02053f40 *camera;
    u32 texels;
    u32 palette;
    s32 cornerTex;
    s32 x;
    s32 z;
    s16 texEdge;

    if (kiri->mVisible == 0) {
        return;
    }
    if (kiri->mLoaded == 0) {
        LoadWipeTexture(&kiri->mMap->mUnk_0374, &kiri->mKiriZentaiDat, "wipe/kiri_zentai.dat", 6);
        kiri->mLoaded = TRUE;
    }
    camera = data_020f44bc->mUnk_6f18;
    if (camera == NULL) {
        return;
    }
    Vec3 focus = func_02053e88(camera);
    Vec3 view = func_02053dd0(camera, kiri->mMap);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = 0;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    texels = GetVramTextureOffset(&kiri->mKiriZentaiDat);
    palette = GetVramPaletteOffset(&kiri->mKiriZentaiDat);
    reg_G3_POLYGON_ATTR = 0x011e00c0;
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x5a400000;
    reg_G3_TEXPLTT_BASE = palette >> 4;
    cornerTex = kiri->mCornerTexOffset + 0x80000;
    x = -((view.x - focus.x) >> 9) << 5;
    z = ((view.z - focus.z) >> 9) << 5;
    reg_G3_BEGIN_VTXS = 1;
    texEdge = -cornerTex >> 8;
    WriteZentaiTexCoord(texEdge, texEdge);
    WriteZentaiVtx(x - 0x2000, z + 0x2000, 0);
    WriteZentaiTexCoord(0x800, texEdge);
    WriteZentaiVtxXY(x, z + 0x2000);
    WriteZentaiTexCoord(0x800, 0x800);
    WriteZentaiVtxXY(x, z);
    WriteZentaiTexCoord(texEdge, 0x800);
    WriteZentaiVtxXY(x - 0x2000, z);
    WriteZentaiTexCoord(0x800, texEdge);
    WriteZentaiVtx(x, z + 0x2000, 0);
    WriteZentaiTexCoord(texEdge, texEdge);
    WriteZentaiVtxXY(x + 0x2000, z + 0x2000);
    WriteZentaiTexCoord(texEdge, 0x800);
    WriteZentaiVtxXY(x + 0x2000, z);
    WriteZentaiTexCoord(0x800, 0x800);
    WriteZentaiVtxXY(x, z);
    WriteZentaiTexCoord(texEdge, 0x800);
    WriteZentaiVtx(x - 0x2000, z, 0);
    WriteZentaiTexCoord(0x800, 0x800);
    WriteZentaiVtxXY(x, z);
    WriteZentaiTexCoord(0x800, texEdge);
    WriteZentaiVtxXY(x, z - 0x2000);
    WriteZentaiTexCoord(texEdge, texEdge);
    WriteZentaiVtxXY(x - 0x2000, z - 0x2000);
    WriteZentaiTexCoord(0x800, 0x800);
    WriteZentaiVtx(x, z, 0);
    WriteZentaiTexCoord(texEdge, 0x800);
    WriteZentaiVtxXY(x + 0x2000, z);
    WriteZentaiTexCoord(texEdge, texEdge);
    WriteZentaiVtxXY(x + 0x2000, z - 0x2000);
    WriteZentaiTexCoord(0x800, texEdge);
    WriteZentaiVtxXY(x, z - 0x2000);
    reg_G3_END_VTXS = 0;
}

inline MapWeatherLayers::MapWeatherLayers(Map *map)
    : mUpdateDisabled(FALSE), mLayersHidden(FALSE), mKiri3On(FALSE), mKiriWhiteOn(FALSE), mKiriBlackOn(FALSE),
      mPulseKiriOn(FALSE), mKazeOn(FALSE), mUnk_0047(0), mMap(map) {
    InitMapWeatherKomorebi(&mKomorebi, map);
    InitMapWeatherKiri3(&mKiri3, map);
    InitMapWeatherKiriWhite(&mKiriWhite, map, 0x7fff, -1, -1);
    InitMapWeatherKiriBlack(&mKiriBlack, map);
    InitMapWeatherPulseKiri(&mPulseKiri, map);
    InitMapWeatherKaze(&mKaze, map);
    InitMapWeatherSandstorm(&mSandstorm, map);
}

inline MapWeatherLayers::~MapWeatherLayers() {
    ReleaseMapWeatherSandstorm(&mSandstorm);
    ReleaseMapWeatherKaze(&mKaze);
    ReleaseMapWeatherPulseKiri(&mPulseKiri);
    ReleaseMapWeatherKiri(&mKiriBlack);
    ReleaseMapWeatherKiriWhite(&mKiriWhite);
    ReleaseMapWeatherKiri3(&mKiri3);
    ReleaseMapWeatherKomorebi(&mKomorebi);
}

void ShowMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    kiri->mVisible = TRUE;
}

void HideMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    kiri->mVisible = FALSE;
}

void StartMapWeatherKiriZentaiZoom(MapWeatherKiriZentai *kiri) {
    kiri->mZoomTimer = KIRI_ZENTAI_ZOOM_FRAME_COUNT;
}

MapWeatherNoise *InitMapWeatherNoise(MapWeatherNoise *noise, Map *map) {
    noise->mMap = map;
    ConstructTextureVram(&noise->mNoiseDat);
    noise->mRandom.mSeed = 7;
    noise->mRandom.mValue = 7;
    noise->mVisible = FALSE;
    noise->mLoaded = FALSE;
    noise->mTexOffsetX = 0;
    noise->mTexOffsetY = 0;
    noise->mJitterTimer = 0;
    return noise;
}

MapWeatherNoise *ReleaseMapWeatherNoise(MapWeatherNoise *noise) {
    DestructTextureVram(&noise->mNoiseDat);
    return noise;
}

// Nothing here shows this layer: mVisible is only ever set to FALSE.
void UpdateMapWeatherNoise(MapWeatherNoise *noise) {
    if (noise->mVisible != 0) {
        if (noise->mStopTimer != 0) {
            noise->mStopTimer--;
        } else {
            StopMapWeatherNoise(noise);
        }
    }
}

void AnimateMapWeatherNoise(MapWeatherNoise *noise) {
    if (noise->mVisible != 0) {
        if (noise->mJitterTimer != 0) {
            noise->mJitterTimer--;
            return;
        }
        noise->mJitterTimer = RandomBelow(&noise->mRandom, 4) + 1;
        noise->mTexOffsetX = RandomBelow(&noise->mRandom, 16);
        noise->mTexOffsetY = RandomBelow(&noise->mRandom, 16);
    }
}

void DrawMapWeatherNoise(MapWeatherNoise *layer) {
    u32 texels;
    u32 palette;
    s32 x;
    s32 y;
    u32 texLeft;
    u32 topBits;
    u32 texRight;
    u32 bottomBits;

    if (layer->mVisible != 0) {
        if (layer->mLoaded == 0) {
            LoadWipeTexture(&layer->mMap->mUnk_0374, &layer->mNoiseDat, "wipe/noise.dat", 6);
            layer->mLoaded = TRUE;
        }
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_COLOR = 0x7fff;
        reg_G3_MTX_MODE = 0;
        G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        texels = GetVramTextureOffset(&layer->mNoiseDat);
        palette = GetVramPaletteOffset(&layer->mNoiseDat);
        reg_G3_POLYGON_ATTR = 0x011e00c0;
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | 0x59230000;
        reg_G3_TEXPLTT_BASE = palette >> 4;
        reg_G3_BEGIN_VTXS = 1;
        x = layer->mTexOffsetX;
        y = layer->mTexOffsetY;
        topBits = (u16) (y << 20 >> 16) << 16;
        texLeft = (u16) (x << 20 >> 16);
        reg_G3_TEXCOORD = texLeft | topBits;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        texRight = (u16) ((x + 0x100) << 20 >> 16);
        reg_G3_TEXCOORD = texRight | topBits;
        reg_G3_VTX_XY = 0x10001000;
        bottomBits = (u16) ((y + 0x100) << 20 >> 16) << 16;
        reg_G3_TEXCOORD = texRight | bottomBits;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = texLeft | bottomBits;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

void StopMapWeatherNoise(MapWeatherNoise *noise) {
    noise->mVisible = FALSE;
}

MapWeatherSet::MapWeatherSet(Map *map)
    : MapWeatherLayers(map), mWhiteSmoke(map, 0x7fff), mDarkGraySmoke(map, 0x14a5), mMagentaSmoke(map, 0x7c1f),
      mGraySmoke(map, 0x5294) {
    InitMapWeatherWCircle(&mWCircle, map);
    InitMapWeatherNoise(&mNoise, map);
    InitMapWeatherKiriZentai(&mKiriZentai, map);
    mFileCount = 0;
}

MapWeatherSet::~MapWeatherSet() {
    s32 i;

    for (i = 0; i < mFileCount; i++) {
        FreeBlock(mFiles[i].mData);
    }
    mFileCount = 0;
    ReleaseMapWeatherKiriZentai(&mKiriZentai);
    ReleaseMapWeatherNoise(&mNoise);
    ReleaseMapWeatherWCircle(&mWCircle);
}

static inline void WriteZentaiTexCoord(s16 coordS, s16 coordT) {
    reg_G3_TEXCOORD = (u16) coordS | (u16) coordT << 16;
}
static inline void WriteZentaiVtxXY(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | (u16) y << 16;
}
static inline void WriteZentaiVtx(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = (u16) x | (u16) y << 16;
    reg_G3_VTX_16 = z;
}
void SetMapWeatherKomorebiLevel(MapWeatherLayers *view, s32 level) {
    view->mKomorebi.mLevel = level;
}

void SetMapWeatherKomorebiOffset(MapWeatherLayers *view, s32 offsetX, s32 offsetY) {
    view->mKomorebi.mOffsetX = offsetX;
    view->mKomorebi.mOffsetY = offsetY;
}

void SetMapWeatherKiriWhiteVisible(MapWeatherLayers *view, BOOL shown) {
    view->mKiriWhiteOn = shown;
    if (shown != 0) {
        view->mKiriWhite.mVisible = TRUE;
    } else {
        view->mKiriWhite.mVisible = FALSE;
    }
}

void SetMapWeatherKiriWhiteLevel(MapWeatherLayers *view, s32 level) {
    view->mKiriWhite.mLevel = level;
}

void SetMapWeatherKiriBlackVisible(MapWeatherLayers *view, BOOL shown) {
    view->mKiriBlackOn = shown;
    if (shown != 0) {
        view->mKiriBlack.mVisible = TRUE;
    } else {
        view->mKiriBlack.mVisible = FALSE;
    }
}

void SetMapWeatherKiriBlackLevel(MapWeatherLayers *view, s32 level) {
    view->mKiriBlack.mLevel = level;
}

void SetMapWeatherKiri3(MapWeatherLayers *view, BOOL shown, s32 frames) {
    if (frames == -1) {
        frames = MAP_WEATHER_DEFAULT_FADE_FRAMES;
    }
    if (shown != 0) {
        view->mKiri3On = TRUE;
        FadeInMapWeatherKiri3(&view->mKiri3, frames);
    } else {
        view->mKiri3On = FALSE;
        FadeOutMapWeatherKiri3(&view->mKiri3, frames);
    }
}
