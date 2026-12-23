#include "ov000/code_020fca74.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46fc.h"
#include "code_020c52ec.h"
#include "file_archive_access_7.h"
#include "main/code_02001184.h"
#include "main/code_02068fa4.h"
#include "registers.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020d93b4.h"
#include "code_020c1718.h"
#include "code_020c1750.h"
#include "code_020c39b8.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"
#include "code_020d2d1c.h"
#include "code_020c1734.h"
#include "main/code_02006e80.h"
#include "main/code_020b6508.h"
#include "ov000/code_020fa3a0.h"
#include "main/code_020b0be8.h"
#include "main/code_020a410c.h"
#include "main/code_020a5c54.h"
#include "main/code_020a604c.h"
#include "main/code_020346f0.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020a5584.h"
#include "highest_bit.h"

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

// The intro now alive; sprites take their VRAM offsets from it.
static Unk020fdb7cB *gTitleIntro;

inline Unk020fdb7cB::Unk020fdb7cB() : mUnk_00(0), mUnk_04(0) {
    gTitleIntro = this;
    mUnk_08.func_ov000_02100d68(1, "/title/pokemonD_t.dat", 0x80, 0x80, "/title/pokemonD_p.dat", 0x40);
    mUnk_1c.func_ov000_02100d68(1, "/title/starC_t.dat", 0x20, 0x20, "/title/starC_p.dat", 0x40);
}

inline Unk020fdb7cB::~Unk020fdb7cB() {
    gTitleIntro = NULL;
}

inline Back::Back() {
    mUnk_04.func_ov000_02100d68(1, "/title/ranger_logo_final_t.dat", 0xc4, 0x66, "/title/ranger_logo_final_p.dat",
                                0x200);
    mUnk_18.func_ov000_02100d68(1, "/title/ranger_logo_final_back_t.dat", 0xb5, 0x73,
                                "/title/ranger_logo_final_back_p.dat", 0x200);
    mUnk_2c.func_ov000_02100d68(1, "/title/title_main_back_t.dat", 0x82, 0x5a, "/title/title_main_back_p.dat", 0x40);
    mUnk_40.func_ov000_02100d68(6, "/title/title_main_star_t.dat", 0xfd, 0x32, "/title/title_main_star_p.dat", 0x40);
    mUnk_54.func_ov000_02100ebc(6, (void *) gShineTexels, 0x10, 8, (void *) gShinePalette, 0x10);
    mUnk_68.func_ov000_02100d68(3, "/title/copyright_t.dat", 0x100, 0x20, "/title/copyright_p.dat", 0x20);
}

inline Land::Land() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonA_t.dat", 0x100, 0xc0, "/title/pokemonA_p.dat", 0x200);
    mUnk_90.func_ov000_02100d68(1, "/title/cloudA_t.dat", 0x6c, 0x2f, "/title/cloudA_p.dat", 0x40);
    mUnk_a4.func_ov000_02100d68(1, "/title/cloudB_t.dat", 0x6c, 0x2f, "/title/cloudB_p.dat", 0x40);
    mUnk_b8.func_ov000_02100d68(1, "/title/cloudC_t.dat", 0x6c, 0x2f, "/title/cloudC_p.dat", 0x40);
    mUnk_cc.func_ov000_02100d68(1, "/title/starA_t.dat", 0x12, 0x17, "/title/starA_p.dat", 0x40);
    mUnk_e0.func_ov000_02100d68(1, "/title/starB_t.dat", 6, 7, "/title/starB_p.dat", 0x40);
    mUnk_f4.func_ov000_02100d68(1, "/title/onidrill1_t.dat", 0x24, 0xb4, "/title/onidrill1_p.dat", 0x40);
}

inline Sea::Sea() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonB_t.dat", 256, 192, "/title/pokemonB_p.dat", 512);
    mUnk_90.func_ov000_02100d68(6, "/title/light_t.dat", 128, 150, "/title/light_p.dat", 64);
    mUnk_a4.func_ov000_02100d68(1, "/title/bubble_t.dat", 32, 32, "/title/bubble_p.dat", 64);
    mUnk_b8.func_ov000_02100d68(1, "/title/fish_t.dat", 32, 16, "/title/fish_p.dat", 64);
    mUnk_cc.func_ov000_02100d68(1, "/title/lovecass_t.dat", 16, 16, "/title/lovecass_p.dat", 64);
    mUnk_e0.func_ov000_02100d68(1, "/title/mantain_t.dat", 32, 16, "/title/mantain_p.dat", 64);
}

inline Forest::Forest() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonC_t.dat", 256, 192, "/title/pokemonC_p.dat", 512);
    mUnk_90.func_ov000_02100d68(6, "/title/sun_light_t.dat", 217, 160, "/title/sun_light_p.dat", 64);
    mUnk_a4.func_ov000_02100d68(3, "/title/treeA_00_t.dat", 100, 116, "/title/treeA_00_p.dat", 32);
    mUnk_b8.func_ov000_02100d68(3, "/title/treeA_01_t.dat", 108, 141, "/title/treeA_01_p.dat", 32);
    mUnk_cc.func_ov000_02100d68(3, "/title/treeB_00_t.dat", 256, 118, "/title/treeB_00_p.dat", 32);
    mUnk_e0.func_ov000_02100d68(3, "/title/treeC_00_t.dat", 57, 110, "/title/treeC_00_p.dat", 32);
    mUnk_f4.func_ov000_02100d68(3, "/title/treeC_01_t.dat", 72, 119, "/title/treeC_01_p.dat", 32);
    mUnk_108.func_ov000_02100d68(3, "/title/treeD_00_t.dat", 155, 78, "/title/treeD_00_p.dat", 32);
    mUnk_11c.func_ov000_02100d68(3, "/title/treeE_00_t.dat", 55, 31, "/title/treeE_00_p.dat", 32);
    mUnk_130.func_ov000_02100d68(3, "/title/treeE_01_t.dat", 45, 36, "/title/treeE_01_p.dat", 32);
    mUnk_144.func_ov000_02100d68(3, "/title/treeE_02_t.dat", 80, 50, "/title/treeE_02_p.dat", 32);
    mUnk_158.func_ov000_02100d68(3, "/title/treeE_03_t.dat", 74, 44, "/title/treeE_03_p.dat", 32);
    mUnk_16c.func_ov000_02100d68(3, "/title/leaf_00_t.dat", 25, 22, "/title/leaf_00_p.dat", 32);
    mUnk_180.func_ov000_02100d68(1, "/title/onidrill2_t.dat", 32, 32, "/title/onidrill2_p.dat", 64);
    mUnk_194.func_ov000_02100d68(1, "/title/manky_t.dat", 35, 189, "/title/manky_p.dat", 64);
}

#pragma thumb on

// Cosine and sine of an angle of 0x10000 per turn.
s16 func_ov000_02100f84(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) * 2 + 1];
}

s16 func_ov000_02100f6c(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) * 2];
}

// Copies texels and an optional palette in memory to the next free texture and palette VRAM.
Unk02101820B *Unk02101820B::func_ov000_02100ebc(s32 format, void *texels, s32 width, s32 height, void *palette,
                                                s32 paletteSize) {
    u32 texSize;
    mUnk_00 = format;
    mUnk_04 = width;
    mUnk_08 = height;
    mUnk_0c = gTitleIntro->mUnk_00;
    mUnk_10 = palette != NULL ? gTitleIntro->mUnk_04 : -1;
    VBlankIntrWait();
    s32 halfBits[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    texSize = (u32) (halfBits[format] * (height * (2 << GetHighestBit(width - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(texels, gTitleIntro->mUnk_00, texSize);
    GX_EndLoadTex();
    if (palette != NULL) {
        GX_BeginLoadTexPltt();
        LoadTexPltt(palette, gTitleIntro->mUnk_04, paletteSize);
        EndLoadTexPltt();
        gTitleIntro->mUnk_04 += paletteSize;
    }
    gTitleIntro->mUnk_00 += texSize;
    return this;
}

static inline BOOL IsSpriteFileOpen(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? TRUE : FALSE;
}

// Reads a texture and an optional palette file into the next free texture and palette VRAM.
Unk02101820B *Unk02101820B::func_ov000_02100d68(s32 format, const char *texPath, s32 width, s32 height,
                                                const char *plttPath, s32 plttSize) {
    CompressibleFile texFile;
    CompressibleFile plttFile;
    void *texels;
    void *palette;
    u32 texSize;
    mUnk_00 = format;
    mUnk_04 = width;
    mUnk_08 = height;
    mUnk_0c = gTitleIntro->mUnk_00;
    mUnk_10 = plttPath != NULL ? gTitleIntro->mUnk_04 : -1;
    VBlankIntrWait();
    s32 halfBits[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    texSize = (u32) (halfBits[format] * (height * (2 << GetHighestBit(width - 1)))) >> 2;
    InitAndOpenFile(&texFile, texPath);
    texels = func_020b20e8(((GetFileDataSize(&texFile) >> 2) + 1) << 2);
    ReadFileData(&texFile, texels, 0);
    DC_FlushRange(texels, GetFileDataSize(&texFile));
    GX_BeginLoadTex();
    GX_LoadTex(texels, gTitleIntro->mUnk_00, texSize);
    GX_EndLoadTex();
    if (plttPath != NULL) {
        InitAndOpenFile(&plttFile, plttPath);
        palette = func_020b20e8(((GetFileDataSize(&plttFile) >> 2) + 1) << 2);
        ReadFileData(&plttFile, palette, 0);
        DC_FlushRange(palette, GetFileDataSize(&plttFile));
        GX_BeginLoadTexPltt();
        LoadTexPltt(palette, gTitleIntro->mUnk_04, plttSize);
        EndLoadTexPltt();
        gTitleIntro->mUnk_04 += plttSize;
        func_020b20b0(palette);
        if (IsSpriteFileOpen(&plttFile) != 0) {
            FS_CloseFile(&plttFile);
        }
    }
    gTitleIntro->mUnk_00 += texSize;
    func_020b20b0(texels);
    if (IsSpriteFileOpen(&texFile) != 0) {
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
void Unk02101820B::func_ov000_02100c84(s32 x, s32 y, s32 z) {
    s32 centerX = _s32_div_f(x - 0x80000, 0x80);
    s32 centerY = _s32_div_f(-(y - 0x60000), 0x60);
    u32 halfWidth = (u32) (mUnk_04 << 12) >> 8;
    s32 halfHeight = _u32_div_f(mUnk_08 << 12, 0xc0);
    reg_G3_TEXCOORD = 0;
    u32 topBits = (u16) (s16) (centerY + halfHeight) << 16;
    u32 left = (u16) (s16) (centerX - halfWidth);
    reg_G3_VTX_16 = left | topBits;
    reg_G3_VTX_16 = (u16) (s16) z;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4);
    u32 right = (u16) (s16) (centerX + halfWidth);
    reg_G3_VTX_XY = right | topBits;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4) | (u16) (s16) (mUnk_08 << 4) << 16;
    u32 bottomBits = (u16) (s16) (centerY - halfHeight) << 16;
    reg_G3_VTX_XY = right | bottomBits;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = left | bottomBits;
}

void Unk02101820B::func_ov000_02100b68(s32 x, s32 y, s32 z, s32 scale) {
    s32 centerX = _s32_div_f(x - 0x80000, 0x80);
    s32 centerY = _s32_div_f(-(y - 0x60000), 0x60);
    s64 wideScale = scale;
    s32 halfWidth = MUL_FIXED12_ROUNDED((s32) ((u32) (mUnk_04 << 12) >> 8), wideScale);
    s64 baseHeight = _u32_div_f(mUnk_08 << 12, 0xc0);
    s32 halfHeight = (s32) ((baseHeight * wideScale + 0x800) >> 12);
    reg_G3_TEXCOORD = 0;
    u32 topBits = (u16) (s16) (centerY + halfHeight) << 16;
    u32 left = (u16) (s16) (centerX - halfWidth);
    reg_G3_VTX_16 = left | topBits;
    reg_G3_VTX_16 = (u16) (s16) z;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4);
    u32 right = (u16) (s16) (centerX + halfWidth);
    reg_G3_VTX_XY = right | topBits;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4) | (u16) (s16) (mUnk_08 << 4) << 16;
    u32 bottomBits = (u16) (s16) (centerY - halfHeight) << 16;
    reg_G3_VTX_XY = right | bottomBits;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = left | bottomBits;
}

#pragma thumb on

static inline void SetTitleTexParam(Unk020ffee4 format, s32 sizeS, s32 sizeT, u32 texOffset, u32 params) {
    reg_G3_TEXIMAGE_PARAM =
        ((sizeT << 23) | ((sizeS << 20) | ((texOffset >> 3) | (format << 26) | 0x40000000))) | params;
}

static inline void SetTitleSpriteTexture(Unk02101820B *sprite, u32 params) {
    SetTitleTexParam((Unk020ffee4) sprite->mUnk_00, GetHighestBit(sprite->mUnk_04 - 1) - 2,
                     GetHighestBit(sprite->mUnk_08 - 1) - 2, sprite->mUnk_0c, params);
    if (sprite->mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) sprite->mUnk_10 >> (4 - (sprite->mUnk_00 == 2));
    }
}

static inline const s32 &TitleMin(const s32 &first, const s32 &second) {
    return first < second ? first : second;
}

static inline const s32 &TitleMax(const s32 &first, const s32 &second) {
    return first < second ? second : first;
}

// Draws a texel rectangle of the texture centred on (x, y).
void func_ov000_02100a5c(Unk02101820B *a, s32 b, s32 c, s32 d, s16 e, s32 f, s32 g, s32 h) {
    f = (f - 0x80000) / 0x80;
    g = -(g - 0x60000) / 0x60;
    s32 k = Abs(((d - b) << 12) / 0x100);
    s32 l = Abs((((s32) e - c) << 12) / 0xc0);
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_16 = (u16) (s16) (f - k) | (u16) (s16) (g + l) << 16;
    reg_G3_VTX_16 = (u16) (s16) h;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f + k) | (u16) (s16) (g + l) << 16;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f + k) | (u16) (s16) (g - l) << 16;
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f - k) | (u16) (s16) (g - l) << 16;
}

void func_ov000_02100910(Unk02101820B *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i) {
    f = (f - 0x80000) / 0x80;
    g = -(g - 0x60000) / 0x60;
    s32 m = Abs((s32) ((_ll_mul(((d - b) << 12) / 0x100, i) + 0x800) >> 12));
    s32 n = Abs((s32) ((_ll_mul((((s32) e - c) << 12) / 0xc0, i) + 0x800) >> 12));
    u32 o = (u16) (s16) (c << 4) << 16;
    u32 p = (u16) (s16) (b << 4);
    reg_G3_TEXCOORD = p | o;
    u32 q = (u16) (s16) (g + n) << 16;
    u32 w = (u16) (s16) (f - m);
    reg_G3_VTX_16 = w | q;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 r = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = r | o;
    u32 t = (u16) (s16) (f + m);
    reg_G3_VTX_XY = t | q;
    u32 u = (u16) (s16) (e << 4) << 16;
    reg_G3_TEXCOORD = r | u;
    u32 v = (u16) (s16) (g - n) << 16;
    reg_G3_VTX_XY = t | v;
    reg_G3_TEXCOORD = p | u;
    reg_G3_VTX_XY = w | v;
}

// A random number below limit, from two steps of the generator.
static inline s32 TitleRandom(Unk020b2bfc *random, u32 limit) {
    u32 high;
    random->mUnk_04 *= 0x5d588b65;
    high = random->mUnk_04;
    random->mUnk_04 *= 0x5d588b65;
    return (u64) ((s64) ((high & 0xffff0000) | (random->mUnk_04 >> 16)) * limit) >> 32;
}

// One intro frame: stars burst out around the pokemonD picture.
void Unk020fdb7cB::func_ov000_021005d0(s32 frame) {
    Unk020b2bfc random;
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
    SetTitleSpriteTexture(&mUnk_1c, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    burstClock = (frame + 300) * (frame + 300) * (frame + 300) / 0x493e0;
    first = (burstClock - 250) / 50;
    star = TitleMax(first, gFirstStarMin);
    work = burstClock / 50;
    for (; star <= work; star++) {
        random.mUnk_00 = star * 130 + 0x10e1;
        random.mUnk_04 = star * 130 + 0x10e1;
        __clear(&position, 12);
        value = TitleRandom(&random, 0x10000);
        axis.x = func_ov000_02100f84(value);
        axis.y = func_ov000_02100f6c(value);
        axis.z = func_020b2bd4(&random, 0x1000) - 0x800;
        VEC_Normalize(&axis, &axis);
        side.y = 0;
        side.x = 0;
        side.z = FIXED12_UNIT;
        VEC_CrossProduct(&axis, &side, &side);
        VEC_Normalize(&side, &side);
        phase = (u32) (burstClock - star * 50 << 12) / 300;
        value = FIXED12_UNIT - phase << 8;
        VEC_MultAdd(_ll_mul(func_ov000_02100f84(phase = phase * 5), value) + 0x800 >> 12, &axis, &position, &position);
        VEC_MultAdd(_ll_mul(func_ov000_02100f6c(phase), value) + 0x800 >> 12, &side, &position, &position);
        if (value < 100000) {
            value = func_ov000_02100f6c((value << 14) / 100000);
        } else {
            value = FIXED12_UNIT;
        }
        kind = func_020b2bd4(&random, 4);
        func_ov000_02100500(kind, position.x, position.y, position.z / 32, value);
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x031f00c0;
    scale = (u32) (frame << 12) / 300;
    scale = FIXED12_UNIT - scale;
    work = FX_Sqrt(FX_Sqrt(FX_Sqrt(FX_Sqrt(scale))));
    scale = _ll_mul(FX_Sqrt(FX_Sqrt(scale)), work) + 0x800 >> 12;
    if (scale > 0) {
        scale = InvertFixed(scale);
    }
    SetTitleSpriteTexture(&mUnk_08, 0x200f0000);
    scale = TitleMin(gIntroScaleMax, scale);
    zoom = scale - FIXED12_UNIT;
    reg_G3_MTX_SCALE = zoom / 4;
    reg_G3_MTX_SCALE = zoom / 8;
    reg_G3_MTX_SCALE = FIXED12_UNIT;
    reg_G3_COLOR = COLOR15_WHITE;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_08.func_ov000_02100b68(0x80000, 0x60000, -4, scale);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// One star in one of four colours; a greater depth draws it smaller.
void Unk020fdb7cB::func_ov000_02100500(s32 kind, s32 x, s32 y, s32 depth, s32 scale) {
    u32 color;
    depth = TitleMax(depth, gStarDepthMin);
    depth = TitleMin(gStarDepthMax, depth);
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
    mUnk_1c.func_ov000_02100b68(x + 0x80000, y + 0x60000, -1, MUL_FIXED12_ROUNDED(perspective, scale));
    reg_G3_END_VTXS = 0;
}

// The scenery, the copyright line and the logo, with a shine that crosses now and then.
void Back::func_ov000_0210021c(s32 frame) {
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = COLOR15_WHITE;
    func_v0(frame);
    SetTitleSpriteTexture(&mUnk_68, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_68.func_ov000_02100c84(0x80000, 0xb0000, -10);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    SetTitleSpriteTexture(&mUnk_18, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_18.func_ov000_02100c84(0x89000, 0x42000, -9);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    SetTitleSpriteTexture(&mUnk_04, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_04.func_ov000_02100c84(0x92000, 0x44000, -10);
    reg_G3_END_VTXS = 0;
    SetTitleSpriteTexture(&mUnk_54, 0x00050000);
    reg_G3_POLYGON_ATTR = 0x211f40c0;
    s32 shineFrames = frame - 0x1c2;
    if ((_u32_div_f(shineFrames, 40) & 15) == 0) {
        reg_G3_BEGIN_VTXS = 1;
        s32 travel = (u32) shineFrames % 40 * 0x2328;
        s32 offsetX = _u32_div_f(travel, 40) - 0x1194;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = (u16) (s16) (offsetX - 0x52c);
        reg_G3_VTX_16 = 0xfff6;
        reg_G3_TEXCOORD = 0x200;
        reg_G3_VTX_XY = (u16) (s16) (offsetX + 0x2d4);
        reg_G3_TEXCOORD = 0x800200;
        reg_G3_VTX_XY = (u16) (s16) (offsetX + 0x52c) | 0x3e800000;
        reg_G3_TEXCOORD = 0x800000;
        reg_G3_VTX_XY = (u16) (s16) (offsetX - 0x2d4) | 0x3e800000;
        reg_G3_END_VTXS = 0;
    }
}

void Land::func_v0(u32 frame) {
    Unk020b2bfc random;
    u32 i;
    s32 drift;
    s32 onidrillFrame;
    s32 angle;
    s32 cosX;
    s32 sinY;
    s32 cosScale;
    SetTitleSpriteTexture(&mUnk_7c, 0x000f0000);
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_7c.func_ov000_02100c84(0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    func_ov000_020ffee4(this, &mUnk_cc, 87, 18,
                        (s16) (FIXED12_UNIT - (func_ov000_02100f84(frame * 8000) + FIXED12_UNIT) / 4));
    func_ov000_020ffee4(this, &mUnk_cc, 216, 34,
                        (s16) (FIXED12_UNIT - (func_ov000_02100f84(frame * 7000) + FIXED12_UNIT) / 4));
    func_ov000_020ffee4(this, &mUnk_e0, 40, 20,
                        (s16) (FIXED12_UNIT - (func_ov000_02100f84(frame * 6000) + FIXED12_UNIT) / 4));
    func_ov000_020ffee4(this, &mUnk_e0, 15, 10,
                        (s16) (FIXED12_UNIT - (func_ov000_02100f84(frame * 5000) + FIXED12_UNIT) / 4));
    func_ov000_020ffee4(this, &mUnk_e0, 240, 15,
                        (s16) (FIXED12_UNIT - (func_ov000_02100f84(frame * 4000) + FIXED12_UNIT) / 4));
    drift = frame * 4;
    random.mUnk_00 = 1;
    random.mUnk_04 = 1;
    for (i = 0; i < 12; i++) {
        s32 cloudKind = func_020b2bd4(&random, 3);
        s32 offsetX = func_020b2bd4(&random, 0x6000);
        s32 phaseOffset = func_020b2bd4(&random, 0x8000);
        func_ov000_020ffcfc(cloudKind, offsetX - 0x3000, (drift + phaseOffset) & 0xfff);
    }
    angle = frame * 48;
    onidrillFrame = (frame >> 3) & 3;
    if (((frame >> 7) & 1) == 0) {
        onidrillFrame = 4;
    }
    cosX = func_ov000_02100f84(angle);
    sinY = func_ov000_02100f6c(angle);
    cosScale = func_ov000_02100f84(angle);
    func_ov000_020ffbf4(onidrillFrame, (_ll_mul(cosX, 0x1770) + 0x800) >> 12, sinY - 0xfa0, -2,
                        (FIXED12_UNIT - cosScale) / 2, ANGLE_QUARTER_TURN);
}

// Draws a sprite at a pixel position with the given alpha, 0x1000 being opaque.
void func_ov000_020ffee4(void *a, Unk02101820B *b, s32 c, s32 d, s16 e) {
    SetTitleSpriteTexture(b, 0x000f0000);
    reg_G3_POLYGON_ATTR = (_s32_div_f(e * 31, FIXED12_UNIT) << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    b->func_ov000_02100c84(c << 12, d << 12, -1);
    reg_G3_END_VTXS = 0;
}

// One cloud; phase sets how far out and how large it is drawn.
void Land::func_ov000_020ffcfc(s32 kind, s16 offsetX, s16 phase) {
    s32 perspective;
    switch (kind) {
        case 0: {
            SetTitleSpriteTexture(&mUnk_90, 0x200f0000);
            break;
        }
        case 1: {
            SetTitleSpriteTexture(&mUnk_a4, 0x200f0000);
            break;
        }
        case 2: {
            SetTitleSpriteTexture(&mUnk_b8, 0x200f0000);
            break;
        }
    }
    perspective = InvertFixed(phase * 8 + FIXED12_UNIT);
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    reg_G3_BEGIN_VTXS = 1;
    s32 baseX = (offsetX << 8) / 2;
    s64 scaledX = (s64) baseX * perspective;
    mUnk_90.func_ov000_02100b68((s32) ((scaledX + 0x800) >> 12) + 0x80000, perspective * 150 + 0x32000,
                                -perspective / 1000 - 1, perspective * 2);
    reg_G3_END_VTXS = 0;
}

// One frame of onidrill1, moved, scaled and turned.
void Land::func_ov000_020ffbf4(s32 frame, s32 x, s32 y, s32 z, s32 scale, s32 angle) {
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x011e00d0;
    SetTitleSpriteTexture(&mUnk_f4, 0x200c0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f84(angle), func_ov000_02100f6c(angle));
    func_ov000_02100910(&mUnk_f4, 0, frame * 36, 36, (frame + 1) * 36, 0x80000, 0x60000, z, scale);
    G3X_InitMtxStack();
}

// Texture coordinate of one corner of the rippling background mesh.
void func_ov000_020ffb78(s32 a, s16 b, s16 c) {
    s32 d = a * 200 + (b + c) * 0x960;
    s32 e = c + 5;
    s32 f = (c << 16) + _s32_div_f((e * func_ov000_02100f6c(d)) << 12, 0x2800);
    s32 g = TitleMin(gWaveTexTMax, f);
    s32 h = (b << 16) + _s32_div_f((e * func_ov000_02100f84(d)) << 12, 0x2800);
    reg_G3_TEXCOORD = (u16) (h << 8 >> 16) | (u16) (g << 8 >> 16) << 16;
}

void Sea::func_v0(u32 frame) {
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
    SetTitleSpriteTexture(&mUnk_7c, 0xf0000);
    reg_G3_POLYGON_ATTR = 0x021f00d0;
    topZ = 0;
    bottomZ = 0;
    startColumn = 0;
    for (row = 0; row < 12; row++) {
        reg_G3_BEGIN_VTXS = 3;
        column = startColumn;
        topBits = (u16) (s16) (((96 - row * 16) << 12) / 96) << 16;
        bottomBits = (u16) (s16) (((96 - (row + 1) * 16) << 12) / 96) << 16;
        do {
            func_ov000_020ffb78(frame, column, row);
            vertex = (u16) (s16) (((column * 16 - 128) << 12) / 128);
            reg_G3_VTX_16 = vertex | topBits;
            reg_G3_VTX_16 = topZ;
            func_ov000_020ffb78(frame, column, row + 1);
            vertex = vertex | bottomBits;
            reg_G3_VTX_16 = vertex;
            reg_G3_VTX_16 = bottomZ;
            column++;
        } while (column < 17);
        reg_G3_END_VTXS = bottomZ;
    }
    SetTitleSpriteTexture(&mUnk_90, 0x200f0000);
    reg_G3_POLYGON_ATTR =
        ((func_ov000_02100f84(frame * 0xfa0) + FIXED12_UNIT) / 2 * 12 / FIXED12_UNIT + 19 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_90.func_ov000_02100c84(0x5e000, 0x55000, -1);
    reg_G3_END_VTXS = 0;
    Unk020b2bfc random(13);
    swimAngle = frame * 16;
    cosine = func_ov000_02100f84(swimAngle);
    func_ov000_020ff448(0, cosine * 2, -func_ov000_02100f6c(swimAngle) / 2, -2, FIXED12_UNIT, ANGLE_QUARTER_TURN);
    for (swimmer = 0; swimmer < 8; swimmer++) {
        randomA = TitleRandom(&random, 0x9c4);
        randomB = TitleRandom(&random, 0x9c4);
        offsetX = func_ov000_02100f6c(swimAngle);
        offsetY = -func_ov000_02100f84(swimAngle) / 2;
        func_ov000_020ff448(1, randomB + offsetX * 2, offsetY + randomA, -1, FIXED12_UNIT, ANGLE_MINUS_QUARTER_TURN);
    }
    bubblePhase = frame * 8;
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    for (bubble = 0; bubble < 32; bubble++) {
        phase = (bubblePhase + func_020b2bd4(&random, 0x8000)) & 0xfff;
        randomA = TitleRandom(&random, 0x1f4000);
        swayAngle = phase * 500;
        bubbleX = randomA + func_ov000_02100f84(swayAngle) * 2;
        randomB = TitleRandom(&random, 0x1f4000);
        bubbleY = randomB + func_ov000_02100f6c(swayAngle) * 2;
        func_ov000_020ff5d8(bubbleX, bubbleY, phase, FIXED12_UNIT - func_020b2bd4(&random, 0x800));
        extraBubble = 0;
        driftAngle = phase * 800;
        for (; extraBubble < func_020b2bd4(&random, 4); extraBubble++) {
            randomA = TitleRandom(&random, 0x40);
            randomB = TitleRandom(&random, 0x40000);
            offsetX = TitleRandom(&random, 0x40000);
            cosine = func_ov000_02100f84(driftAngle);
            sine = func_ov000_02100f6c(driftAngle);
            func_ov000_020ff5d8(bubbleX + offsetX - 0x20000 + cosine * 5, bubbleY + randomB - 0x20000 + sine * 5,
                                phase + randomA - 32, (FIXED12_UNIT - func_020b2bd4(&random, 0x800)) >> 2);
        }
    }
}

// One bubble; phase sets its depth.
void Sea::func_ov000_020ff5d8(s32 x, s32 y, s32 phase, s32 size) {
    s32 perspective = InvertFixed(phase * 8 + FIXED12_UNIT);
    s32 scale = MUL_FIXED12_ROUNDED(perspective, size);
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_a4.mUnk_00, GetHighestBit(mUnk_a4.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_a4.mUnk_08 - 1) - 2, mUnk_a4.mUnk_0c, 0xf);
    if (mUnk_a4.mUnk_10 != -1) {
        s32 shiftReduction = 0;
        if (mUnk_a4.mUnk_00 == 2) {
            shiftReduction = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_a4.mUnk_10 >> (4 - shiftReduction);
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_a4.func_ov000_02100b68(MUL_FIXED12_ROUNDED(x, scale) + 0x28000, MUL_FIXED12_ROUNDED(y, scale) + 0x28000, -3,
                                scale);
    reg_G3_END_VTXS = 0;
}

// One mantain (kind 0) or lovecass, turned by angle.
void Sea::func_ov000_020ff448(s32 kind, s32 x, s32 y, s32 depth, s32 scale, s32 angle) {
    if (y > 0x400) {
        return;
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    if (kind == 0) {
        func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_e0.mUnk_00, GetHighestBit(mUnk_e0.mUnk_04 - 1) - 2,
                                   GetHighestBit(mUnk_e0.mUnk_08 - 1) - 2, mUnk_e0.mUnk_0c, 0xc);
        if (mUnk_e0.mUnk_10 != -1) {
            s32 shiftReduction = 0;
            if (mUnk_e0.mUnk_00 == 2) {
                shiftReduction = 1;
            }
            reg_G3_TEXPLTT_BASE = mUnk_e0.mUnk_10 >> (4 - shiftReduction);
        }
    } else {
        func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_cc.mUnk_00, GetHighestBit(mUnk_cc.mUnk_04 - 1) - 2,
                                   GetHighestBit(mUnk_cc.mUnk_08 - 1) - 2, mUnk_cc.mUnk_0c, 0xc);
        if (mUnk_cc.mUnk_10 != -1) {
            s32 shiftReduction = 0;
            if (mUnk_cc.mUnk_00 == 2) {
                shiftReduction = 1;
            }
            reg_G3_TEXPLTT_BASE = mUnk_cc.mUnk_10 >> (4 - shiftReduction);
        }
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f84(angle), func_ov000_02100f6c(angle));
    reg_G3_BEGIN_VTXS = 1;
    if (kind == 0) {
        mUnk_e0.func_ov000_02100b68(0x80000, 0x60000, depth, scale);
    } else {
        mUnk_cc.func_ov000_02100b68(0x80000, 0x60000, depth, scale);
    }
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

static inline const s32 &HopMin(const s32 &first, const s32 &second) {
    return first < second ? first : second;
}

static inline const s32 &HopMax(const s32 &first, const s32 &second) {
    return first < second ? second : first;
}

void func_ov000_020ff30c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h) {
    s32 s = e;
    s32 t;
    s32 r;
    t = DivideFixed((e & 0xfff) - 0x200, 0xc00);
    e = (e & 0xfffff000) | HopMax(HopMin(gHopPhaseMax, t), gHopPhaseMin);
    *f = a + (s32) ((_ll_mul(c - a, s) + 0x800) >> 12);
    r = (s32) ((_ll_mul((s & 0xfff) << 2, (s & 0xfff) - 0x1000) + 0x800) >> 12) / 0x100;
    *g = b + (r + (s32) ((_ll_mul(d - b, s) + 0x800) >> 12));
    e &= 0xfff;
    if (e < 0x55) {
        *h = 0;
    } else if (e < 0xaa) {
        *h = 1;
    } else if (e < 0x100) {
        *h = 2;
    } else if (e < 0xf00) {
        *h = 3;
    } else if (e < 0xf56) {
        *h = 4;
    } else if (e < 0xfab) {
        *h = 5;
    } else {
        *h = 6;
    }
}

#pragma thumb on

static inline void SetForestTexParam(Unk020ffee4 format, s32 sizeS, s32 sizeT, u32 texOffset, u32 params) {
    reg_G3_TEXIMAGE_PARAM = (sizeT << 23) | ((sizeS << 20) | ((texOffset >> 3) | (format << 26) | 0x40000000)) | params;
}

static inline s32 GetForestSway(s32 angle, s32 swingAngle, s32 divisor) {
    s32 amplitude = (func_ov000_02100f84(angle) + 0x1800) / 3;
    s32 swing = func_ov000_02100f84(swingAngle) + FIXED12_UNIT;
    s32 checkedDivisor = divisor;
    if (checkedDivisor != 0) {
        swing /= checkedDivisor;
    }
    return MUL_FIXED12_ROUNDED(swing, amplitude);
}

void Forest::func_v0(u32 frame) {
    SetForestTexParam((Unk020ffee4) mUnk_7c.mUnk_00, GetHighestBit(mUnk_7c.mUnk_04 - 1) - 2,
                      GetHighestBit(mUnk_7c.mUnk_08 - 1) - 2, mUnk_7c.mUnk_0c, 0x000f0000);
    if (mUnk_7c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_7c.mUnk_10 >> (4 - (mUnk_7c.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_7c.func_ov000_02100c84(0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    s32 scaledFrame = frame * 0x50;
    reg_G3_POLYGON_ATTR = 0x041f00c0;
    reg_G3_MTX_MODE = 2;
    s32 sway = -func_ov000_02100f84(scaledFrame) / 3 + 1000;
    reg_G3_MTX_TRANS = func_ov000_02100f6c(scaledFrame) / 6;
    reg_G3_MTX_TRANS = sway;
    reg_G3_MTX_TRANS = 0;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = FIXED12_UNIT;
    G3_RotZ(func_ov000_02100f6c(scaledFrame), func_ov000_02100f84(scaledFrame));

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_180.mUnk_00, GetHighestBit(mUnk_180.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_180.mUnk_08 - 1) - 2, mUnk_180.mUnk_0c, 0xf);
    if (mUnk_180.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_180.mUnk_10 >> (4 - (mUnk_180.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100a5c(&mUnk_180, 0, 0, 0x20, 0x20, 0x80000, 0x60000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
    sway = GetForestSway(frame * 0x190, frame * 0x7d0, 0x3c);
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_a4.mUnk_00, GetHighestBit(mUnk_a4.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_a4.mUnk_08 - 1) - 2, mUnk_a4.mUnk_0c, 0xf);
    if (mUnk_a4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_a4.mUnk_10 >> (4 - (mUnk_a4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_a4.func_ov000_02100c84(sway * 100 + 0x32000, 0x3a000, -1);
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 0x190 + 100, frame * 0x9c4, 0x3c) / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_b8.mUnk_00, GetHighestBit(mUnk_b8.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_b8.mUnk_08 - 1) - 2, mUnk_b8.mUnk_0c, 0xf);
    if (mUnk_b8.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_b8.mUnk_10 >> (4 - (mUnk_b8.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    sway *= 100;
    mUnk_b8.func_ov000_02100c84(0xca000, sway + 0x50000, -1);
    reg_G3_END_VTXS = 0;

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_cc.mUnk_00, GetHighestBit(mUnk_cc.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_cc.mUnk_08 - 1) - 2, mUnk_cc.mUnk_0c, 0xf);
    if (mUnk_cc.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_cc.mUnk_10 >> (4 - (mUnk_cc.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_cc.func_ov000_02100c84(0x80000, 0x85000, -2);
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 100, frame * 0xfa0, 30) / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_e0.mUnk_00, GetHighestBit(mUnk_e0.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_e0.mUnk_08 - 1) - 2, mUnk_e0.mUnk_0c, 0xf);
    if (mUnk_e0.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_e0.mUnk_10 >> (4 - (mUnk_e0.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    sway *= 100;
    mUnk_e0.func_ov000_02100c84(0xe4000, sway + 0x43000, -3);
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 100 + 25, frame * 0x1194, 30) / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_f4.mUnk_00, GetHighestBit(mUnk_f4.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_f4.mUnk_08 - 1) - 2, mUnk_f4.mUnk_0c, 0xf);
    if (mUnk_f4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_f4.mUnk_10 >> (4 - (mUnk_f4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    sway *= 100;
    mUnk_f4.func_ov000_02100c84(0x24000, sway + 0x3c000, -3);
    reg_G3_END_VTXS = 0;

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_108.mUnk_00, GetHighestBit(mUnk_108.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_108.mUnk_08 - 1) - 2, mUnk_108.mUnk_0c, 0xf);
    if (mUnk_108.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_108.mUnk_10 >> (4 - (mUnk_108.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    sway = GetForestSway(frame * 100, frame * 0x1f40, 50) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xe74);
    reg_G3_MTX_TRANS = (-0x514);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (0xe74);
    reg_G3_MTX_TRANS = (0x514);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 0, 0, 32, 24, 0x1a000, 0x7f000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 5, frame * 0x2134, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xc1c);
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (0xc1c);
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 16, 24, 42, 50, 0x27000, 0x98000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 10, frame * 0x1b58, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 40, 30, 73, 55, 0x43000, 0xa2000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 15, frame * 0x2328, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x7d0);
    reg_G3_MTX_TRANS = (-0xe10);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (0x7d0);
    reg_G3_MTX_TRANS = (0xe10);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 55, 57, 77, 70, 0x4c000, 0xb2000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 20, frame * 0x251c, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x258);
    reg_G3_MTX_TRANS = (-0xed8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (0x258);
    reg_G3_MTX_TRANS = (0xed8);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 95, 61, 119, 72, 0x75000, 0xb5000, -4);
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 25, frame * 0x1770, 150) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (-0xfa0);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0xfa0);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 122, 49, 155, 78, 0x94000, 0xb3000, -4);
    G3X_InitMtxStack();
    reg_G3_END_VTXS = 0;

    sway = GetForestSway(frame * 100 + 5, frame * 0xbb8, 80) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_11c.mUnk_00, GetHighestBit(mUnk_11c.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_11c.mUnk_08 - 1) - 2, mUnk_11c.mUnk_0c, 0xf);
    if (mUnk_11c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_11c.mUnk_10 >> (4 - (mUnk_11c.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (-0xc80);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0xc80);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_11c.func_ov000_02100c84(0xb1000, 0xa5000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 15, frame * 0xbb8, 70) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_130.mUnk_00, GetHighestBit(mUnk_130.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_130.mUnk_08 - 1) - 2, mUnk_130.mUnk_0c, 0xf);
    if (mUnk_130.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_130.mUnk_10 >> (4 - (mUnk_130.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x3e8);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (0x3e8);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_130.func_ov000_02100c84(0x70000, 0x9e000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100, frame * 0xdac, 80) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_144.mUnk_00, GetHighestBit(mUnk_144.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_144.mUnk_08 - 1) - 2, mUnk_144.mUnk_0c, 0xf);
    if (mUnk_144.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_144.mUnk_10 >> (4 - (mUnk_144.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (-0x320);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (0x320);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_144.func_ov000_02100c84(0xc6000, 0x7d000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    sway = GetForestSway(frame * 100 + 25, frame * 0xaf0, 50) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_158.mUnk_00, GetHighestBit(mUnk_158.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_158.mUnk_08 - 1) - 2, mUnk_158.mUnk_0c, 0xf);
    if (mUnk_158.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_158.mUnk_10 >> (4 - (mUnk_158.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(sway), func_ov000_02100f84(sway));
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_158.func_ov000_02100c84(0x35000, 0x70000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    s32 leafTime = frame + 0x9c;
    u32 leafX, leafY;
    s32 amplitudeX = func_ov000_02100f84(leafTime * 200) / 0x100 + 8;
    s32 wave = func_ov000_02100f84(leafTime * 1000);
    leafX = leafTime * 4 + MUL_FIXED12_ROUNDED(wave, amplitudeX);
    s32 amplitudeY = func_ov000_02100f84(leafTime * 200) / 0x80 + 8;
    wave = func_ov000_02100f84(leafTime * 1000);
    leafY = leafTime * 2 + MUL_FIXED12_ROUNDED(wave, amplitudeY);
    leafX = leafX * 10 / 10;
    leafY = leafY * 10 / 10 % 0xc0;
    func_ov000_020fdf3c(leafX & 0xff, leafY, FIXED12_UNIT,
                        (s16) (leafTime * 1000 + func_ov000_02100f6c(leafTime * 1000)));

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_90.mUnk_00, GetHighestBit(mUnk_90.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_90.mUnk_08 - 1) - 2, mUnk_90.mUnk_0c, 0xf);
    if (mUnk_90.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_90.mUnk_10 >> (4 - (mUnk_90.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR =
        (((func_ov000_02100f84(frame * 0x1f40) + FIXED12_UNIT) / 2 * 7) / FIXED12_UNIT + 24) << 16 | 0xc0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = COLOR15_WHITE;
    mUnk_90.func_ov000_02100c84(0x8c000, 0x6e000, -5);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    s32 hopX;
    s32 hopY;
    s32 hopFrame;
    s16 hopTime = frame * 96 + 0xdcc6;
    func_ov000_020ff30c(0xc0, 0x78, 0x40, 96, hopTime, &hopX, &hopY, &hopFrame);
    func_ov000_020fde14((s16) hopX, (s16) hopY, -3, FIXED12_UNIT, (s16) hopFrame, FALSE);
    s16 slowHopTime = scaledFrame + 0xd477;
    func_ov000_020ff30c(0x46, 0x9b, 0xaa, 0xa0, slowHopTime, &hopX, &hopY, &hopFrame);
    func_ov000_020fde14((s16) hopX, (s16) hopY, -3, 0x800, (s16) hopFrame, TRUE);
    slowHopTime = scaledFrame + 0xb3b2;
    func_ov000_020ff30c(0xc0, 0x64, 0x74, 0xa0, slowHopTime, &hopX, &hopY, &hopFrame);
    func_ov000_020fde14((s16) hopX, (s16) hopY, -1, 0x800, (s16) hopFrame, FALSE);
}

#pragma thumb off
#pragma thumb on

// The leaf, turned by angle.
void Forest::func_ov000_020fdf3c(s16 x, s16 y, s32 scale, s32 angle) {
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_TRANS = 0xd0000;
    reg_G3_MTX_TRANS = 0xb0000;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f6c(angle), func_ov000_02100f84(angle));
    reg_G3_MTX_TRANS = 0xfff30000;
    reg_G3_MTX_TRANS = 0xfff50000;
    reg_G3_MTX_TRANS = 0;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_16c.mUnk_00, GetHighestBit(mUnk_16c.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_16c.mUnk_08 - 1) - 2, mUnk_16c.mUnk_0c, 0xf);
    if (mUnk_16c.mUnk_10 != -1) {
        s32 shiftReduction = 0;
        if (mUnk_16c.mUnk_00 == 2) {
            shiftReduction = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_16c.mUnk_10 >> (4 - shiftReduction);
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_16c.func_ov000_02100b68(x << 12, y << 12, (-scale * 5) / FIXED12_UNIT, scale);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

// One of seven manky frames, mirrored when isFlipped.
void Forest::func_ov000_020fde14(s16 x, s16 y, s32 depth, s16 scale, s32 hopFrame, u8 isFlipped) {
    hopFrame = (s16) (6 - hopFrame % 7);
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_194.mUnk_00, GetHighestBit(mUnk_194.mUnk_04 - 1) - 2,
                               GetHighestBit(mUnk_194.mUnk_08 - 1) - 2, mUnk_194.mUnk_0c, 0xf);
    if (mUnk_194.mUnk_10 != -1) {
        s32 shiftReduction = 0;
        if (mUnk_194.mUnk_00 == 2) {
            shiftReduction = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_194.mUnk_10 >> (4 - shiftReduction);
    }
    reg_G3_BEGIN_VTXS = 1;
    if (isFlipped == 0) {
        func_ov000_02100910(&mUnk_194, 0, (s16) (hopFrame * 27), 0x23, (s16) ((hopFrame + 1) * 27), x << 12, y << 12,
                            depth, scale);
    } else {
        func_ov000_02100910(&mUnk_194, 0x23, (s16) (hopFrame * 27), 0, (s16) ((hopFrame + 1) * 27), x << 12, y << 12,
                            depth, scale);
    }
    reg_G3_END_VTXS = 0;
}

UnkStruct_020fdb7c::UnkStruct_020fdb7c()
    : mUnk_08(0), mUnk_0c(0), mUnk_0e(TRUE), mUnk_0f(FALSE), mUnk_14(0), mUnk_18(0), mUnk_1c(FALSE) {
    G3X_InitMtxStack();
    reg_G2_BLDCNT = 0;
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, COLOR15_WHITE, 63, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    mUnk_00 = new Unk020fdb7cB;
    mUnk_04 = (Back *) func_020b20e8(sizeof(Forest));
    new (mUnk_04) Land;
}

UnkStruct_020fdb7c::~UnkStruct_020fdb7c() {
    func_020b20b0(mUnk_04);
    delete mUnk_00;
    QueueCall(gCallQueue, 30);
    QueueCall(gCallQueue, 31);
}

#pragma thumb on

// Advances the cycle, changes scenery and runs the stream.
void UnkStruct_020fdb7c::func_ov000_020fcc28() {
    BOOL changed;
    u32 lastFrames;
    u32 frames;
    s32 starTime;
    s32 lastStarTime;

    if (mUnk_1c != 0) {
        PlaySharedStream(&mUnk_10, 226, 1);
        mUnk_1c = FALSE;
    }
    if (((reg_GX_POWCNT & 0x8000) >> 15) == 0) {
        if (mUnk_0e == 0) {
            changed = TRUE;
        } else {
            changed = FALSE;
        }
    } else {
        changed = mUnk_0e;
    }
    mUnk_0e = ((reg_GX_POWCNT & 0x8000) >> 15) == 0 ? TRUE : FALSE;
    if (changed != 0) {
        mUnk_00->~Unk020fdb7cB();
        new (mUnk_00) Unk020fdb7cB;
        switch (mUnk_0c) {
            case 0:
                new (mUnk_04) Land;
                break;
            case 1:
                new (mUnk_04) Sea;
                break;
            case 2:
                new (mUnk_04) Forest;
                break;
        }
        mUnk_08 = 0;
    }
    s32 isBehind = func_020a5a10(data_020f4fb0, 50);
    lastFrames = mUnk_08;
    mUnk_08 = mUnk_08 + (isBehind != 0 ? 2 : 1);
    if (mUnk_0e != 0) {
        frames = mUnk_08;
        if (frames % 3180 > 132 && frames % 3180 < 300) {
            starTime = (u32) mUnk_08 % 3180 + 300;
            lastStarTime = lastFrames % 3180 + 300;
            if (starTime * starTime * starTime / 300000 / 50 !=
                lastStarTime * lastStarTime * lastStarTime / 300000 / 50) {
                mUnk_20.func_v2(80);
            }
        }
        if (lastFrames % 3180 < 300 && mUnk_08 % 3180 >= 300) {
            func_020a5c0c(gWazaSound, 127);
            PlayWazaSound(gWazaSound, 0x2012);
        }
        if (lastFrames / 3180 != mUnk_08 / 3180) {
            mUnk_00->~Unk020fdb7cB();
            new (mUnk_00) Unk020fdb7cB;
            mUnk_0c = (mUnk_0c + 1) % 3;
            switch (mUnk_0c) {
                case 0:
                    new (mUnk_04) Land;
                    break;
                case 1:
                    new (mUnk_04) Sea;
                    break;
                case 2:
                    new (mUnk_04) Forest;
                    break;
            }
        }
        if (changed != 0 || (lastFrames - 1) / 3180 != (mUnk_08 - 1) / 3180) {
            mUnk_18 = 60;
        }
        if (IsSharedStreamPlaying(&mUnk_10) == 0 && (lastFrames - 1) % 3180 < 360 && (mUnk_08 - 1) % 3180 >= 360) {
            mUnk_1c = TRUE;
            mUnk_18 = 0;
            mUnk_14 = 127;
        }
    } else {
        if (mUnk_0f == 0 && IsSharedStreamPlaying(&mUnk_10) == 0 && mUnk_08 % 3180 > 13) {
            mUnk_1c = TRUE;
            mUnk_18 = 0;
            mUnk_14 = 127;
        }
    }
    if (mUnk_18 != 0) {
        mUnk_18 = mUnk_18 - 1;
        if (mUnk_18 == 0) {
            StopSharedStream(&mUnk_10, 1);
        }
        SetStreamVolume(gStreamSound, mUnk_14 * mUnk_18 / 60);
    } else {
        SetStreamVolume(gStreamSound, mUnk_14);
    }
}

void func_ov000_020fcb50(s32 a, s16 b) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    s32 c = MUL_FIXED12_ROUNDED(b, 31);
    s32 *d = &gFadeAlphaMax;
    if (*d >= c) {
        d = &c;
    }
    s16 e = *d;
    if (e != 0) {
        reg_G3_POLYGON_ATTR = (e << 16) | 0x0a0000c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_COLOR = a ? 0 : COLOR15_WHITE;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0xffec;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    }
}

// In the full cycle: intro, white screen, scenery fading in and at the end out to black; else scenery only.
void UnkStruct_020fdb7c::func_ov000_020fca8c() {
    if (mUnk_0e != 0) {
        u32 frame = mUnk_08 % 0xc6c;
        if (frame < 0x12c) {
            mUnk_00->func_ov000_021005d0(frame);
        } else if (frame < 0x168) {
            func_ov000_020fcb50(0, FIXED12_UNIT);
        } else {
            mUnk_04->func_ov000_0210021c(frame);
            if (frame < 0x5a) {
                func_ov000_020fcb50(1, (s16) (((0x5a - frame) << 12) / 0x5a));
            } else if (frame >= 0x168 && frame < 0x1d6) {
                func_ov000_020fcb50(0, (s16) (((0x1d6 - frame) << 12) / 0x5a));
            } else if (frame >= 0xc12 && frame < 0xc6c) {
                func_ov000_020fcb50(1, (s16) (((frame - 0xc12) << 12) / 0x5a));
            }
        }
    } else {
        mUnk_04->func_ov000_0210021c(mUnk_08);
    }
}

void UnkStruct_020fdb7c::func_ov000_020fca84() {
    mUnk_1c = TRUE;
}

void UnkStruct_020fdb7c::func_ov000_020fca7c(s32 frames) {
    mUnk_0f = TRUE;
    mUnk_18 = frames;
}

s32 UnkStruct_020fdb7c::func_ov000_020fca78() {
    return mUnk_14;
}

void UnkStruct_020fdb7c::func_ov000_020fca74(s32 volume) {
    mUnk_14 = volume;
}

#pragma thumb off
#pragma thumb on
