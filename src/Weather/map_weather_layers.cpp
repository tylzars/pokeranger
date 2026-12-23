#include "Weather/map_weather_layers.h"
#include "File/compressible_file.h"
#include "File/data_file_load.h"
#include "Memory/heap_setting_exchange.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Map/map.h"
#include "Graphics/geometry_commands.h"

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

// Returns the buffer for a wipe file name, evicting the least recently used of five when full.
void *FindOrAddWipeFileBuffer(MapWeatherSet *set, const char *name, u32 size) {
    s32 i;
    s32 slot;
    s32 oldestTimer;
    s32 count;
    s32 j;
    WipeFileHeapSettings swap;
    HSN::HeapExpBase *heap;

    if ((size & 3) != 0) {
        size += 4 - (size & 3);
    }
    i = 0;
    count = set->mFileCount;
    for (; i < count; i++) {
        if (strcmp(set->mFiles[i].mName, name) == 0) {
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
    swap.mAllocFromLow = 0;
    heap = gHeapMgr->mCurrentHeap;
    swap.mHeap = heap;
    swap.mAlignment = 4;
    swap.mSavedAlignment = ExchangeAlignment(&heap->mAlignment, &swap.mAlignment);
    swap.mSavedAllocFromLow = ExchangeAllocFromLow(&heap->mAllocFromLow, &swap.mAllocFromLow);
    set->mFiles[slot].mName = name;
    set->mFiles[slot].mTimer = WIPE_FILE_TIMER_MAX;
    set->mFiles[slot].mData = AllocBlock(size);
    swap.mHeap->mAllocFromLow = swap.mSavedAllocFromLow;
    swap.mHeap->mAlignment = swap.mSavedAlignment;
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

void LoadWipeTexture(MapWeatherSet *set, TextureVram *texture, const char *path, s32 format) {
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
    UploadVramTexture(texture, format, texels, texelSize, 0, 0);
    UploadVramPalette(texture, paletteData, paletteSize);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

MapWeatherKomorebi::MapWeatherKomorebi(Map *map) : mMap(map) {
    s32 i;

    mRandom.mSeed = 7;
    mRandom.mValue = 7;
    mLoaded = FALSE;
    mLevel = 0;
    mOffsetX = 0;
    mOffsetY = 0;
    mBeamStates = (KomorebiBeamState *) AllocBlock(KOMOREBI_BEAM_COUNT * sizeof(KomorebiBeamState));
    for (i = 0; i < KOMOREBI_BEAM_COUNT; i++) {
        mBeamStates[i].mJitterFrames = RandomBelow(&mRandom, 100);
        mBeamStates[i].mTexOffsetX = RandomBelow(&mRandom, 8);
        mBeamStates[i].mAlpha = 0;
    }
}

MapWeatherKomorebi::~MapWeatherKomorebi() {
    if (mBeamStates != NULL) {
        FreeBlock(mBeamStates);
    }
}

void NopMapWeatherKomorebi(MapWeatherKomorebi *komorebi) {}

void AnimateMapWeatherKomorebi(MapWeatherKomorebi *komorebi) {
    s32 i;

    if (komorebi->mLevel != 0 && komorebi->mLoaded != 0 && komorebi->mBeamStates != NULL) {
        for (i = 0; i < KOMOREBI_BEAM_COUNT; i++) {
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
    s16 z;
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
        LoadWipeTexture(&layer->mMap->mWeather, &layer->mKomorebiDat, "wipe/komorebi.dat", 1);
        layer->mLoaded = TRUE;
    }
    level = layer->mLevel;
    for (i = 0; i < KOMOREBI_BEAM_COUNT; i++) {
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
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    texels = GetVramTextureOffset(&layer->mKomorebiDat);
    palette = GetVramPaletteOffset(&layer->mKomorebiDat);
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(1, 2, 2) | TEXTURE_WRAP(1, 0));
    reg_G3_TEXPLTT_BASE = palette >> 4;
    reg_G3_COLOR = COLOR15_WHITE;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    offsetX = layer->mOffsetX;
    offsetY = layer->mOffsetY;
    for (i = 0; i < KOMOREBI_BEAM_COUNT; i++) {
        alpha = layer->mBeamStates[i].mAlpha >> 12;
        if (alpha > 0) {
            reg_G3_POLYGON_ATTR = POLYGON_ALPHA(alpha) | (POLYGON_ID(1) | POLYGON_FACES(3));
            reg_G3_BEGIN_VTXS = 1;
            beam = &gKomorebiBeams[i];
            x = (offsetX + beam->mX) << 21 >> 16;
            y = (offsetY + beam->mY) << 21 >> 16;
            width = beam->mWidth;
            z = x + (width << 5);
            jitter = layer->mBeamStates[i].mTexOffsetX << 12;
            texLeft = (u16) (jitter << 8 >> 16);
            reg_G3_TEXCOORD = texLeft | PACK_HIGH_HALFWORD_S16(32 << 4);
            topBits = (u16) y << 16;
            reg_G3_VTX_16 = (u16) x | topBits;
            reg_G3_VTX_16 = 0;
            texLeft |= PACK_HIGH_HALFWORD_S16(-(32 << 4));
            reg_G3_TEXCOORD = texLeft;
            bottomBits = PACK_HIGH_HALFWORD_S16(y + 0x2000);
            reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(x + 0x1ac0) | bottomBits;
            texRight = (u16) (jitter + (width << 13) << 8 >> 16);
            reg_G3_TEXCOORD = texRight | PACK_HIGH_HALFWORD_S16(-(32 << 4));
            reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(z + 0x1ac0) | bottomBits;
            reg_G3_TEXCOORD = texRight | PACK_HIGH_HALFWORD_S16(32 << 4);
            reg_G3_VTX_XY = (u16) z | topBits;
            reg_G3_END_VTXS = 0;
        }
    }
    reg_G3_MTX_POP = 1;
}

MapWeatherKiri::MapWeatherKiri(Map *map, s32 color, s32 kiriAlpha, s32 zentaiAlpha) : mMap(map) {
    mVisible = FALSE;
    mLevel = 0;
    mTexOffsetX = 0;
    mTexOffsetY = 0;
    mLoaded = FALSE;
    mColor = color;
    if (kiriAlpha == -1) {
        mKiri3Alpha = 25;
    } else {
        mKiri3Alpha = kiriAlpha;
    }
    if (zentaiAlpha == -1) {
        mKiriZentaiAlpha = 30;
    } else {
        mKiriZentaiAlpha = zentaiAlpha;
    }
}

MapWeatherKiri::~MapWeatherKiri() {}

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
    MapCamera *camera;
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
    u16 texLeft;
    u32 rowBits;
    u16 texRight;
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
        LoadWipeTexture(&kiri->mMap->mWeather, &kiri->mKiriZentaiDat, "wipe/kiri_zentai.dat", 6);
        LoadWipeTexture(&kiri->mMap->mWeather, &kiri->mKiri3Dat, "wipe/kiri3.dat", 6);
        kiri->mLoaded = TRUE;
    }
    camera = gMapMgr->mMainCamera;
    if (camera == NULL) {
        return;
    }
    Vec3 focus = GetCameraLookAt(camera);
    Vec3 view = GetCameraLookAtInMap(camera, kiri->mMap);
    level = kiri->mLevel;
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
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
        alpha = MUL_FIXED12_ROUNDED(fullAlpha, ratio);
        if (alpha > fullAlpha) {
            alpha = fullAlpha;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha > 0) {
        texels = GetVramTextureOffset(&kiri->mKiri3Dat);
        palette = GetVramPaletteOffset(&kiri->mKiri3Dat);
        reg_G3_POLYGON_ATTR = POLYGON_ALPHA(alpha) | (POLYGON_ID(2) | POLYGON_FACES(3));
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 4, 4) | TEXTURE_WRAP(3, 0));
        reg_G3_TEXPLTT_BASE = palette >> 4;
        x = ((view.x >> 9) % 128 << 12) + kiri->mTexOffsetX;
        y = ((view.z >> 9) % 128 << 12) + kiri->mTexOffsetY;
        reg_G3_BEGIN_VTXS = 1;
        rowBits = (u16) (y << 8 >> 16) << 16;
        texLeft = x << 8 >> 16;
        reg_G3_TEXCOORD = texLeft | rowBits;
        reg_G3_VTX_16 = PACK_HALFWORDS(-0x1000, 0x1000);
        reg_G3_VTX_16 = 0;
        texRight = (x + 0x100000) << 8 >> 16;
        reg_G3_TEXCOORD = texRight | rowBits;
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, 0x1000);
        bits = (u16) ((y + 0x100000) << 8 >> 16) << 16;
        reg_G3_TEXCOORD = texRight | bits;
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, -0x1000);
        reg_G3_TEXCOORD = texLeft | bits;
        reg_G3_VTX_XY = PACK_HALFWORDS(-0x1000, -0x1000);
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
            alpha = MUL_FIXED12_ROUNDED(fullAlpha, ratio);
            if (alpha > fullAlpha) {
                alpha = fullAlpha;
            } else if (alpha < 0) {
                alpha = 0;
            }
        }
        if (alpha > 0) {
            texels = GetVramTextureOffset(&kiri->mKiriZentaiDat);
            palette = GetVramPaletteOffset(&kiri->mKiriZentaiDat);
            reg_G3_POLYGON_ATTR = POLYGON_ALPHA(alpha) | (POLYGON_ID(1) | POLYGON_FACES(3));
            reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 4, 4));
            reg_G3_TEXPLTT_BASE = palette >> 4;
            quadX = -((view.x - focus.x) >> 9) << 5;
            quadZ = ((view.z - focus.z) >> 9) << 5;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), -(128 << 4));
            rowBits = PACK_HIGH_HALFWORD_S16(quadZ + 0x2000);
            leftX = PACK_LOW_HALFWORD_S16(quadX - 0x2000);
            reg_G3_VTX_16 = leftX | rowBits;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, -(128 << 4));
            bits = PACK_LOW_HALFWORD_S16(quadX);
            midCorner = bits | rowBits;
            reg_G3_VTX_XY = midCorner;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, 128 << 4);
            midRow = PACK_HIGH_HALFWORD_S16(quadZ);
            reg_G3_VTX_XY = bits | midRow;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), 128 << 4);
            leftCorner = leftX | midRow;
            reg_G3_VTX_XY = leftCorner;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, -(128 << 4));
            reg_G3_VTX_16 = midCorner;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), -(128 << 4));
            rightX = PACK_LOW_HALFWORD_S16(quadX + 0x2000);
            reg_G3_VTX_XY = rightX | rowBits;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), 128 << 4);
            rightCorner = rightX | midRow;
            reg_G3_VTX_XY = rightCorner;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, 128 << 4);
            reg_G3_VTX_XY = bits | midRow;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), 128 << 4);
            reg_G3_VTX_16 = leftCorner;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, 128 << 4);
            reg_G3_VTX_XY = bits | midRow;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, -(128 << 4));
            farRow = PACK_HIGH_HALFWORD_S16(quadZ - 0x2000);
            reg_G3_VTX_XY = bits | farRow;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), -(128 << 4));
            reg_G3_VTX_XY = leftX | farRow;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, 128 << 4);
            reg_G3_VTX_16 = bits | midRow;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), 128 << 4);
            reg_G3_VTX_XY = rightCorner;
            reg_G3_TEXCOORD = PACK_HALFWORDS(-(128 << 4), -(128 << 4));
            reg_G3_VTX_XY = rightX | farRow;
            reg_G3_TEXCOORD = PACK_HALFWORDS(128 << 4, -(128 << 4));
            reg_G3_VTX_XY = bits | farRow;
            reg_G3_END_VTXS = 0;
        }
    }
}

MapWeatherKiriBlack::MapWeatherKiriBlack(Map *map) : MapWeatherKiri(map, 0, 12, 0) {}

MapWeatherKiri3::MapWeatherKiri3(Map *map) : mMap(map) {
    mFadeLevel = 0;
    mFadeTargetLevel = 0;
    mTexOffsetX = 0;
    mTexOffsetY = 0;
    mLoaded = FALSE;
}

MapWeatherKiri3::~MapWeatherKiri3() {}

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

// Steps the fade toward its goal and loads the kiri3 texture the first time it is visible.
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
            kiri->mFadeLevel = start + MUL_FIXED12_ROUNDED(delta, ratio);
            if (kiri->mFadeLevel > 0x1000) {
                kiri->mFadeLevel = 0x1000;
            } else if (kiri->mFadeLevel < 0) {
                kiri->mFadeLevel = 0;
            }
        }
    }
    if (kiri->mFadeLevel > 0 && kiri->mLoaded == 0) {
        LoadWipeTexture(&kiri->mMap->mWeather, &kiri->mKiri3Dat, "wipe/kiri3.dat", 6);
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

// Draws a scrolling fog picture over the whole view, as strong as the fade level allows.
void DrawKiriQuad(Map *map, TextureVram *texture, u32 color, s32 level, s32 maxAlpha, s32 offsetX, s32 offsetY) {
    u32 texels;
    u32 palette;
    s32 alpha;
    s32 x;
    s32 y;
    u16 texLeft;
    u32 topBits;
    u16 texRight;
    u32 bottomBits;
    MapCamera *camera;

    if (level > 0) {
        camera = gMapMgr->mMainCamera;
        if (camera != NULL) {
            Vec3 view = GetCameraLookAtInMap(camera, map);
            reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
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
                alpha = MUL_FIXED12_ROUNDED(maxAlpha, level);
                if (alpha > maxAlpha) {
                    alpha = maxAlpha;
                } else if (alpha < 0) {
                    alpha = 0;
                }
            }
            if (alpha > 0) {
                texels = GetVramTextureOffset(texture);
                palette = GetVramPaletteOffset(texture);
                reg_G3_POLYGON_ATTR = POLYGON_ALPHA(alpha) | (POLYGON_ID(1) | POLYGON_FACES(3));
                reg_G3_TEXIMAGE_PARAM =
                    (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 4, 4) | TEXTURE_WRAP(3, 0));
                reg_G3_TEXPLTT_BASE = palette >> 4;
                // The scroll follows the camera, so the fog stays put on the map.
                x = ((view.x >> 9) % 128 << 12) + offsetX;
                y = ((view.z >> 9) % 128 << 12) + offsetY;
                reg_G3_BEGIN_VTXS = 1;
                topBits = (u16) (y << 8 >> 16) << 16;
                texLeft = x << 8 >> 16;
                reg_G3_TEXCOORD = texLeft | topBits;
                reg_G3_VTX_16 = PACK_HALFWORDS(-0x1000, 0x1000);
                reg_G3_VTX_16 = 0;
                texRight = (x + 0x100000) << 8 >> 16;
                reg_G3_TEXCOORD = texRight | topBits;
                reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, 0x1000);
                bottomBits = (u16) ((y + 0x100000) << 8 >> 16) << 16;
                reg_G3_TEXCOORD = texRight | bottomBits;
                reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, -0x1000);
                reg_G3_TEXCOORD = texLeft | bottomBits;
                reg_G3_VTX_XY = PACK_HALFWORDS(-0x1000, -0x1000);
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

MapWeatherPulseKiri::MapWeatherPulseKiri(Map *map) : mMap(map) {
    mFadeLevel = 0;
    mFadeTargetLevel = 0;
    mTexOffsetX = 0;
    mTexOffsetY = 0;
    mPulseAngle = 0;
    mPulsePauseTimer = 0;
    mLoaded = FALSE;
    mFastScroll = FALSE;
}

MapWeatherPulseKiri::~MapWeatherPulseKiri() {}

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

// The fast scroll does not run: mFastScroll is only ever set to FALSE.
void UpdateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri) {
    s32 start;

    if (kiri->mFadeLevel != kiri->mFadeTargetLevel) {
        kiri->mFadeFrames++;
        if (kiri->mFadeFrames >= kiri->mFadeFrameCount) {
            kiri->mFadeLevel = kiri->mFadeTargetLevel;
        } else {
            start = kiri->mFadeStartLevel;
            kiri->mFadeLevel = start + MUL_FIXED12_ROUNDED(kiri->mFadeTargetLevel - start,
                                                           (kiri->mFadeFrames << 12) / kiri->mFadeFrameCount);
            if (kiri->mFadeLevel > 0x1000) {
                kiri->mFadeLevel = 0x1000;
            } else if (kiri->mFadeLevel < 0) {
                kiri->mFadeLevel = 0;
            }
        }
    }
    if (kiri->mFadeLevel > 0) {
        if (kiri->mLoaded == 0) {
            LoadWipeTexture(&kiri->mMap->mWeather, &kiri->mKiri3Dat, "wipe/kiri3.dat", 6);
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

// Advances the pulsing fog each frame: its pulse, with a rest after each full one, and its scroll.
void AnimateMapWeatherPulseKiri(MapWeatherPulseKiri *kiri) {
    s32 angle;
    s32 speedX;
    s32 speedY;
    s32 extra;

    // While the fog fades in or out the pulse runs at double speed and does not rest.
    if (kiri->mFadeLevel != kiri->mFadeTargetLevel) {
        angle = (s32) gPulseAnglePerFrame;
        angle = (s32) (kiri->mPulseAngle + angle);
        if (angle > 0xffff) {
            kiri->mPulseAngle = 0;
        } else {
            kiri->mPulseAngle = angle;
        }
        kiri->mPulsePauseTimer = 0;
    }
    if (kiri->mPulsePauseTimer != 0) {
        if (kiri->mFadeLevel == 0x1000) {
            kiri->mPulsePauseTimer--;
        }
    } else {
        angle = (s32) gPulseAnglePerFrame;
        angle = (s32) (kiri->mPulseAngle + angle);
        if (angle > 0xffff) {
            kiri->mPulseAngle = 0;
            kiri->mPulsePauseTimer = gPulsePauseFrameCount;
        } else {
            kiri->mPulseAngle = angle;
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

// Draws the pulsing fog and a white tint over it, both fading and swelling with the pulse.
void DrawMapWeatherPulseKiri(MapWeatherPulseKiri *kiri) {
    s32 swing;
    s32 alpha;
    s32 tintMax;
    s32 tintAlpha;

    if (kiri->mLoaded != 0 && kiri->mFadeLevel > 0) {
        swing = (0x1000 - COS_OF_ANGLE(kiri->mPulseAngle)) >> 1;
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
            tintAlpha = MUL_FIXED12_ROUNDED(tintMax, kiri->mFadeLevel);
            if (tintAlpha > tintMax) {
                tintAlpha = tintMax;
            } else if (tintAlpha < 0) {
                tintAlpha = 0;
            }
        }
        if (tintAlpha > 0) {
            reg_G3_COLOR = COLOR15_WHITE;
            reg_G3_POLYGON_ATTR = POLYGON_ALPHA(tintAlpha) | (POLYGON_ID(2) | POLYGON_FACES(3));
            reg_G3_TEXIMAGE_PARAM = TEXTURE_COLOR0_TRANSPARENT;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = PACK_HALFWORDS(-0x1000, 0x1000);
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, 0x1000);
            reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, -0x1000);
            reg_G3_VTX_XY = PACK_HALFWORDS(-0x1000, -0x1000);
            reg_G3_END_VTXS = 0;
        }
    }
}

MapWeatherSmoke::MapWeatherSmoke(Map *map) : mMap(map) {
    mFadeLevel = 0;
    mFadeTargetLevel = 0;
    mProximityLevel = 0x1000;
    mTexOffsetX = 0;
    mTexOffsetY = 0;
    mPulseAngle = 0;
    mPulsePauseTimer = 0;
    mLoaded = FALSE;
    mColor = COLOR15_WHITE;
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

MapWeatherSmoke::~MapWeatherSmoke() {}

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
            mFadeLevel = start + MUL_FIXED12_ROUNDED(mFadeTargetLevel - start, (mFadeFrames << 12) / mFadeFrameCount);
            if (mFadeLevel > 0x1000) {
                mFadeLevel = 0x1000;
            } else if (mFadeLevel < 0) {
                mFadeLevel = 0;
            }
        }
    }
    if (mFadeLevel > 0 && mLoaded == 0) {
        LoadWipeTexture(&mMap->mWeather, &mKiri3Dat, "wipe/kiri3.dat", 6);
        mLoaded = TRUE;
    }
}

// Advances the pulse and the scroll of the smoke each frame.
void MapWeatherSmoke::Animate() {
    s32 angle;

    if (mFadeLevel != mFadeTargetLevel) {
        angle = (s32) gPulseAnglePerFrame;
        angle = (s32) (mPulseAngle + angle);
        if (angle > 0xffff) {
            mPulseAngle = 0;
        } else {
            mPulseAngle = angle;
        }
        mPulsePauseTimer = 0;
    }
    if (mPulsePauseTimer != 0) {
        if (mFadeLevel == 0x1000) {
            mPulsePauseTimer--;
        }
    } else {
        angle = (s32) gPulseAnglePerFrame;
        angle = (s32) (mPulseAngle + angle);
        if (angle > 0xffff) {
            mPulseAngle = 0;
            mPulsePauseTimer = gPulsePauseFrameCount;
        } else {
            mPulseAngle = angle;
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

// Draws the smoke and its tint, pulsing if set to, and weaker the lower the proximity level is.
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
    cosine = COS_OF_ANGLE(mPulseAngle);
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
            tintAlpha = MUL_FIXED12_ROUNDED(fullTintAlpha, mFadeLevel);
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
            reg_G3_POLYGON_ATTR = POLYGON_ALPHA(tintAlpha) | (POLYGON_ID(2) | POLYGON_FACES(3));
            reg_G3_TEXIMAGE_PARAM = TEXTURE_COLOR0_TRANSPARENT;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_VTX_16 = PACK_HALFWORDS(-0x1000, 0x1000);
            reg_G3_VTX_16 = 0;
            reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, 0x1000);
            reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, -0x1000);
            reg_G3_VTX_XY = PACK_HALFWORDS(-0x1000, -0x1000);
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
    MapCamera *camera;
    s32 level;
    s32 distance;
    s32 delta;

    if (mHasPosition != 0) {
        camera = gMapMgr->mMainCamera;
        if (camera != NULL) {
            const Vec3 &view = GetCameraLookAtInMap(camera, mMap);
            fromSmoke = view;
            SubtractVecCopy(&fromSmoke, mPosition);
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

// The streaks start at random places and come in three speeds, the first ones fastest.
MapWeatherKaze::MapWeatherKaze(Map *map) : mMap(map), mRandom(7) {
    s32 i;

    mState = MAP_WEATHER_FADE_OFF;
    mBackScrollX = 0;
    mFadeFrames = 0;
    mFadeFrameCount = 0;
    mStrength = 30;
    mLoaded = FALSE;
    mAngle = 0;
    mSin = gSinCosTable[0];
    mCos = gSinCosTable[1];
    for (i = 0; i < KAZE_STREAK_COUNT; i++) {
        mStreaks[i].mX = RandomSigned(&mRandom, 0x1680);
        mStreaks[i].mY = RandomSigned(&mRandom, 0xc00);
        mStreaks[i].mTravel = RandomBelow(&mRandom, 0x78) << 12;
        if (i < 3) {
            mStreaks[i].mTravelPerFrame = 0x1000;
        } else if (i < 6) {
            mStreaks[i].mTravelPerFrame = 0xaaa;
        } else {
            mStreaks[i].mTravelPerFrame = 0x800;
        }
    }
}

MapWeatherKaze::~MapWeatherKaze() {}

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
        LoadWipeTexture(&kaze->mMap->mWeather, &kaze->mKaze4Dat, "wipe/kaze4.dat", 6);
        LoadWipeTexture(&kaze->mMap->mWeather, &kaze->mKazeBgDat, "wipe/kaze_bg.dat", 6);
        kaze->mLoaded = TRUE;
    }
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
        kaze->mBackScrollX = kaze->mBackScrollX + 0x3000;
        if (kaze->mBackScrollX > WIPE_SCROLL_WRAP) {
            kaze->mBackScrollX = kaze->mBackScrollX - WIPE_SCROLL_WRAP;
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
    MapCamera *camera;
    Vec3 view;
    Vec3 view2;
    u32 texels;
    u32 palette;
    s16 left;
    s32 top;
    u16 leftBits;
    u32 topBits;
    u16 rightBits;
    u32 bottomBits;
    u16 texLeft;
    u16 texRight;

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
        alpha = MUL_FIXED12_ROUNDED(alpha, ratio);
        if (alpha > 0x1000) {
            alpha = 0x1000;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    camera = gMapMgr->mMainCamera;
    if (camera == NULL) {
        return;
    }
    view = GetCameraLookAtInMap(camera, kaze->mMap);
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
    reg_G3_COLOR = COLOR15_WHITE;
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
        streakAlpha = MUL_FIXED12_ROUNDED(alpha, 30);
        if (streakAlpha > 30) {
            streakAlpha = 30;
        } else if (streakAlpha < 0) {
            streakAlpha = 0;
        }
    }
    if (streakAlpha > 0) {
        reg_G3_POLYGON_ATTR = POLYGON_ALPHA(streakAlpha) | (POLYGON_ID(1) | POLYGON_FACES(2));
        texels = GetVramTextureOffset(&kaze->mKaze4Dat);
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 3, 2) | TEXTURE_WRAP(3, 0));
        palette = GetVramPaletteOffset(&kaze->mKaze4Dat);
        reg_G3_TEXPLTT_BASE = palette >> 4;
        reg_G3_BEGIN_VTXS = 1;
        for (i = 0; i < KAZE_STREAK_COUNT; i++) {
            left = kaze->mStreaks[i].mX - 0x3c00 + ((kaze->mStreaks[i].mTravel >> 12) << 8);
            top = kaze->mStreaks[i].mY;
            reg_G3_TEXCOORD = PACK_HALFWORDS(0, 16 << 4);
            topBits = (u16) top << 16;
            leftBits = left;
            reg_G3_VTX_16 = leftBits | topBits;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = PACK_HALFWORDS(64 << 4, 16 << 4);
            rightBits = PACK_LOW_HALFWORD_S16(left + 0x800);
            reg_G3_VTX_XY = rightBits | topBits;
            reg_G3_TEXCOORD = PACK_HALFWORDS(64 << 4, 0);
            bottomBits = PACK_HIGH_HALFWORD_S16(top + 0x200);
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
        alpha = MUL_FIXED12_ROUNDED(alpha, 16);
        if (alpha > 16) {
            alpha = 16;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    view2 = GetCameraLookAtInMap(camera, kaze->mMap);
    reg_G3_POLYGON_ATTR = POLYGON_ALPHA(alpha) | (POLYGON_ID(2) | POLYGON_FACES(2));
    texels = GetVramTextureOffset(&kaze->mKazeBgDat);
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 4, 4) | TEXTURE_WRAP(3, 0));
    palette = GetVramPaletteOffset(&kaze->mKazeBgDat);
    reg_G3_TEXPLTT_BASE = palette >> 4;
    scroll = WIPE_SCROLL_WRAP - kaze->mBackScrollX;
    reg_G3_BEGIN_VTXS = 1;
    texLeft = scroll << 8 >> 16;
    reg_G3_TEXCOORD = texLeft;
    reg_G3_VTX_16 = PACK_HALFWORDS(-0x2000, 0x1800);
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = texLeft | PACK_HIGH_HALFWORD_S16(384 << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS(-0x2000, -0x1800);
    texRight = (scroll + 0x200000) << 8 >> 16;
    reg_G3_TEXCOORD = texRight | PACK_HIGH_HALFWORD_S16(384 << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS(0x2000, -0x1800);
    reg_G3_TEXCOORD = texRight;
    reg_G3_VTX_XY = PACK_HALFWORDS(0x2000, 0x1800);
    reg_G3_END_VTXS = 0;
}

MapWeatherSandstorm::MapWeatherSandstorm(Map *map) : mMap(map), mRandom(7) {
    mState = MAP_WEATHER_FADE_OFF;
    mScroll = 0;
    mFadeFrames = 0;
    mFadeFrameCount = 0;
    mStrength = 30;
    mLoaded = FALSE;
    mAngle = 0;
    mSin = gSinCosTable[0];
    mCos = gSinCosTable[1];
    mScrollScale = 0x1000;
}

MapWeatherSandstorm::~MapWeatherSandstorm() {}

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
        LoadWipeTexture(&layer->mMap->mWeather, &layer->mSandstormDat, "wipe/sandstorm.dat", 6);
    }
}

void AnimateMapWeatherSandstorm(MapWeatherSandstorm *sandstorm) {
    if (sandstorm->mState != MAP_WEATHER_FADE_OFF) {
        sandstorm->mScroll = sandstorm->mScroll + MUL_FIXED12_ROUNDED(sandstorm->mScrollScale, 0x3000);
        if (sandstorm->mScroll > WIPE_SCROLL_WRAP) {
            sandstorm->mScroll = sandstorm->mScroll - WIPE_SCROLL_WRAP;
        }
    }
}

// Draws the sandstorm as one scrolling, slanted sheet, faded by its state and strength.
void DrawMapWeatherSandstorm(MapWeatherSandstorm *sandstorm) {
    s32 alpha;
    s32 ratio;
    MapCamera *camera;
    Vec3 view;
    Vec3 view2;
    u32 texels;
    u32 palette;
    s32 scroll;
    u16 texLeft;
    u16 texRight;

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
    // Strength below full thins it further.
    if (sandstorm->mStrength < 1) {
        alpha = 0;
    } else if (sandstorm->mStrength < 31) {
        ratio = (sandstorm->mStrength << 12) / 30;
        alpha = MUL_FIXED12_ROUNDED(alpha, ratio);
        if (alpha > 0x1000) {
            alpha = 0x1000;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    camera = gMapMgr->mMainCamera;
    if (camera == NULL) {
        return;
    }
    view = GetCameraLookAtInMap(camera, sandstorm->mMap);
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
    reg_G3_COLOR = COLOR15_WHITE;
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
        alpha = MUL_FIXED12_ROUNDED(alpha, 16);
        if (alpha > 16) {
            alpha = 16;
        } else if (alpha < 0) {
            alpha = 0;
        }
    }
    if (alpha <= 0) {
        return;
    }
    view2 = GetCameraLookAtInMap(camera, sandstorm->mMap);
    reg_G3_POLYGON_ATTR = POLYGON_ALPHA(alpha) | (POLYGON_ID(2) | POLYGON_FACES(2));
    texels = GetVramTextureOffset(&sandstorm->mSandstormDat);
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 4, 4) | TEXTURE_WRAP(3, 0));
    palette = GetVramPaletteOffset(&sandstorm->mSandstormDat);
    reg_G3_TEXPLTT_BASE = palette >> 4;
    scroll = WIPE_SCROLL_WRAP - sandstorm->mScroll;
    reg_G3_BEGIN_VTXS = 1;
    texLeft = scroll << 8 >> 16;
    reg_G3_TEXCOORD = texLeft;
    reg_G3_VTX_16 = PACK_HALFWORDS(-0x2000, 0x1800);
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = texLeft | PACK_HIGH_HALFWORD_S16(384 << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS(-0x2000, -0x1800);
    texRight = (scroll + 0x200000) << 8 >> 16;
    reg_G3_TEXCOORD = texRight | PACK_HIGH_HALFWORD_S16(384 << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS(0x2000, -0x1800);
    reg_G3_TEXCOORD = texRight;
    reg_G3_VTX_XY = PACK_HALFWORDS(0x2000, 0x1800);
    reg_G3_END_VTXS = 0;
}

MapWeatherWCircle::MapWeatherWCircle(Map *map) : mMap(map) {
    mRunning = FALSE;
    mFadeToBlack = FALSE;
    mLoaded = FALSE;
    mCenter.x = 0x80;
    mCenter.y = 0x60;
}

MapWeatherWCircle::~MapWeatherWCircle() {}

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
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
    reg_G3_COLOR = color;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
}

// Draws the circle transition: wipe to white, hold, fade back, then a brief slight darkening.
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
            LoadWipeTexture(&circle->mMap->mWeather, &circle->mWCircleDat, "wipe/w_circle.dat", 6);
        }
        // The circle is four mirrored quarters that change size each frame.
        level = 0x1000 - circle->mFrames * 0x88;
        SetupWCircleDraw(circle, 0x7fff);
        texels = GetVramTextureOffset(&circle->mWCircleDat);
        palette = GetVramPaletteOffset(&circle->mWCircleDat);
        reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(2, 31, 2);
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 2, 2));
        reg_G3_TEXPLTT_BASE = palette >> 4;
        CircleCenter center = circle->mCenter;
        x = (center.x - 0x80) << 13 >> 8;
        y = -(center.y - 0x60) << 13 >> 8;
        reg_G3_BEGIN_VTXS = 1;
        texEdge = level * 0x300 >> 8;
        WriteTexCoord(texEdge, texEdge);
        WriteVertex(x - 0x2d00, x + 0x2d00, 0);
        WriteTexCoord(texEdge, 0);
        WriteVertexXY(x - 0x2d00, y);
        WriteTexCoord(0, 0);
        WriteVertexXY(x, y);
        WriteTexCoord(0, texEdge);
        WriteVertexXY(x, y + 0x2d00);
        WriteTexCoord(texEdge, 0);
        WriteVertex(x - 0x2d00, y, 0);
        WriteTexCoord(texEdge, texEdge);
        WriteVertexXY(x - 0x2d00, y - 0x2d00);
        WriteTexCoord(0, texEdge);
        WriteVertexXY(x, y - 0x2d00);
        WriteTexCoord(0, 0);
        WriteVertexXY(x, y);
        WriteTexCoord(0, texEdge);
        WriteVertex(x, y + 0x2d00, 0);
        WriteTexCoord(0, 0);
        WriteVertexXY(x, y);
        WriteTexCoord(texEdge, 0);
        WriteVertexXY(x + 0x2d00, y);
        WriteTexCoord(texEdge, texEdge);
        WriteVertexXY(x + 0x2d00, y + 0x2d00);
        WriteTexCoord(0, 0);
        WriteVertex(x, y, 0);
        WriteTexCoord(0, texEdge);
        WriteVertexXY(x, y - 0x2d00);
        WriteTexCoord(texEdge, texEdge);
        WriteVertexXY(x + 0x2d00, y - 0x2d00);
        WriteTexCoord(texEdge, 0);
        WriteVertexXY(x + 0x2d00, y);
        reg_G3_END_VTXS = 0;
        return;
    }
    // After the circle, a full-screen plane carries the white and black fades.
    if (frame < WCIRCLE_WHITE_FADE_FRAME) {
        level = 31;
        color = COLOR15_WHITE;
    } else if (frame < WCIRCLE_WHITE_END_FRAME) {
        level = (0x1000 - ((s32) ((frame - WCIRCLE_WHITE_FADE_FRAME) << 12) / 30)) * 31 >> 12;
        color = COLOR15_WHITE;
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
        reg_G3_POLYGON_ATTR = POLYGON_ALPHA(level) | (POLYGON_ID(2) | POLYGON_FACES(3));
        reg_G3_TEXIMAGE_PARAM = TEXTURE_COLOR0_TRANSPARENT;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = PACK_HALFWORDS(-0x1000, 0x1000);
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, 0x1000);
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, -0x1000);
        reg_G3_VTX_XY = PACK_HALFWORDS(-0x1000, -0x1000);
        reg_G3_END_VTXS = 0;
    }
}

void StartMapWeatherWCircle(MapWeatherWCircle *circle) {
    circle->mRunning = TRUE;
    circle->mFrames = 0;
}

BOOL IsMapWeatherWCircleWhite(MapWeatherWCircle *circle) {
    if (circle->mRunning != 0) {
        if (circle->mFrames >= WCIRCLE_WHITE_FRAME && circle->mFrames <= WCIRCLE_WHITE_FADE_FRAME) {
            return TRUE;
        }
    }
    return FALSE;
}

MapWeatherKiriZentai::MapWeatherKiriZentai(Map *map) : mMap(map) {
    mVisible = FALSE;
    mLoaded = FALSE;
    mCornerTexOffset = KIRI_ZENTAI_REST_CORNER;
    mZoomTimer = 0;
}

MapWeatherKiriZentai::~MapWeatherKiriZentai() {}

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

// Draws the fog that covers everything, shifted against the camera.
void DrawMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    MapCamera *camera;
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
        LoadWipeTexture(&kiri->mMap->mWeather, &kiri->mKiriZentaiDat, "wipe/kiri_zentai.dat", 6);
        kiri->mLoaded = TRUE;
    }
    camera = gMapMgr->mMainCamera;
    if (camera == NULL) {
        return;
    }
    Vec3 focus = GetCameraLookAt(camera);
    Vec3 view = GetCameraLookAtInMap(camera, kiri->mMap);
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
    reg_G3_COLOR = 0;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    texels = GetVramTextureOffset(&kiri->mKiriZentaiDat);
    palette = GetVramPaletteOffset(&kiri->mKiriZentaiDat);
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(1, 30, 3);
    reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 4, 4));
    reg_G3_TEXPLTT_BASE = palette >> 4;
    cornerTex = kiri->mCornerTexOffset + 0x80000;
    x = -((view.x - focus.x) >> 9) << 5;
    z = ((view.z - focus.z) >> 9) << 5;
    // Four squares meet in the middle, each a mirror image of the next.
    reg_G3_BEGIN_VTXS = 1;
    texEdge = -cornerTex >> 8;
    WriteTexCoord(texEdge, texEdge);
    WriteVertex(x - 0x2000, z + 0x2000, 0);
    WriteTexCoord(0x800, texEdge);
    WriteVertexXY(x, z + 0x2000);
    WriteTexCoord(0x800, 0x800);
    WriteVertexXY(x, z);
    WriteTexCoord(texEdge, 0x800);
    WriteVertexXY(x - 0x2000, z);
    WriteTexCoord(0x800, texEdge);
    WriteVertex(x, z + 0x2000, 0);
    WriteTexCoord(texEdge, texEdge);
    WriteVertexXY(x + 0x2000, z + 0x2000);
    WriteTexCoord(texEdge, 0x800);
    WriteVertexXY(x + 0x2000, z);
    WriteTexCoord(0x800, 0x800);
    WriteVertexXY(x, z);
    WriteTexCoord(texEdge, 0x800);
    WriteVertex(x - 0x2000, z, 0);
    WriteTexCoord(0x800, 0x800);
    WriteVertexXY(x, z);
    WriteTexCoord(0x800, texEdge);
    WriteVertexXY(x, z - 0x2000);
    WriteTexCoord(texEdge, texEdge);
    WriteVertexXY(x - 0x2000, z - 0x2000);
    WriteTexCoord(0x800, 0x800);
    WriteVertex(x, z, 0);
    WriteTexCoord(texEdge, 0x800);
    WriteVertexXY(x + 0x2000, z);
    WriteTexCoord(texEdge, texEdge);
    WriteVertexXY(x + 0x2000, z - 0x2000);
    WriteTexCoord(0x800, texEdge);
    WriteVertexXY(x, z - 0x2000);
    reg_G3_END_VTXS = 0;
}

inline MapWeatherLayers::MapWeatherLayers(Map *map)
    : mUpdateDisabled(FALSE), mLayersHidden(FALSE), mKiri3On(FALSE), mKiriWhiteOn(FALSE), mKiriBlackOn(FALSE),
      mPulseKiriOn(FALSE), mKazeOn(FALSE), mUnk_0047(0), mMap(map), mKomorebi(map), mKiri3(map),
      mKiriWhite(map, 0x7fff, -1, -1), mKiriBlack(map), mPulseKiri(map), mKaze(map), mSandstorm(map) {}

inline MapWeatherLayers::~MapWeatherLayers() {}

void ShowMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    kiri->mVisible = TRUE;
}

void HideMapWeatherKiriZentai(MapWeatherKiriZentai *kiri) {
    kiri->mVisible = FALSE;
}

void StartMapWeatherKiriZentaiZoom(MapWeatherKiriZentai *kiri) {
    kiri->mZoomTimer = KIRI_ZENTAI_ZOOM_FRAME_COUNT;
}

MapWeatherNoise::MapWeatherNoise(Map *map) : mMap(map) {
    mRandom.mSeed = 7;
    mRandom.mValue = 7;
    mVisible = FALSE;
    mLoaded = FALSE;
    mTexOffsetX = 0;
    mTexOffsetY = 0;
    mJitterTimer = 0;
}

MapWeatherNoise::~MapWeatherNoise() {}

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

// Draws the noise picture over the whole view, loading it the first time.
void DrawMapWeatherNoise(MapWeatherNoise *layer) {
    u32 texels;
    u32 palette;
    s32 x;
    s32 y;
    u16 texLeft;
    u32 topBits;
    u16 texRight;
    u32 bottomBits;

    if (layer->mVisible != 0) {
        if (layer->mLoaded == 0) {
            LoadWipeTexture(&layer->mMap->mWeather, &layer->mNoiseDat, "wipe/noise.dat", 6);
            layer->mLoaded = TRUE;
        }
        reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
        reg_G3_COLOR = COLOR15_WHITE;
        reg_G3_MTX_MODE = 0;
        G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        texels = GetVramTextureOffset(&layer->mNoiseDat);
        palette = GetVramPaletteOffset(&layer->mNoiseDat);
        reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(1, 30, 3);
        reg_G3_TEXIMAGE_PARAM = (texels >> 3) | (TEXCOORD_SOURCE_MODEL | TEXTURE_SHAPE(6, 2, 2) | TEXTURE_WRAP(3, 0));
        reg_G3_TEXPLTT_BASE = palette >> 4;
        reg_G3_BEGIN_VTXS = 1;
        x = layer->mTexOffsetX;
        y = layer->mTexOffsetY;
        topBits = (u16) (y << 20 >> 16) << 16;
        texLeft = x << 20 >> 16;
        reg_G3_TEXCOORD = texLeft | topBits;
        reg_G3_VTX_16 = PACK_HALFWORDS(-0x1000, 0x1000);
        reg_G3_VTX_16 = 0;
        texRight = (x + 0x100) << 20 >> 16;
        reg_G3_TEXCOORD = texRight | topBits;
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, 0x1000);
        bottomBits = (u16) ((y + 0x100) << 20 >> 16) << 16;
        reg_G3_TEXCOORD = texRight | bottomBits;
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, -0x1000);
        reg_G3_TEXCOORD = texLeft | bottomBits;
        reg_G3_VTX_XY = PACK_HALFWORDS(-0x1000, -0x1000);
        reg_G3_END_VTXS = 0;
    }
}

void StopMapWeatherNoise(MapWeatherNoise *noise) {
    noise->mVisible = FALSE;
}

MapWeatherSet::MapWeatherSet(Map *map)
    : MapWeatherLayers(map), mWhiteSmoke(map, 0x7fff), mDarkGraySmoke(map, 0x14a5), mMagentaSmoke(map, 0x7c1f),
      mGraySmoke(map, 0x5294), mWCircle(map), mNoise(map), mKiriZentai(map) {
    mFileCount = 0;
}

MapWeatherSet::~MapWeatherSet() {
    s32 i;

    for (i = 0; i < mFileCount; i++) {
        FreeBlock(mFiles[i].mData);
    }
    mFileCount = 0;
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
