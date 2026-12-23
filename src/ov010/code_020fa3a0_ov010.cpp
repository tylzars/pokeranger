#include "ov010/code_020fa3a0_ov010.h"
#include "main/code_02001184.h"
#include "main/code_0201f8d4.h"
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
#define TITLE_KIND_CHARS 0
#define TITLE_KIND_PALETTE 1
#define TITLE_KIND_SCREEN_MAP 2
#define TITLE_KIND_COUNT 3
#include "main/code_0209b2f0.h"

struct TitleSuffixes {
    const char *mSuffixes[3];
};
#define COPYRIGHT_PAGE_FRAMES 120
#define COPYRIGHT_END_FRAMES 240
#define COPYRIGHT_FADE_FRAMES 40
#define COPYRIGHT_FADE_OUT_FRAME 80

static inline const char *GetTitleSuffix(TitleSuffixes suffixes, s32 index) {
    return suffixes.mSuffixes[index];
}

struct TitleStems {
    const char *mStems[4];
};

struct TitleLoaders {
    void (*mUploaders[4])(const void *, u32, u32);
};

struct TitleBankFuncs {
    void (*mBankFuncs[2][2])(void);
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

// Sets up both screens and loads the tiles, palette and screen map of each company logo.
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
    QueueClearVideoMemory(*this);
    SetBgBank(*this, 1);
    SetBgExtPlttBank(*this, 16);
    SetSubBgBank(*this, 4);
    SetSubBgExtPlttBank(*this, 128);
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
    CompressibleFile file;
    for (; i < 4; i++) {
        for (kind = firstKind; kind < TITLE_KIND_COUNT; kind++) {
            TitleSuffixes suffixes = gTitleSuffixes;
            sprintf(path, "/title/%s_%s.dat", stems.mStems[i], GetTitleSuffix(suffixes, kind));
            InitAndOpenFile(&file, path);
            size = ((GetFileDataSize(&file) >> 2) + 1) << 2;
            data = AllocBlock(size);
            ReadFileData(&file, data, readOffset);
            DC_FlushRange(data, size);
            switch (kind) {
                case TITLE_KIND_CHARS:
                    charLoaders.mUploaders[i](data, charOffset, size);
                    break;
                case TITLE_KIND_PALETTE:
                    bankFuncs.mBankFuncs[i & 1][0]();
                    paletteLoaders.mUploaders[i](data, (i >> 1) << 13, size);
                    bankFuncs.mBankFuncs[i & 1][1]();
                    break;
                case TITLE_KIND_SCREEN_MAP:
                    screenLoaders.mUploaders[i](data, screenOffset, size);
                    break;
            }
            FreeBlock(data);
            if (IsFileOpen(&file) != FALSE) {
                FS_CloseFile(&file);
            }
        }
    }
}

ModeCopyright::~ModeCopyright() {
    QueueCall(gCallQueue, QUEUED_CALL_DISABLE_MAIN_BG_BANKS);
    QueueCall(gCallQueue, QUEUED_CALL_DISABLE_SUB_BG_BANKS);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
}

FactoryBase *ModeCopyright::UpdateMode() {
    u32 phase = mShownFrames % COPYRIGHT_PAGE_FRAMES;
    u32 frames;
    mShownFrames = mShownFrames + 1;
    frames = mShownFrames;
    if (frames >= COPYRIGHT_END_FRAMES) {
        FadeInMainScreen(this, 0);
        StartSubFadeToBlack(this, 0);
        return gFactoryModeTitle;
    }
    if (frames % COPYRIGHT_PAGE_FRAMES < COPYRIGHT_FADE_FRAMES && (phase == 0 || phase > COPYRIGHT_FADE_OUT_FRAME)) {
        FadeInMainScreen(this, COPYRIGHT_FADE_FRAMES);
        FadeInSubScreen(this, COPYRIGHT_FADE_FRAMES);
    } else if (frames % COPYRIGHT_PAGE_FRAMES >= COPYRIGHT_FADE_OUT_FRAME && phase < COPYRIGHT_FADE_OUT_FRAME) {
        if ((frames / COPYRIGHT_PAGE_FRAMES) & 1) {
            StartMainFadeToBlack(this, COPYRIGHT_FADE_FRAMES);
            StartSubFadeToBlack(this, COPYRIGHT_FADE_FRAMES);
        } else {
            StartMainScreenFadeToWhite(this, COPYRIGHT_FADE_FRAMES);
            StartSubScreenFadeToWhite(this, COPYRIGHT_FADE_FRAMES);
        }
    }
    return NULL;
}

void ModeCopyright::DrawMode() {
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
