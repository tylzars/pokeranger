#include "ov010/code_020fa3a0_ov010.h"
#include "main/code_02001184.h"
#include "main/code_020201a8.h"
#include "main/code_020201cc.h"
#include "main/code_020201f0.h"
#include "main/code_02020294.h"
#include "main/code_020202dc.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b46fc.h"
#include "main/code_020b6508.h"
#include "code_020c1f28.h"
#include "vram_bank_display_setup.h"
#include "code_020c4468.h"
#include "code_020c4954.h"
#include "code_020d3510.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_020a2fb4.h"

struct TitleSuffixes {
    const char *mUnk_00[3];
};
#define COPYRIGHT_PAGE_FRAMES 120
#define COPYRIGHT_END_FRAMES 240
#define COPYRIGHT_FADE_FRAMES 40
#define COPYRIGHT_FADE_OUT_FRAME 80

static inline const char *GetTitleSuffix(TitleSuffixes suffixes, s32 index) {
    return suffixes.mUnk_00[index];
}

static inline BOOL IsTitleFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

struct TitleStems {
    const char *mUnk_00[4];
};

struct TitleLoaders {
    void (*mUnk_00[4])(const void *, u32, u32);
};

struct TitleBankFuncs {
    void (*mUnk_00[2][2])(void);
};

static const TitleSuffixes gTitleSuffixes = {{"c", "p", "s"}};
static const TitleLoaders gTitleCharsLoaders = {{LoadBG0CharSub, LoadBG0Char, LoadBG1CharSub, LoadBG1Char}};
static const TitleLoaders gTitlePaletteLoaders = {
    {GXS_LoadBGExtPltt, GX_LoadBGExtPltt, GXS_LoadBGExtPltt, GX_LoadBGExtPltt}};
static const TitleLoaders gTitleScreenLoaders = {{LoadBG0ScrSub, LoadBG0Scr, LoadBG1ScrSub, LoadBG1Scr}};
static const TitleBankFuncs gTitlePlttBankFuncs = {
    {{BeginLoadBGExtPltt, EndLoadBGExtPltt}, {GX_BeginLoadBGExtPltt, GX_EndLoadBGExtPltt}}};
static const TitleStems gTitleStems = {{"pokemonco", "nintendo", "creatures", "hallab"}};

#pragma thumb on

ModeCopyright::ModeCopyright() {
    u32 i;
    u32 kind;
    s32 readOffset = 0;
    s32 charOffset = 0;
    s32 screenOffset = 0;
    s32 unused = 0;
    s32 firstKind = 0;
    u32 size;
    void *data;
    mShownFrames = 0;
    VBlankIntrWait();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= 0xfffeffff;
    VBlankIntrWait();
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    func_0201ef40(&(ModeBank &) *this);
    func_0201f114(&(ModeBank &) *this, 1);
    func_0201f0d4(&(ModeBank &) *this, 16);
    func_0201f074(&(ModeBank &) *this, 4);
    func_0201f034(&(ModeBank &) *this, 128);
    GX_SetGraphicsMode(1, 0, 0);
    reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x84;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x194;
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x84;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x194;
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    VBlankIntrWait();
    i = 0;
    TitleStems stems = gTitleStems;
    TitleLoaders charLoaders = gTitleCharsLoaders;
    TitleLoaders paletteLoaders = gTitlePaletteLoaders;
    TitleLoaders screenLoaders = gTitleScreenLoaders;
    TitleBankFuncs bankFuncs = gTitlePlttBankFuncs;
    char path[0x40];
    FSFile file;
    for (; i < 4; i++) {
        for (kind = firstKind; kind < 3; kind++) {
            TitleSuffixes suffixes = gTitleSuffixes;
            sprintf(path, "/title/%s_%s.dat", stems.mUnk_00[i], GetTitleSuffix(suffixes, kind));
            func_020b46d8(&file, (const char *) path);
            size = ((func_020b4554(&file) >> 2) + 1) << 2;
            data = func_020b20e8(size);
            func_020b44a0(&file, data, readOffset);
            DC_FlushRange(data, size);
            switch (kind) {
                case 0:
                    charLoaders.mUnk_00[i](data, charOffset, size);
                    break;
                case 1:
                    bankFuncs.mUnk_00[i & 1][0]();
                    paletteLoaders.mUnk_00[i](data, (i >> 1) << 13, size);
                    bankFuncs.mUnk_00[i & 1][1]();
                    break;
                case 2:
                    screenLoaders.mUnk_00[i](data, screenOffset, size);
                    break;
            }
            func_020b20b0(data);
            if (IsTitleFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
    }
}

ModeCopyright::~ModeCopyright() {
    func_020b6750(data_020f5008, 26);
    func_020b6750(data_020f5008, 33);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
}

FactoryBase *ModeCopyright::func_v118() {
    u32 phase = mShownFrames % COPYRIGHT_PAGE_FRAMES;
    u32 frames;
    mShownFrames = mShownFrames + 1;
    frames = mShownFrames;
    if (frames >= COPYRIGHT_END_FRAMES) {
        func_020202dc(this, 0);
        func_020201f0(this, 0);
        return data_020f18fc;
    }
    if (frames % COPYRIGHT_PAGE_FRAMES < COPYRIGHT_FADE_FRAMES && (phase == 0 || phase > COPYRIGHT_FADE_OUT_FRAME)) {
        func_020202dc(this, COPYRIGHT_FADE_FRAMES);
        func_02020294(this, COPYRIGHT_FADE_FRAMES);
    } else if (frames % COPYRIGHT_PAGE_FRAMES >= COPYRIGHT_FADE_OUT_FRAME && phase < COPYRIGHT_FADE_OUT_FRAME) {
        if ((frames / COPYRIGHT_PAGE_FRAMES) & 1) {
            func_02020214(this, COPYRIGHT_FADE_FRAMES);
            func_020201f0(this, COPYRIGHT_FADE_FRAMES);
        } else {
            StartMainScreenFadeToWhite(this, COPYRIGHT_FADE_FRAMES);
            StartSubScreenFadeToWhite(this, COPYRIGHT_FADE_FRAMES);
        }
    }
    return NULL;
}

void ModeCopyright::func_v119() {
    if (mShownFrames > 1) {
        GX_DispOn();
        reg_GXS_DB_DISPCNT |= 0x10000;
    }
    if ((mShownFrames / COPYRIGHT_PAGE_FRAMES) & 1) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x200;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x200;
    } else {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    }
}
