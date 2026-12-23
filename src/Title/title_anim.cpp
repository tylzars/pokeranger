#include "Title/title_anim.h"
#include "File/compressible_file.h"
#include "File/file_system.h"
#include "texture_and_clear_image_loading.h"
#include "Mode/sound_mgr_and_game.h"
#include "Runtime/memory_clear.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "absolute_value_of_integer.h"
#include "Trial/trial.h"
#include "highest_bit.h"
#include "Math/min_max.h"
#include "Sound/stream_sound.h"

// Two white colours and the 16x8 alpha ramp of the shine.
static const u16 gShinePalette[2] = {COLOR15_WHITE, COLOR15_WHITE};
static const u8 gShineTexels[128] = {
    0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10,
    0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40,
    0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81,
    0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9,
    0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9,
    0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08,
    0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1,
};

// The intro now alive; billboards take their VRAM offsets from it.
static TitleIntro *gTitleIntro;

inline TitleIntro::TitleIntro() : mNextTexOffset(0), mNextPlttOffset(0) {
    gTitleIntro = this;
    mPokemonD.Load(TITLE_TEX_FORMAT_1, "/title/pokemonD_t.dat", 0x80, 0x80, "/title/pokemonD_p.dat", 0x40);
    mStarC.Load(TITLE_TEX_FORMAT_1, "/title/starC_t.dat", 0x20, 0x20, "/title/starC_p.dat", 0x40);
}

inline TitleIntro::~TitleIntro() {
    gTitleIntro = NULL;
}

inline Back::Back() {
    mRangerLogo.Load(TITLE_TEX_FORMAT_1, "/title/ranger_logo_final_t.dat", 0xc4, 0x66, "/title/ranger_logo_final_p.dat",
                     0x200);
    mRangerLogoBack.Load(TITLE_TEX_FORMAT_1, "/title/ranger_logo_final_back_t.dat", 0xb5, 0x73,
                         "/title/ranger_logo_final_back_p.dat", 0x200);
    mTitleMainBack.Load(TITLE_TEX_FORMAT_1, "/title/title_main_back_t.dat", 0x82, 0x5a, "/title/title_main_back_p.dat",
                        0x40);
    mTitleMainStar.Load(TITLE_TEX_FORMAT_6, "/title/title_main_star_t.dat", 0xfd, 0x32, "/title/title_main_star_p.dat",
                        0x40);
    mShine.Upload(TITLE_TEX_FORMAT_6, gShineTexels, 0x10, 8, gShinePalette, 0x10);
    mCopyright.Load(TITLE_TEX_FORMAT_3, "/title/copyright_t.dat", 0x100, 0x20, "/title/copyright_p.dat", 0x20);
}

inline Land::Land() {
    mPokemonA.Load(TITLE_TEX_FORMAT_4, "/title/pokemonA_t.dat", 0x100, 0xc0, "/title/pokemonA_p.dat", 0x200);
    mCloudA.Load(TITLE_TEX_FORMAT_1, "/title/cloudA_t.dat", 0x6c, 0x2f, "/title/cloudA_p.dat", 0x40);
    mCloudB.Load(TITLE_TEX_FORMAT_1, "/title/cloudB_t.dat", 0x6c, 0x2f, "/title/cloudB_p.dat", 0x40);
    mCloudC.Load(TITLE_TEX_FORMAT_1, "/title/cloudC_t.dat", 0x6c, 0x2f, "/title/cloudC_p.dat", 0x40);
    mStarA.Load(TITLE_TEX_FORMAT_1, "/title/starA_t.dat", 0x12, 0x17, "/title/starA_p.dat", 0x40);
    mStarB.Load(TITLE_TEX_FORMAT_1, "/title/starB_t.dat", 6, 7, "/title/starB_p.dat", 0x40);
    mOnidrill1.Load(TITLE_TEX_FORMAT_1, "/title/onidrill1_t.dat", 0x24, 0xb4, "/title/onidrill1_p.dat", 0x40);
}

inline Sea::Sea() {
    mPokemonB.Load(TITLE_TEX_FORMAT_4, "/title/pokemonB_t.dat", 256, 192, "/title/pokemonB_p.dat", 512);
    mLight.Load(TITLE_TEX_FORMAT_6, "/title/light_t.dat", 128, 150, "/title/light_p.dat", 64);
    mBubble.Load(TITLE_TEX_FORMAT_1, "/title/bubble_t.dat", 32, 32, "/title/bubble_p.dat", 64);
    mFish.Load(TITLE_TEX_FORMAT_1, "/title/fish_t.dat", 32, 16, "/title/fish_p.dat", 64);
    mLovecass.Load(TITLE_TEX_FORMAT_1, "/title/lovecass_t.dat", 16, 16, "/title/lovecass_p.dat", 64);
    mMantain.Load(TITLE_TEX_FORMAT_1, "/title/mantain_t.dat", 32, 16, "/title/mantain_p.dat", 64);
}

inline Forest::Forest() {
    mPokemonC.Load(TITLE_TEX_FORMAT_4, "/title/pokemonC_t.dat", 256, 192, "/title/pokemonC_p.dat", 512);
    mSunLight.Load(TITLE_TEX_FORMAT_6, "/title/sun_light_t.dat", 217, 160, "/title/sun_light_p.dat", 64);
    mTreeA00.Load(TITLE_TEX_FORMAT_3, "/title/treeA_00_t.dat", 100, 116, "/title/treeA_00_p.dat", 32);
    mTreeA01.Load(TITLE_TEX_FORMAT_3, "/title/treeA_01_t.dat", 108, 141, "/title/treeA_01_p.dat", 32);
    mTreeB00.Load(TITLE_TEX_FORMAT_3, "/title/treeB_00_t.dat", 256, 118, "/title/treeB_00_p.dat", 32);
    mTreeC00.Load(TITLE_TEX_FORMAT_3, "/title/treeC_00_t.dat", 57, 110, "/title/treeC_00_p.dat", 32);
    mTreeC01.Load(TITLE_TEX_FORMAT_3, "/title/treeC_01_t.dat", 72, 119, "/title/treeC_01_p.dat", 32);
    mTreeD00.Load(TITLE_TEX_FORMAT_3, "/title/treeD_00_t.dat", 155, 78, "/title/treeD_00_p.dat", 32);
    mTreeE00.Load(TITLE_TEX_FORMAT_3, "/title/treeE_00_t.dat", 55, 31, "/title/treeE_00_p.dat", 32);
    mTreeE01.Load(TITLE_TEX_FORMAT_3, "/title/treeE_01_t.dat", 45, 36, "/title/treeE_01_p.dat", 32);
    mTreeE02.Load(TITLE_TEX_FORMAT_3, "/title/treeE_02_t.dat", 80, 50, "/title/treeE_02_p.dat", 32);
    mTreeE03.Load(TITLE_TEX_FORMAT_3, "/title/treeE_03_t.dat", 74, 44, "/title/treeE_03_p.dat", 32);
    mLeaf00.Load(TITLE_TEX_FORMAT_3, "/title/leaf_00_t.dat", 25, 22, "/title/leaf_00_p.dat", 32);
    mOnidrill2.Load(TITLE_TEX_FORMAT_1, "/title/onidrill2_t.dat", 32, 32, "/title/onidrill2_p.dat", 64);
    mManky.Load(TITLE_TEX_FORMAT_1, "/title/manky_t.dat", 35, 189, "/title/manky_p.dat", 64);
}

#pragma thumb on

// Cosine and sine of an angle of 0x10000 per turn.
s16 TitleCos(s32 angle) {
    return COS_OF_ANGLE(angle & 0xffff);
}

s16 TitleSin(s32 angle) {
    return SIN_OF_ANGLE(angle & 0xffff);
}

// Copies texels and an optional palette in memory to the next free texture and palette VRAM.
TitleBillboard *TitleBillboard::Upload(TitleTexFormat format, const void *texels, s32 width, s32 height,
                                       const void *palette, s32 paletteSize) {
    u32 texSize;
    mFormat = format;
    mWidth = width;
    mHeight = height;
    mTexOffset = gTitleIntro->mNextTexOffset;
    mPlttOffset = palette != NULL ? gTitleIntro->mNextPlttOffset : -1;
    VBlankIntrWait();
    u32 halfBits[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    texSize = (halfBits[format] * (height * (2 << GetHighestBit(width - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(texels, gTitleIntro->mNextTexOffset, texSize);
    GX_EndLoadTex();
    if (palette != NULL) {
        GX_BeginLoadTexPltt();
        LoadTexPltt(palette, gTitleIntro->mNextPlttOffset, paletteSize);
        EndLoadTexPltt();
        gTitleIntro->mNextPlttOffset += paletteSize;
    }
    gTitleIntro->mNextTexOffset += texSize;
    return this;
}

// Reads a texture and an optional palette file into the next free texture and palette VRAM.
TitleBillboard *TitleBillboard::Load(TitleTexFormat format, const char *texPath, s32 width, s32 height,
                                     const char *plttPath, s32 plttSize) {
    CompressibleFile texFile;
    CompressibleFile plttFile;
    void *texels;
    void *palette;
    u32 texSize;
    mFormat = format;
    mWidth = width;
    mHeight = height;
    mTexOffset = gTitleIntro->mNextTexOffset;
    mPlttOffset = plttPath != NULL ? gTitleIntro->mNextPlttOffset : -1;
    VBlankIntrWait();
    u32 halfBits[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    texSize = (halfBits[format] * (height * (2 << GetHighestBit(width - 1)))) >> 2;
    InitAndOpenFile(&texFile, texPath);
    texels = AllocBlock(((GetFileDataSize(&texFile) >> 2) + 1) << 2);
    ReadFileData(&texFile, texels, 0);
    DC_FlushRange(texels, GetFileDataSize(&texFile));
    GX_BeginLoadTex();
    GX_LoadTex(texels, gTitleIntro->mNextTexOffset, texSize);
    GX_EndLoadTex();
    if (plttPath != NULL) {
        InitAndOpenFile(&plttFile, plttPath);
        palette = AllocBlock(((GetFileDataSize(&plttFile) >> 2) + 1) << 2);
        ReadFileData(&plttFile, palette, 0);
        DC_FlushRange(palette, GetFileDataSize(&plttFile));
        GX_BeginLoadTexPltt();
        LoadTexPltt(palette, gTitleIntro->mNextPlttOffset, plttSize);
        EndLoadTexPltt();
        gTitleIntro->mNextPlttOffset += plttSize;
        FreeBlock(palette);
        if (IsFileOpen(&plttFile) != FALSE) {
            FS_CloseFile(&plttFile);
        }
    }
    gTitleIntro->mNextTexOffset += texSize;
    FreeBlock(texels);
    if (IsFileOpen(&texFile) != FALSE) {
        FS_CloseFile(&texFile);
    }
    return this;
}

static s32 gIntroScaleMax = 0x8ca0;
static s32 gWaveTexTMax = 0xc0000;
#pragma explicit_zero_data on
static s32 gFirstStarMin = 0;
#pragma explicit_zero_data reset
static s32 gHopPhaseMax = 0xfff;
static s32 gStarDepthMax = FIXED12_UNIT;
static s32 gStarDepthMin = -0x200;
#pragma explicit_zero_data on
static s32 gHopPhaseMin = 0;
#pragma explicit_zero_data reset
static s32 gFadeAlphaMax = 0x1f;

// Draws the whole texture centred on screen position (x, y), given in fx32 pixels.
void TitleBillboard::Draw(s32 x, s32 y, s32 z) {
    s32 centerX = (x - TITLE_CENTER_X) / 128;
    s32 centerY = -(y - TITLE_CENTER_Y) / 96;
    s32 halfWidth = (mWidth << 12) >> 8;
    s32 halfHeight = (mHeight << 12) / 192;
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = PACK_HALFWORDS_S16(centerX - halfWidth, centerY + halfHeight);
    reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(z);
    reg_G3_TEXCOORD = PACK_LOW_HALFWORD_S16(mWidth << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX + halfWidth, centerY + halfHeight);
    reg_G3_TEXCOORD = PACK_HALFWORDS_S16(mWidth << 4, mHeight << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX + halfWidth, centerY - halfHeight);
    reg_G3_TEXCOORD = PACK_HIGH_HALFWORD_S16(mHeight << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX - halfWidth, centerY - halfHeight);
}

// As Draw, with the size multiplied by scale.
void TitleBillboard::DrawScaled(s32 x, s32 y, s32 z, s32 scale) {
    s32 centerX = (x - TITLE_CENTER_X) / 128;
    s32 centerY = -(y - TITLE_CENTER_Y) / 96;
    s32 halfWidth = MUL_FIXED12_ROUNDED((s32) ((mWidth << 12) >> 8), scale);
    s32 halfHeight = MUL_FIXED12_ROUNDED((s32) ((mHeight << 12) / 192), scale);
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = PACK_HALFWORDS_S16(centerX - halfWidth, centerY + halfHeight);
    reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(z);
    reg_G3_TEXCOORD = PACK_LOW_HALFWORD_S16(mWidth << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX + halfWidth, centerY + halfHeight);
    reg_G3_TEXCOORD = PACK_HALFWORDS_S16(mWidth << 4, mHeight << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX + halfWidth, centerY - halfHeight);
    reg_G3_TEXCOORD = PACK_HIGH_HALFWORD_S16(mHeight << 4);
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(centerX - halfWidth, centerY - halfHeight);
}

#pragma thumb on

static inline void SetTitleTexParam(TitleTexFormat format, s32 sizeS, s32 sizeT, u32 texOffset, u32 params) {
    reg_G3_TEXIMAGE_PARAM =
        ((sizeT << 23) | ((sizeS << 20) | ((texOffset >> 3) | (format << 26) | TEXCOORD_SOURCE_MODEL))) | params;
}

static inline void SetTitleBillboardTexture(TitleBillboard *billboard, u32 params) {
    SetTitleTexParam(billboard->mFormat, GetHighestBit(billboard->mWidth - 1) - 2,
                     GetHighestBit(billboard->mHeight - 1) - 2, billboard->mTexOffset, params);
    if (billboard->mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = billboard->mPlttOffset >> (4 - (billboard->mFormat == 2));
    }
}

// Draws a texel rectangle of the texture centred on (x, y).
void DrawTitleBillboardPart(TitleBillboard *billboard, s32 left, s32 top, s32 right, s16 bottom, s32 x, s32 y, s32 z) {
    x = (x - TITLE_CENTER_X) / 0x80;
    y = -(y - TITLE_CENTER_Y) / 0x60;
    s32 halfWidth = Abs(((right - left) << 12) / 0x100);
    s32 halfHeight = Abs((((s32) bottom - top) << 12) / 0xc0);
    reg_G3_TEXCOORD = (u16) (left << 20 >> 16) | (u16) (top << 20 >> 16) << 16;
    reg_G3_VTX_16 = PACK_HALFWORDS_S16(x - halfWidth, y + halfHeight);
    reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(z);
    reg_G3_TEXCOORD = (u16) (right << 20 >> 16) | (u16) (top << 20 >> 16) << 16;
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(x + halfWidth, y + halfHeight);
    reg_G3_TEXCOORD = (u16) (right << 20 >> 16) | (u16) (bottom << 20 >> 16) << 16;
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(x + halfWidth, y - halfHeight);
    reg_G3_TEXCOORD = (u16) (left << 20 >> 16) | (u16) (bottom << 20 >> 16) << 16;
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(x - halfWidth, y - halfHeight);
}

// As DrawTitleBillboardPart, with the size multiplied by scale.
void DrawTitleBillboardPartScaled(TitleBillboard *billboard, s32 left, s16 top, s32 right, s16 bottom, s32 x, s32 y,
                                  s32 z, s32 scale) {
    x = (x - TITLE_CENTER_X) / 0x80;
    y = -(y - TITLE_CENTER_Y) / 0x60;
    s32 halfWidth = Abs((_ll_mul(((right - left) << 12) / 0x100, scale) + 0x800) >> 12);
    s32 halfHeight = Abs((_ll_mul((((s32) bottom - top) << 12) / 0xc0, scale) + 0x800) >> 12);
    u32 topCoord = PACK_HIGH_HALFWORD_S16(top << 4);
    u32 leftCoord = PACK_LOW_HALFWORD_S16(left << 4);
    reg_G3_TEXCOORD = leftCoord | topCoord;
    u32 topBits = PACK_HIGH_HALFWORD_S16(y + halfHeight);
    u32 leftX = PACK_LOW_HALFWORD_S16(x - halfWidth);
    reg_G3_VTX_16 = leftX | topBits;
    reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(z);
    u32 rightCoord = PACK_LOW_HALFWORD_S16(right << 4);
    reg_G3_TEXCOORD = rightCoord | topCoord;
    u32 rightX = PACK_LOW_HALFWORD_S16(x + halfWidth);
    reg_G3_VTX_XY = rightX | topBits;
    u32 bottomCoord = PACK_HIGH_HALFWORD_S16(bottom << 4);
    reg_G3_TEXCOORD = rightCoord | bottomCoord;
    u32 bottomBits = PACK_HIGH_HALFWORD_S16(y - halfHeight);
    reg_G3_VTX_XY = rightX | bottomBits;
    reg_G3_TEXCOORD = leftCoord | bottomCoord;
    reg_G3_VTX_XY = leftX | bottomBits;
}

// One intro frame: stars burst out around the pokemonD picture.
void TitleIntro::Draw(s32 frame) {
    RandomState random;
    s32 phase;
    s32 value;
    s32 kind;
    u32 star;
    s32 burstClock;
    s32 scale;
    s32 first;
    s32 work;
    s32 zoom;
    Vec3 axis;
    Vec3 side;
    Vec3 position;
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    SetTitleBillboardTexture(&mStarC, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(2, 31, 3);
    burstClock = (frame + 300) * (frame + 300) * (frame + 300) / 0x493e0;
    first = (burstClock - 250) / 50;
    star = Max(first, gFirstStarMin);
    work = burstClock / 50;
    for (; star <= work; star++) {
        random.mSeed = star * 130 + 0x10e1;
        random.mValue = star * 130 + 0x10e1;
        __clear(&position, sizeof(position));
        value = NextRandomBelow(&random, 0x10000);
        axis.x = TitleCos(value);
        axis.y = TitleSin(value);
        axis.z = RandomBelow(&random, 0x1000) - 0x800;
        VEC_Normalize(&axis, &axis);
        side.y = 0;
        side.x = 0;
        side.z = FIXED12_UNIT;
        VEC_CrossProduct(&axis, &side, &side);
        VEC_Normalize(&side, &side);
        phase = (burstClock - star * 50 << 12) / 300;
        value = FIXED12_UNIT - phase << 8;
        VEC_MultAdd(_ll_mul(TitleCos(phase = phase * 5), value) + 0x800 >> 12, &axis, &position, &position);
        VEC_MultAdd(_ll_mul(TitleSin(phase), value) + 0x800 >> 12, &side, &position, &position);
        if (value < 100000) {
            value = TitleSin((value << 14) / 100000);
        } else {
            value = FIXED12_UNIT;
        }
        kind = RandomBelow(&random, 4);
        DrawStar(kind, position.x, position.y, position.z / 32, value);
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(3, 31, 3);
    scale = (u32) (frame << 12) / TITLE_INTRO_FRAMES;
    scale = FIXED12_UNIT - scale;
    work = FX_Sqrt(FX_Sqrt(FX_Sqrt(FX_Sqrt(scale))));
    scale = _ll_mul(FX_Sqrt(FX_Sqrt(scale)), work) + 0x800 >> 12;
    if (scale > 0) {
        scale = InvertFixed(scale);
    }
    SetTitleBillboardTexture(&mPokemonD, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
    scale = Min(gIntroScaleMax, scale);
    zoom = scale - FIXED12_UNIT;
    reg_G3_MTX_SCALE = zoom / 4;
    reg_G3_MTX_SCALE = zoom / 8;
    reg_G3_MTX_SCALE = FIXED12_UNIT;
    reg_G3_COLOR = COLOR15_WHITE;
    reg_G3_BEGIN_VTXS = 1;
    mPokemonD.DrawScaled(TITLE_CENTER_X, TITLE_CENTER_Y, -4, scale);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// One star in one of four colours; a greater depth draws it smaller.
void TitleIntro::DrawStar(s32 kind, s32 x, s32 y, s32 depth, s32 scale) {
    u32 color;
    depth = Max(depth, gStarDepthMin);
    depth = Min(gStarDepthMax, depth);
    switch (kind) {
        case 0:
            color = COLOR15_WHITE;
            break;
        case 1:
            color = 0x3dff;
            break;
        case 2:
            color = 0x3fef;
            break;
        case 3:
            color = 0x7def;
            break;
    }
    s32 perspective = InvertFixed(depth * 4 + FIXED12_UNIT);
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = color;
    mStarC.DrawScaled(x + TITLE_CENTER_X, y + TITLE_CENTER_Y, -1, MUL_FIXED12_ROUNDED(perspective, scale));
    reg_G3_END_VTXS = 0;
}

// The scenery, the copyright line and the logo, with a shine that crosses now and then.
void Back::Draw(s32 frame) {
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = COLOR15_WHITE;
    DrawScenery(frame);
    SetTitleBillboardTexture(&mCopyright, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(0, 31, 3);
    reg_G3_BEGIN_VTXS = 1;
    mCopyright.Draw(TITLE_CENTER_X, 0xb0000, -10);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(33, 31, 3);
    SetTitleBillboardTexture(&mRangerLogoBack, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
    reg_G3_BEGIN_VTXS = 1;
    mRangerLogoBack.Draw(0x89000, 0x42000, -9);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(33, 31, 3);
    SetTitleBillboardTexture(&mRangerLogo, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
    reg_G3_BEGIN_VTXS = 1;
    mRangerLogo.Draw(0x92000, 0x44000, -10);
    reg_G3_END_VTXS = 0;
    SetTitleBillboardTexture(&mShine, TEXTURE_WRAP(1, 1));
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(33, 31, 3) | POLYGON_DEPTH_EQUAL;
    u32 shineFrames = frame - 0x1c2;
    if (((shineFrames / 40) & 15) == 0) {
        reg_G3_BEGIN_VTXS = 1;
        u32 travel = shineFrames % 40 * 0x2328;
        s32 offsetX = travel / 40 - 0x1194;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(offsetX - 0x52c);
        reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(-0xa);
        reg_G3_TEXCOORD = PACK_HALFWORDS(32 << 4, 0);
        reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(offsetX + 0x2d4);
        reg_G3_TEXCOORD = PACK_HALFWORDS(32 << 4, 8 << 4);
        reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(offsetX + 0x52c) | PACK_HIGH_HALFWORD_S16(0x3e80);
        reg_G3_TEXCOORD = PACK_HALFWORDS(0, 8 << 4);
        reg_G3_VTX_XY = PACK_LOW_HALFWORD_S16(offsetX - 0x2d4) | PACK_HIGH_HALFWORD_S16(0x3e80);
        reg_G3_END_VTXS = 0;
    }
}

// The clouds are scattered from a fixed seed every frame, so each keeps its place and only drifts.
void Land::DrawScenery(u32 frame) {
    RandomState random;
    u32 i;
    s32 drift;
    s32 onidrillFrame;
    s32 angle;
    s32 cosX;
    s32 sinY;
    s32 cosScale;
    SetTitleBillboardTexture(&mPokemonA, TEXTURE_WRAP(3, 3));
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(0, 31, 3) | POLYGON_MODE(1);
    reg_G3_BEGIN_VTXS = 1;
    mPokemonA.Draw(TITLE_CENTER_X, TITLE_CENTER_Y, 0);
    reg_G3_END_VTXS = 0;
    DrawTitleBillboardAlpha(&mStarA, 87, 18, FIXED12_UNIT - (TitleCos(frame * 8000) + FIXED12_UNIT) / 4);
    DrawTitleBillboardAlpha(&mStarA, 216, 34, FIXED12_UNIT - (TitleCos(frame * 7000) + FIXED12_UNIT) / 4);
    DrawTitleBillboardAlpha(&mStarB, 40, 20, FIXED12_UNIT - (TitleCos(frame * 6000) + FIXED12_UNIT) / 4);
    DrawTitleBillboardAlpha(&mStarB, 15, 10, FIXED12_UNIT - (TitleCos(frame * 5000) + FIXED12_UNIT) / 4);
    DrawTitleBillboardAlpha(&mStarB, 240, 15, FIXED12_UNIT - (TitleCos(frame * 4000) + FIXED12_UNIT) / 4);
    drift = frame * 4;
    random.mSeed = 1;
    random.mValue = 1;
    for (i = 0; i < 12; i++) {
        s32 cloudKind = RandomBelow(&random, 3);
        s32 offsetX = RandomBelow(&random, 0x6000);
        s32 phaseOffset = RandomBelow(&random, 0x8000);
        DrawCloud(cloudKind, offsetX - 0x3000, (drift + phaseOffset) & 0xfff);
    }
    angle = frame * 48;
    onidrillFrame = (frame >> 3) & 3;
    if (((frame >> 7) & 1) == 0) {
        onidrillFrame = 4;
    }
    cosX = TitleCos(angle);
    sinY = TitleSin(angle);
    cosScale = TitleCos(angle);
    DrawOnidrill(onidrillFrame, MUL_FIXED12_ROUNDED(cosX, 0x1770), sinY - 0xfa0, -2, (FIXED12_UNIT - cosScale) / 2,
                 ANGLE_QUARTER_TURN);
}

// Draws a billboard at a pixel position with the given alpha, 0x1000 being opaque.
void Land::DrawTitleBillboardAlpha(TitleBillboard *billboard, s32 x, s32 y, s16 alpha) {
    SetTitleBillboardTexture(billboard, TEXTURE_WRAP(3, 3));
    reg_G3_POLYGON_ATTR = POLYGON_ALPHA((alpha * 31) / FIXED12_UNIT) | (POLYGON_ID(1) | POLYGON_FACES(3));
    reg_G3_BEGIN_VTXS = 1;
    billboard->Draw(x << 12, y << 12, -1);
    reg_G3_END_VTXS = 0;
}

// One cloud; phase sets how far out and how large it is drawn.
void Land::DrawCloud(s32 kind, s16 offsetX, s16 phase) {
    s32 perspective;
    switch (kind) {
        case 0: {
            SetTitleBillboardTexture(&mCloudA, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
            break;
        }
        case 1: {
            SetTitleBillboardTexture(&mCloudB, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
            break;
        }
        case 2: {
            SetTitleBillboardTexture(&mCloudC, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
            break;
        }
    }
    perspective = InvertFixed(phase * 8 + FIXED12_UNIT);
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(1, 31, 3);
    reg_G3_BEGIN_VTXS = 1;
    s32 baseX = (offsetX << 8) / 2;
    s64 scaledX = (s64) baseX * perspective;
    mCloudA.DrawScaled(((scaledX + 0x800) >> 12) + TITLE_CENTER_X, perspective * 150 + 0x32000, -perspective / 1000 - 1,
                       perspective * 2);
    reg_G3_END_VTXS = 0;
}

// One frame of onidrill1, moved, scaled and turned.
void Land::DrawOnidrill(s32 frame, s32 x, s32 y, s32 z, s32 scale, s32 angle) {
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(1, 30, 3) | POLYGON_MODE(1);
    SetTitleBillboardTexture(&mOnidrill1, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(0, 3));
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(TitleCos(angle), TitleSin(angle));
    DrawTitleBillboardPartScaled(&mOnidrill1, 0, frame * 36, 36, (frame + 1) * 36, TITLE_CENTER_X, TITLE_CENTER_Y, z,
                                 scale);
    G3X_InitMtxStack();
}

// Texture coordinate of one corner of the rippling background mesh.
void SetWaveTexCoord(s32 frame, s16 column, s16 row) {
    s32 angle = frame * 200 + (column + row) * 0x960;
    s32 amplitude = row + 5;
    s32 texT = (row << 16) + ((amplitude * TitleSin(angle)) << 12) / 0x2800;
    s32 clampedT = Min(gWaveTexTMax, texT);
    s32 texS = (column << 16) + ((amplitude * TitleCos(angle)) << 12) / 0x2800;
    reg_G3_TEXCOORD = (u16) (texS << 8 >> 16) | (u16) (clampedT << 8 >> 16) << 16;
}

// Draws one frame of the sea title scene: waves, a shaft of light, the swimmers and rising bubbles.
void Sea::DrawScenery(u32 frame) {
    u32 bubblePhase;
    s32 bubbleX;
    s32 bubbleY;
    s32 driftAngle;
    u32 topBits;
    u32 bottomBits;
    u32 vertex;
    s32 swimAngle;
    s32 swayAngle;
    u32 bubble;
    s32 startColumn;
    s32 topZ;
    s32 bottomZ;
    s32 offsetX;
    s32 randomA;
    s32 randomB;
    s32 cosine;
    s32 sine;
    u32 extraBubble;
    s32 offsetY;
    s32 row;
    s32 column;
    u32 swimmer;
    u32 phase;
    SetTitleBillboardTexture(&mPokemonB, TEXTURE_WRAP(3, 3));
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(2, 31, 3) | POLYGON_MODE(1);
    topZ = 0;
    bottomZ = 0;
    startColumn = 0;
    for (row = 0; row < 12; row++) {
        reg_G3_BEGIN_VTXS = 3;
        column = startColumn;
        topBits = PACK_HIGH_HALFWORD_S16(((96 - row * 16) << 12) / 96);
        bottomBits = PACK_HIGH_HALFWORD_S16(((96 - (row + 1) * 16) << 12) / 96);
        do {
            SetWaveTexCoord(frame, column, row);
            vertex = PACK_LOW_HALFWORD_S16(((column * 16 - 128) << 12) / 128);
            reg_G3_VTX_16 = vertex | topBits;
            reg_G3_VTX_16 = topZ;
            SetWaveTexCoord(frame, column, row + 1);
            vertex = vertex | bottomBits;
            reg_G3_VTX_16 = vertex;
            reg_G3_VTX_16 = bottomZ;
            column++;
        } while (column < 17);
        reg_G3_END_VTXS = bottomZ;
    }
    SetTitleBillboardTexture(&mLight, TEXTURE_COLOR0_TRANSPARENT | TEXTURE_WRAP(3, 3));
    reg_G3_POLYGON_ATTR = POLYGON_ALPHA((TitleCos(frame * 0xfa0) + FIXED12_UNIT) / 2 * 12 / FIXED12_UNIT + 19) |
                          (POLYGON_ID(1) | POLYGON_FACES(3));
    reg_G3_BEGIN_VTXS = 1;
    mLight.Draw(0x5e000, 0x55000, -1);
    reg_G3_END_VTXS = 0;
    // The fixed seed gives every swimmer and bubble the same numbers each frame, so each keeps its own path.
    RandomState random(13);
    swimAngle = frame * 16;
    cosine = TitleCos(swimAngle);
    DrawMantainOrLovecass(0, cosine * 2, -TitleSin(swimAngle) / 2, -2, FIXED12_UNIT, ANGLE_QUARTER_TURN);
    for (swimmer = 0; swimmer < 8; swimmer++) {
        randomA = NextRandomBelow(&random, 0x9c4);
        randomB = NextRandomBelow(&random, 0x9c4);
        offsetX = TitleSin(swimAngle);
        offsetY = -TitleCos(swimAngle) / 2;
        DrawMantainOrLovecass(1, randomB + offsetX * 2, offsetY + randomA, -1, FIXED12_UNIT, ANGLE_MINUS_QUARTER_TURN);
    }
    bubblePhase = frame * 8;
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(2, 31, 3);
    for (bubble = 0; bubble < 32; bubble++) {
        phase = (bubblePhase + RandomBelow(&random, 0x8000)) & 0xfff;
        randomA = NextRandomBelow(&random, 0x1f4000);
        swayAngle = phase * 500;
        bubbleX = randomA + TitleCos(swayAngle) * 2;
        randomB = NextRandomBelow(&random, 0x1f4000);
        bubbleY = randomB + TitleSin(swayAngle) * 2;
        DrawBubble(bubbleX, bubbleY, phase, FIXED12_UNIT - RandomBelow(&random, 0x800));
        extraBubble = 0;
        driftAngle = phase * 800;
        for (; extraBubble < RandomBelow(&random, 4); extraBubble++) {
            randomA = NextRandomBelow(&random, 0x40);
            randomB = NextRandomBelow(&random, 0x40000);
            offsetX = NextRandomBelow(&random, 0x40000);
            cosine = TitleCos(driftAngle);
            sine = TitleSin(driftAngle);
            DrawBubble(bubbleX + offsetX - 0x20000 + cosine * 5, bubbleY + randomB - 0x20000 + sine * 5,
                       phase + randomA - 32, (FIXED12_UNIT - RandomBelow(&random, 0x800)) >> 2);
        }
    }
}

// One bubble; phase sets its depth.
void Sea::DrawBubble(s32 x, s32 y, s32 phase, s32 size) {
    s32 perspective = InvertFixed(phase * 8 + FIXED12_UNIT);
    s32 scale = MUL_FIXED12_ROUNDED(perspective, size);
    SetTitleTexParamWrap(mBubble.mFormat, GetHighestBit(mBubble.mWidth - 1) - 2, GetHighestBit(mBubble.mHeight - 1) - 2,
                         mBubble.mTexOffset, 0xf);
    if (mBubble.mPlttOffset != -1) {
        s32 shiftReduction = 0;
        if (mBubble.mFormat == 2) {
            shiftReduction = 1;
        }
        reg_G3_TEXPLTT_BASE = mBubble.mPlttOffset >> (4 - shiftReduction);
    }
    reg_G3_BEGIN_VTXS = 1;
    mBubble.DrawScaled(MUL_FIXED12_ROUNDED(x, scale) + 0x28000, MUL_FIXED12_ROUNDED(y, scale) + 0x28000, -3, scale);
    reg_G3_END_VTXS = 0;
}

// One mantain (kind 0) or lovecass, turned by angle.
void Sea::DrawMantainOrLovecass(s32 kind, s32 x, s32 y, s32 depth, s32 scale, s32 angle) {
    if (y > 0x400) {
        return;
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(2, 31, 3);
    if (kind == 0) {
        SetTitleTexParamWrap(mMantain.mFormat, GetHighestBit(mMantain.mWidth - 1) - 2,
                             GetHighestBit(mMantain.mHeight - 1) - 2, mMantain.mTexOffset, 0xc);
        if (mMantain.mPlttOffset != -1) {
            s32 shiftReduction = 0;
            if (mMantain.mFormat == 2) {
                shiftReduction = 1;
            }
            reg_G3_TEXPLTT_BASE = mMantain.mPlttOffset >> (4 - shiftReduction);
        }
    } else {
        SetTitleTexParamWrap(mLovecass.mFormat, GetHighestBit(mLovecass.mWidth - 1) - 2,
                             GetHighestBit(mLovecass.mHeight - 1) - 2, mLovecass.mTexOffset, 0xc);
        if (mLovecass.mPlttOffset != -1) {
            s32 shiftReduction = 0;
            if (mLovecass.mFormat == 2) {
                shiftReduction = 1;
            }
            reg_G3_TEXPLTT_BASE = mLovecass.mPlttOffset >> (4 - shiftReduction);
        }
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(TitleCos(angle), TitleSin(angle));
    reg_G3_BEGIN_VTXS = 1;
    if (kind == 0) {
        mMantain.DrawScaled(TITLE_CENTER_X, TITLE_CENTER_Y, depth, scale);
    } else {
        mLovecass.DrawScaled(TITLE_CENTER_X, TITLE_CENTER_Y, depth, scale);
    }
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// x and y go from start to end as time goes from 0 to 0x1000, y with an arc added; outFrame picks the pose.
void ComputeMankyHop(s32 startX, s32 startY, s32 endX, s32 endY, u32 time, s32 *outX, s32 *outY, s32 *outFrame) {
    s32 progress = time;
    s32 fraction;
    s32 arc;
    fraction = DivideFixed((time & 0xfff) - 0x200, 0xc00);
    time = (time & 0xfffff000) | Max(Min(gHopPhaseMax, fraction), gHopPhaseMin);
    *outX = startX + ((_ll_mul(endX - startX, progress) + 0x800) >> 12);
    arc = (s32) ((_ll_mul((progress & 0xfff) << 2, (progress & 0xfff) - 0x1000) + 0x800) >> 12) / 0x100;
    *outY = startY + (arc + ((_ll_mul(endY - startY, progress) + 0x800) >> 12));
    time &= 0xfff;
    if (time < 0x55) {
        *outFrame = 0;
    } else if (time < 0xaa) {
        *outFrame = 1;
    } else if (time < 0x100) {
        *outFrame = 2;
    } else if (time < 0xf00) {
        *outFrame = 3;
    } else if (time < 0xf56) {
        *outFrame = 4;
    } else if (time < 0xfab) {
        *outFrame = 5;
    } else {
        *outFrame = 6;
    }
}

#pragma thumb on

static inline void SetForestTexParam(TitleTexFormat format, s32 sizeS, s32 sizeT, u32 texOffset, u32 params) {
    reg_G3_TEXIMAGE_PARAM =
        (sizeT << 23) | ((sizeS << 20) | ((texOffset >> 3) | (format << 26) | TEXCOORD_SOURCE_MODEL)) | params;
}

static inline s32 GetForestSway(s32 angle, s32 swingAngle, s32 divisor) {
    s32 amplitude = (TitleCos(angle) + 0x1800) / 3;
    s32 swing = TitleCos(swingAngle) + FIXED12_UNIT;
    s32 checkedDivisor = divisor;
    if (checkedDivisor != 0) {
        swing /= checkedDivisor;
    }
    return MUL_FIXED12_ROUNDED(swing, amplitude);
}

// Draws a frame of the forest title scene: backdrop, flyer, trees, leaf, sunlight and Manky.
void Forest::DrawScenery(u32 frame) {
    SetForestTexParam(mPokemonC.mFormat, GetHighestBit(mPokemonC.mWidth - 1) - 2,
                      GetHighestBit(mPokemonC.mHeight - 1) - 2, mPokemonC.mTexOffset, TEXTURE_WRAP(3, 3));
    if (mPokemonC.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mPokemonC.mPlttOffset >> (4 - (mPokemonC.mFormat == 2));
    }
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(0, 31, 3) | POLYGON_MODE(1);
    reg_G3_BEGIN_VTXS = 1;
    mPokemonC.Draw(TITLE_CENTER_X, TITLE_CENTER_Y, 0);
    reg_G3_END_VTXS = 0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(0, 31, 3);
    // The flyer moves round a loop and tilts as it goes.
    s32 scaledFrame = frame * 0x50;
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(4, 31, 3);
    reg_G3_MTX_MODE = 2;
    s32 sway = -TitleCos(scaledFrame) / 3 + 1000;
    reg_G3_MTX_TRANS = TitleSin(scaledFrame) / 6;
    reg_G3_MTX_TRANS = sway;
    reg_G3_MTX_TRANS = 0;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = FIXED12_UNIT;
    G3_RotZ(TitleSin(scaledFrame), TitleCos(scaledFrame));

    SetTitleTexParamWrap(mOnidrill2.mFormat, GetHighestBit(mOnidrill2.mWidth - 1) - 2,
                         GetHighestBit(mOnidrill2.mHeight - 1) - 2, mOnidrill2.mTexOffset, 0xf);
    if (mOnidrill2.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mOnidrill2.mPlttOffset >> (4 - (mOnidrill2.mFormat == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    DrawTitleBillboardPart(&mOnidrill2, 0, 0, 0x20, 0x20, TITLE_CENTER_X, TITLE_CENTER_Y, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
    // Most trees sway, each with its own phase and speed.
    sway = GetForestSway(frame * 0x190, frame * 0x7d0, 0x3c);
    SetTitleTexParamWrap(mTreeA00.mFormat, GetHighestBit(mTreeA00.mWidth - 1) - 2,
                         GetHighestBit(mTreeA00.mHeight - 1) - 2, mTreeA00.mTexOffset, 0xf);
    if (mTreeA00.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeA00.mPlttOffset >> (4 - (mTreeA00.mFormat == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mTreeA00.Draw(sway * 100 + 0x32000, 0x3a000, -1);
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 0x190 + 100, frame * 0x9c4, 0x3c) / 2;
    SetTitleTexParamWrap(mTreeA01.mFormat, GetHighestBit(mTreeA01.mWidth - 1) - 2,
                         GetHighestBit(mTreeA01.mHeight - 1) - 2, mTreeA01.mTexOffset, 0xf);
    if (mTreeA01.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeA01.mPlttOffset >> (4 - (mTreeA01.mFormat == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    sway *= 100;
    mTreeA01.Draw(0xca000, sway + 0x50000, -1);
    reg_G3_END_VTXS = 0;

    SetTitleTexParamWrap(mTreeB00.mFormat, GetHighestBit(mTreeB00.mWidth - 1) - 2,
                         GetHighestBit(mTreeB00.mHeight - 1) - 2, mTreeB00.mTexOffset, 0xf);
    if (mTreeB00.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeB00.mPlttOffset >> (4 - (mTreeB00.mFormat == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mTreeB00.Draw(TITLE_CENTER_X, 0x85000, -2);
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 100, frame * 0xfa0, 30) / 2;
    SetTitleTexParamWrap(mTreeC00.mFormat, GetHighestBit(mTreeC00.mWidth - 1) - 2,
                         GetHighestBit(mTreeC00.mHeight - 1) - 2, mTreeC00.mTexOffset, 0xf);
    if (mTreeC00.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeC00.mPlttOffset >> (4 - (mTreeC00.mFormat == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    sway *= 100;
    mTreeC00.Draw(0xe4000, sway + 0x43000, -3);
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 100 + 25, frame * 0x1194, 30) / 2;
    SetTitleTexParamWrap(mTreeC01.mFormat, GetHighestBit(mTreeC01.mWidth - 1) - 2,
                         GetHighestBit(mTreeC01.mHeight - 1) - 2, mTreeC01.mTexOffset, 0xf);
    if (mTreeC01.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeC01.mPlttOffset >> (4 - (mTreeC01.mFormat == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    sway *= 100;
    mTreeC01.Draw(0x24000, sway + 0x3c000, -3);
    reg_G3_END_VTXS = 0;

    SetTitleTexParamWrap(mTreeD00.mFormat, GetHighestBit(mTreeD00.mWidth - 1) - 2,
                         GetHighestBit(mTreeD00.mHeight - 1) - 2, mTreeD00.mTexOffset, 0xf);
    if (mTreeD00.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeD00.mPlttOffset >> (4 - (mTreeD00.mFormat == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    // This tree picture is drawn in parts, and each part rocks about its own pivot.
    sway = GetForestSway(frame * 100, frame * 0x1f40, 50) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xe74);
    reg_G3_MTX_TRANS = (-0x514);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (0xe74);
    reg_G3_MTX_TRANS = (0x514);
    reg_G3_MTX_TRANS = (0);
    DrawTitleBillboardPart(&mTreeD00, 0, 0, 32, 24, 0x1a000, 0x7f000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 5, frame * 0x2134, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xc1c);
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (0xc1c);
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0);
    DrawTitleBillboardPart(&mTreeD00, 16, 24, 42, 50, 0x27000, 0x98000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 10, frame * 0x1b58, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    DrawTitleBillboardPart(&mTreeD00, 40, 30, 73, 55, 0x43000, 0xa2000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 15, frame * 0x2328, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x7d0);
    reg_G3_MTX_TRANS = (-0xe10);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (0x7d0);
    reg_G3_MTX_TRANS = (0xe10);
    reg_G3_MTX_TRANS = (0);
    DrawTitleBillboardPart(&mTreeD00, 55, 57, 77, 70, 0x4c000, 0xb2000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 20, frame * 0x251c, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x258);
    reg_G3_MTX_TRANS = (-0xed8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (0x258);
    reg_G3_MTX_TRANS = (0xed8);
    reg_G3_MTX_TRANS = (0);
    DrawTitleBillboardPart(&mTreeD00, 95, 61, 119, 72, 0x75000, 0xb5000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 25, frame * 0x1770, 150) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (-0xfa0);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0xfa0);
    reg_G3_MTX_TRANS = (0);
    DrawTitleBillboardPart(&mTreeD00, 122, 49, 155, 78, 0x94000, 0xb3000, -4);
    G3X_InitMtxStack();
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 100 + 5, frame * 0xbb8, 80) * 30 / 2;
    SetTitleTexParamWrap(mTreeE00.mFormat, GetHighestBit(mTreeE00.mWidth - 1) - 2,
                         GetHighestBit(mTreeE00.mHeight - 1) - 2, mTreeE00.mTexOffset, 0xf);
    if (mTreeE00.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeE00.mPlttOffset >> (4 - (mTreeE00.mFormat == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (-0xc80);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0xc80);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mTreeE00.Draw(0xb1000, 0xa5000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 15, frame * 0xbb8, 70) * 30 / 2;
    SetTitleTexParamWrap(mTreeE01.mFormat, GetHighestBit(mTreeE01.mWidth - 1) - 2,
                         GetHighestBit(mTreeE01.mHeight - 1) - 2, mTreeE01.mTexOffset, 0xf);
    if (mTreeE01.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeE01.mPlttOffset >> (4 - (mTreeE01.mFormat == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x3e8);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (0x3e8);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mTreeE01.Draw(0x70000, 0x9e000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100, frame * 0xdac, 80) * 30 / 2;
    SetTitleTexParamWrap(mTreeE02.mFormat, GetHighestBit(mTreeE02.mWidth - 1) - 2,
                         GetHighestBit(mTreeE02.mHeight - 1) - 2, mTreeE02.mTexOffset, 0xf);
    if (mTreeE02.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeE02.mPlttOffset >> (4 - (mTreeE02.mFormat == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (-0x320);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (0x320);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mTreeE02.Draw(0xc6000, 0x7d000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 25, frame * 0xaf0, 50) * 30 / 2;
    SetTitleTexParamWrap(mTreeE03.mFormat, GetHighestBit(mTreeE03.mWidth - 1) - 2,
                         GetHighestBit(mTreeE03.mHeight - 1) - 2, mTreeE03.mTexOffset, 0xf);
    if (mTreeE03.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mTreeE03.mPlttOffset >> (4 - (mTreeE03.mFormat == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(TitleSin(sway), TitleCos(sway));
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mTreeE03.Draw(0x35000, 0x70000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    // A leaf drifts across and down with a wobble, wrapping round the screen.
    s32 leafTime = frame + 0x9c;
    u32 leafX, leafY;
    s32 amplitudeX = TitleCos(leafTime * 200) / 0x100 + 8;
    s32 wave = TitleCos(leafTime * 1000);
    leafX = leafTime * 4 + MUL_FIXED12_ROUNDED(wave, amplitudeX);
    s32 amplitudeY = TitleCos(leafTime * 200) / 0x80 + 8;
    wave = TitleCos(leafTime * 1000);
    leafY = leafTime * 2 + MUL_FIXED12_ROUNDED(wave, amplitudeY);
    leafX = leafX * 10 / 10;
    leafY = leafY * 10 / 10 % 0xc0;
    DrawLeaf(leafX & 0xff, leafY, FIXED12_UNIT, (s16) (leafTime * 1000 + TitleSin(leafTime * 1000)));

    SetTitleTexParamWrap(mSunLight.mFormat, GetHighestBit(mSunLight.mWidth - 1) - 2,
                         GetHighestBit(mSunLight.mHeight - 1) - 2, mSunLight.mTexOffset, 0xf);
    if (mSunLight.mPlttOffset != -1) {
        reg_G3_TEXPLTT_BASE = mSunLight.mPlttOffset >> (4 - (mSunLight.mFormat == 2));
    }
    // The sunlight's opacity pulses.
    reg_G3_POLYGON_ATTR =
        POLYGON_ALPHA(((TitleCos(frame * 0x1f40) + FIXED12_UNIT) / 2 * 7) / FIXED12_UNIT + 24) | POLYGON_FACES(3);
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = COLOR15_WHITE;
    mSunLight.Draw(0x8c000, 0x6e000, -5);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(1, 31, 3);
    // Three Manky hop in front, each at a different point of its hop.
    s32 hopX;
    s32 hopY;
    s32 hopFrame;
    s16 hopTime = frame * 96 + 0xdcc6;
    ComputeMankyHop(0xc0, 0x78, 0x40, 96, hopTime, &hopX, &hopY, &hopFrame);
    DrawManky(hopX, hopY, -3, FIXED12_UNIT, hopFrame, FALSE);
    s16 slowHopTime = scaledFrame + 0xd477;
    ComputeMankyHop(0x46, 0x9b, 0xaa, 0xa0, slowHopTime, &hopX, &hopY, &hopFrame);
    DrawManky(hopX, hopY, -3, 0x800, hopFrame, TRUE);
    slowHopTime = scaledFrame + 0xb3b2;
    ComputeMankyHop(0xc0, 0x64, 0x74, 0xa0, slowHopTime, &hopX, &hopY, &hopFrame);
    DrawManky(hopX, hopY, -1, 0x800, hopFrame, FALSE);
}

#pragma thumb off
#pragma thumb on

// The leaf, turned by angle.
void Forest::DrawLeaf(s16 x, s16 y, s32 scale, s32 angle) {
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_TRANS = 0xd0000;
    reg_G3_MTX_TRANS = 0xb0000;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(TitleSin(angle), TitleCos(angle));
    reg_G3_MTX_TRANS = 0xfff30000;
    reg_G3_MTX_TRANS = 0xfff50000;
    reg_G3_MTX_TRANS = 0;
    SetTitleTexParamWrap(mLeaf00.mFormat, GetHighestBit(mLeaf00.mWidth - 1) - 2, GetHighestBit(mLeaf00.mHeight - 1) - 2,
                         mLeaf00.mTexOffset, 0xf);
    if (mLeaf00.mPlttOffset != -1) {
        s32 shiftReduction = 0;
        if (mLeaf00.mFormat == 2) {
            shiftReduction = 1;
        }
        reg_G3_TEXPLTT_BASE = mLeaf00.mPlttOffset >> (4 - shiftReduction);
    }
    reg_G3_BEGIN_VTXS = 1;
    mLeaf00.DrawScaled(x << 12, y << 12, (-scale * 5) / FIXED12_UNIT, scale);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// One of seven manky frames, mirrored when isFlipped.
void Forest::DrawManky(s16 x, s16 y, s32 depth, s16 scale, s16 hopFrame, u8 isFlipped) {
    hopFrame = 6 - hopFrame % 7;
    SetTitleTexParamWrap(mManky.mFormat, GetHighestBit(mManky.mWidth - 1) - 2, GetHighestBit(mManky.mHeight - 1) - 2,
                         mManky.mTexOffset, 0xf);
    if (mManky.mPlttOffset != -1) {
        s32 shiftReduction = 0;
        if (mManky.mFormat == 2) {
            shiftReduction = 1;
        }
        reg_G3_TEXPLTT_BASE = mManky.mPlttOffset >> (4 - shiftReduction);
    }
    reg_G3_BEGIN_VTXS = 1;
    if (isFlipped == 0) {
        DrawTitleBillboardPartScaled(&mManky, 0, hopFrame * 27, 0x23, (hopFrame + 1) * 27, x << 12, y << 12, depth,
                                     scale);
    } else {
        DrawTitleBillboardPartScaled(&mManky, 0x23, hopFrame * 27, 0, (hopFrame + 1) * 27, x << 12, y << 12, depth,
                                     scale);
    }
    reg_G3_END_VTXS = 0;
}

TitleAnim::TitleAnim()
    : mElapsedFrames(0), mSceneryKind(TITLE_SCENERY_LAND), mPlaysFullCycle(TRUE), mStreamRestartBlocked(FALSE),
      mStreamVolume(0), mStreamFadeTimer(0), mStreamRequested(FALSE) {
    G3X_InitMtxStack();
    reg_G2_BLDCNT = 0;
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, COLOR15_WHITE, 63, 0);
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
    mIntro = new TitleIntro;
    mScenery = (Back *) AllocBlock(sizeof(Forest));
    new (mScenery) Land;
}

TitleAnim::~TitleAnim() {
    FreeBlock(mScenery);
    delete mIntro;
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_TEXTURE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_TEXTURE_PALETTE_BANKS);
}

#pragma thumb on

// Advances the cycle, changes scenery and runs the stream.
void TitleAnim::Update() {
    BOOL changed;
    u32 lastFrames;
    u32 frames;
    s32 starTime;
    s32 lastStarTime;

    if (mStreamRequested != 0) {
        PlaySharedStream(&mStreamSoundOwner, STRM_TITLE, TRUE);
        mStreamRequested = FALSE;
    }
    if (((reg_GX_POWCNT & 0x8000) >> 15) == 0) {
        if (mPlaysFullCycle == 0) {
            changed = TRUE;
        } else {
            changed = FALSE;
        }
    } else {
        changed = mPlaysFullCycle;
    }
    mPlaysFullCycle = ((reg_GX_POWCNT & 0x8000) >> 15) == 0 ? TRUE : FALSE;
    if (changed != 0) {
        mIntro->~TitleIntro();
        new (mIntro) TitleIntro;
        switch (mSceneryKind) {
            case TITLE_SCENERY_LAND:
                new (mScenery) Land;
                break;
            case TITLE_SCENERY_SEA:
                new (mScenery) Sea;
                break;
            case TITLE_SCENERY_FOREST:
                new (mScenery) Forest;
                break;
        }
        mElapsedFrames = 0;
    }
    BOOL isMicrophoneLoud = IsMicrophoneLoud(gMicrophoneHistory, 50);
    lastFrames = mElapsedFrames;
    mElapsedFrames = mElapsedFrames + (isMicrophoneLoud != 0 ? 2 : 1);
    if (mPlaysFullCycle != 0) {
        frames = mElapsedFrames;
        if (frames % TITLE_CYCLE_FRAMES > 132 && frames % 3180 < TITLE_INTRO_FRAMES) {
            starTime = (u32) mElapsedFrames % TITLE_CYCLE_FRAMES + 300;
            lastStarTime = lastFrames % TITLE_CYCLE_FRAMES + 300;
            if (starTime * starTime * starTime / 300000 / 50 !=
                lastStarTime * lastStarTime * lastStarTime / 300000 / 50) {
                mFgmHandle.Play(SE_TITLE_SE01);
            }
        }
        if (lastFrames % TITLE_CYCLE_FRAMES < TITLE_INTRO_FRAMES &&
            mElapsedFrames % TITLE_CYCLE_FRAMES >= TITLE_INTRO_FRAMES) {
            SetWazaVolume(gWazaSound, 127);
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_WARP));
        }
        if (lastFrames / TITLE_CYCLE_FRAMES != mElapsedFrames / TITLE_CYCLE_FRAMES) {
            mIntro->~TitleIntro();
            new (mIntro) TitleIntro;
            mSceneryKind = (mSceneryKind + 1) % TITLE_SCENERY_COUNT;
            switch (mSceneryKind) {
                case TITLE_SCENERY_LAND:
                    new (mScenery) Land;
                    break;
                case TITLE_SCENERY_SEA:
                    new (mScenery) Sea;
                    break;
                case TITLE_SCENERY_FOREST:
                    new (mScenery) Forest;
                    break;
            }
        }
        if (changed != 0 || (lastFrames - 1) / TITLE_CYCLE_FRAMES != (mElapsedFrames - 1) / TITLE_CYCLE_FRAMES) {
            mStreamFadeTimer = TITLE_STREAM_FADE_FRAMES;
        }
        if (IsSharedStreamPlaying(&mStreamSoundOwner) == FALSE &&
            (lastFrames - 1) % TITLE_CYCLE_FRAMES < TITLE_SCENERY_START_FRAME &&
            (mElapsedFrames - 1) % TITLE_CYCLE_FRAMES >= TITLE_SCENERY_START_FRAME) {
            mStreamRequested = TRUE;
            mStreamFadeTimer = 0;
            mStreamVolume = TITLE_STREAM_VOLUME_MAX;
        }
    } else {
        if (mStreamRestartBlocked == 0 && IsSharedStreamPlaying(&mStreamSoundOwner) == FALSE &&
            mElapsedFrames % TITLE_CYCLE_FRAMES > 13) {
            mStreamRequested = TRUE;
            mStreamFadeTimer = 0;
            mStreamVolume = TITLE_STREAM_VOLUME_MAX;
        }
    }
    if (mStreamFadeTimer != 0) {
        mStreamFadeTimer = mStreamFadeTimer - 1;
        if (mStreamFadeTimer == 0) {
            StopSharedStream(&mStreamSoundOwner, 1);
        }
        SetStreamVolume(gStreamSound, mStreamVolume * mStreamFadeTimer / TITLE_STREAM_FADE_FRAMES);
    } else {
        SetStreamVolume(gStreamSound, mStreamVolume);
    }
}

// Covers the screen with a black or white quad of the given strength.
void DrawTitleFade(BOOL isBlack, s16 strength) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_TEXIMAGE_PARAM = TEXTURE_COLOR0_TRANSPARENT;
    s32 alpha = MUL_FIXED12_ROUNDED(strength, 31);
    s16 clamped = Min(gFadeAlphaMax, alpha);
    if (clamped != 0) {
        reg_G3_POLYGON_ATTR = POLYGON_ALPHA(clamped) | (POLYGON_ID(10) | POLYGON_FACES(3));
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_COLOR = isBlack ? 0 : COLOR15_WHITE;
        reg_G3_VTX_16 = PACK_HALFWORDS(-0x1000, -0x1000);
        reg_G3_VTX_16 = PACK_LOW_HALFWORD_S16(-0x14);
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, -0x1000);
        reg_G3_VTX_XY = PACK_HALFWORDS(0x1000, 0x1000);
        reg_G3_VTX_XY = PACK_HALFWORDS(-0x1000, 0x1000);
        reg_G3_END_VTXS = 0;
    }
}

// In the full cycle: intro, white screen, scenery fading in and at the end out to black; else scenery only.
void TitleAnim::Draw() {
    if (mPlaysFullCycle != 0) {
        u32 frame = mElapsedFrames % TITLE_CYCLE_FRAMES;
        if (frame < TITLE_INTRO_FRAMES) {
            mIntro->Draw(frame);
        } else if (frame < TITLE_SCENERY_START_FRAME) {
            DrawTitleFade(FALSE, FIXED12_UNIT);
        } else {
            mScenery->Draw(frame);
            // frame is at least TITLE_SCENERY_START_FRAME here, so this branch does not run.
            if (frame < TITLE_FADE_FRAMES) {
                DrawTitleFade(TRUE, ((TITLE_FADE_FRAMES - frame) << 12) / TITLE_FADE_FRAMES);
            } else if (frame >= TITLE_SCENERY_START_FRAME && frame < 0x1d6) {
                DrawTitleFade(FALSE, ((0x1d6 - frame) << 12) / TITLE_FADE_FRAMES);
            } else if (frame >= 0xc12 && frame < TITLE_CYCLE_FRAMES) {
                DrawTitleFade(TRUE, ((frame - 0xc12) << 12) / TITLE_FADE_FRAMES);
            }
        }
    } else {
        mScenery->Draw(mElapsedFrames);
    }
}

void TitleAnim::RequestStream() {
    mStreamRequested = TRUE;
}

void TitleAnim::FadeOutStream(s32 frames) {
    mStreamRestartBlocked = TRUE;
    mStreamFadeTimer = frames;
}

s32 TitleAnim::GetStreamVolume() {
    return mStreamVolume;
}

void TitleAnim::StoreStreamVolume(s32 volume) {
    mStreamVolume = volume;
}

#pragma thumb off
#pragma thumb on
