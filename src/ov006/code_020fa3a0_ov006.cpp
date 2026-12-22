#include "ov006/code_020fa3a0_ov006.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_02001af4.h"
#include "main/code_0201800c.h"
#include "main/code_02001184.h"
#include "main/code_0206fd84.h"
#include "main/code_020af688.h"
#include "main/code_020b0a74.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b6508.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_020201f0.h"
#include "main/code_02096248.h"
#include "code_020c1f28.h"
#include "code_020c2b08.h"
#include "code_020c39b8.h"
#include "code_020c4954.h"
#include "code_020c5094.h"
#include "code_020c52ec.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_02096af4.h"
#include "main/code_0209b0fc.h"
#include "main/code_020147d4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#define LETTER_INTRO_FADE_FRAME 0x168
#define LETTER_PICTURE_FRAME 0x1a4
#define LETTER_DIM_FRAME 0x258
#define LETTER_SCROLL_FRAME 0x294
#define LETTER_FADE_OUT_FRAME 0xf50
#define LETTER_END_FRAME 0xf8c
#define LETTER_FADE_FRAMES 60

#pragma thumb on

static u16 gLetterPalette[] = {0, 0x7fff, 0x318c, 0x7fff};
static char gLetterPtblDatName[] = "ptbl10x11.dat";
static char gLetterFontDatName[] = "font10x11.dat";
static Unk020ebd00 gLetterFontTable[] = {{0, gLetterFontDatName, gLetterPtblDatName, 10, 14}};
static ModeLetter *gModeLetter;
static s32 gLetterScrollY;

struct LetterBufferRef {
    u8 *mData;
};

struct LetterBuffer {
    LetterBuffer(u8 *a) : mData(a) {}
    ~LetterBuffer() {
        ::operator delete(mData);
    }
    LetterBufferRef Detach() {
        u8 *p = mData;
        mData = NULL;
        LetterBufferRef r;
        r.mData = p;
        return r;
    }

    u8 *mData;
};

static inline void SetLetterTextPixels(ModeLetter *mode, LetterBufferRef ref) {
    u8 *pixels = ref.mData;
    u8 *oldPixels = mode->mTextPixels;
    if (oldPixels != ref.mData) {
        ::operator delete(oldPixels);
        mode->mTextPixels = pixels;
    }
}

static inline BOOL IsLetterFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

ModeLetter::ModeLetter() {
    s32 i;
    mPressFrame = 0;
    mLetterFrames = 0;
    mTextPixels = NULL;
    gModeLetter = this;
    gLetterScrollY = 0;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    func_0201ef40(&(ModeBank &) *this);
    func_0201f114(&(ModeBank &) *this, 2);
    func_0201f074(&(ModeBank &) *this, 4);
    func_0201f0b4(&(ModeBank &) *this, 1);
    func_0201f094(&(ModeBank &) *this, 0x40);
    VBlankIntrWait();
    GX_SetGraphicsMode(1, 0, 1);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    func_020b6714(data_020f5008, 0x28, 3);
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 4;
    reg_G2S_DB_BG0CNT &= ~3;
    func_020b6714(data_020f5008, 0x2c, 1);
    GX_LoadBGPltt(gLetterPalette, 0, 8);
    GXS_LoadBGPltt(gLetterPalette, 0, 8);
    u16 *screen1 = (u16 *) G2_GetBG1ScrPtr();
    u16 *screen0 = (u16 *) G2S_GetBG0ScrPtr();
    for (u32 tile = 0; tile < 0x400; tile++) {
        u16 *source = screen0;
        *screen0++ = tile;
        *screen1++ = *source;
    }
    UnkStruct_020b0a74 messageFiles(0x800);
    u16 *scrollText = (u16 *) func_020b090c(&messageFiles, 0xd00006, 0xd0);
    FSFile textureFile;
    FSFile paletteFile;
    Unk020f4fd0 font;
    Unk02096248 printer;
    func_020965e8(&printer, 0, 0);
    if (font.mUnk_00 == NULL) {
        Unk020ebd00 *fontEntry = gLetterFontTable;
        Unk02096248B *fontData;
        for (i = 0; i < 1; i++) {
            Unk020ebd00 *candidate = &gLetterFontTable[i];
            if (0 == candidate->mUnk_00) {
                fontEntry = candidate;
                break;
            }
        }
        fontData = (Unk02096248B *) ::operator new(12);
        if (fontData != NULL) {
            FSFile file;
            u32 size;
            u8 height = fontEntry->mUnk_0d;
            const char *tableName = fontEntry->mUnk_08;
            const char *fontName = fontEntry->mUnk_04;
            fontData->mUnk_08 = fontEntry->mUnk_0c;
            fontData->mUnk_09 = height;
            func_020b46d8(&file, fontName);
            size = func_020b4554(&file);
            fontData->mUnk_00 = (u8 *) func_020b20e8(size);
            func_020b44a0(&file, fontData->mUnk_00, 0);
            DC_FlushRange(fontData->mUnk_00, size);
            func_020b45b8(&file, tableName);
            size = func_020b4554(&file);
            fontData->mUnk_04 = (u8 *) func_020b20e8(size);
            func_020b44a0(&file, fontData->mUnk_04, 0);
            DC_FlushRange(fontData->mUnk_04, size);
            if (IsLetterFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        font.mUnk_00 = fontData;
    }
    func_02096468(&printer, font.mUnk_00);
    mLineCount = 1;
    for (i = 0; scrollText[i] != 0; i++) {
        if (scrollText[i] == 10) {
            mLineCount++;
        }
    }
    {
        LetterBuffer m((u8 *) func_020b20e8(mLineCount * 0xc00));
        SetLetterTextPixels(this, m.Detach());
    }
    s32 zero = 0;
    for (s32 line = 0; (u32) line < (u32) mLineCount; line++) {
        func_02096610(&printer, 0x20, 3, (u32 *) (mTextPixels + line * 0xc00));
        func_02096524(&printer);
        func_020965f0(&printer, 0x10, zero);
        u16 character;
        while ((character = *scrollText) != 0 && character != 10) {
            func_0209654c(&printer, character);
            scrollText++;
        }
        scrollText++;
    }
    DC_FlushRange(mTextPixels, mLineCount * 0xc00);
    func_02096610(&printer, 0x20, 0x18, (u32 *) G2_GetBG1CharPtr());
    func_02096524(&printer);
    i = 0;
    u16 *introText = (u16 *) func_020b090c(&messageFiles, 0xd00005, 0xd0);
    for (;;) {
        u16 character;
        func_020965f0(&printer, 0x20, i * 24 + 0x40);
        while ((character = *introText) != 0 && character != 10) {
            func_0209654c(&printer, character);
            introText++;
        }
        if (character == 0) {
            break;
        }
        introText++;
        i++;
    }
    func_020b46d8(&textureFile, "/letter/letter_t.dat");
    u8 *data = (u8 *) func_020b20e8(((func_020b4554(&textureFile) >> 2) + 1) << 2);
    func_020b44a0(&textureFile, data, 0);
    DC_FlushRange(data, func_020b4554(&textureFile));
    GX_BeginLoadTex();
    GX_LoadTex(data, 0, func_020b4554(&textureFile));
    GX_EndLoadTex();
    ::operator delete(data);
    func_020b46d8(&paletteFile, "/letter/letter_p.dat");
    data = (u8 *) func_020b20e8(((func_020b4554(&paletteFile) >> 2) + 1) << 2);
    func_020b44a0(&paletteFile, data, 0);
    DC_FlushRange(data, func_020b4554(&paletteFile));
    GX_BeginLoadTexPltt();
    func_020c5548(data, 0, func_020b4554(&paletteFile));
    func_020c54f0();
    ::operator delete(data);
    if (IsLetterFileOpen(&paletteFile) != 0) {
        FS_CloseFile(&paletteFile);
    }
    if (IsLetterFileOpen(&textureFile) != 0) {
        FS_CloseFile(&textureFile);
    }
    func_020202dc(this, LETTER_FADE_FRAMES);
    func_02020294(this, LETTER_FADE_FRAMES);
    func_020b1074(1, ModeLetterVBlank);
    VBlankIntrWait();
    GX_DispOn();
    reg_GXS_DB_DISPCNT |= 0x10000;
}

ModeLetter::~ModeLetter() {
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
    func_020b6750(data_020f5008, 26);
    func_020b6750(data_020f5008, 33);
    func_020b1074(1, NULL);
    func_020b1074(1, NULL);
    gModeLetter = NULL;
    ::operator delete(mTextPixels);
}

FactoryBase *ModeLetter::func_v118() {
    u32 oldFrames = mLetterFrames++;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4001) != 0) {
        mPressFrame = mLetterFrames;
    }
    if (mLetterFrames >= LETTER_SCROLL_FRAME && mLetterFrames < LETTER_FADE_OUT_FRAME && mPressFrame != 0) {
        if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4001) != 0) {
            mLetterFrames += 4;
        }
    }
    if (mLetterFrames > LETTER_END_FRAME) {
        func_020180f0(data_020f18ac);
        return data_020f18f0;
    }
    if (mLetterFrames >= LETTER_PICTURE_FRAME && oldFrames < LETTER_PICTURE_FRAME) {
        func_v84(0x331032, 0x28);
        u16 *pixel = (u16 *) G2_GetBG1CharPtr();
        for (u32 i = 0; i < 0x3000; i++) {
            *pixel++ = 0;
        }
    }
    if ((oldFrames == 0 && mLetterFrames != 0) ||
        (oldFrames <= LETTER_PICTURE_FRAME && mLetterFrames > LETTER_PICTURE_FRAME)) {
        func_020202dc(this, LETTER_FADE_FRAMES);
        func_02020294(this, LETTER_FADE_FRAMES);
    } else if ((oldFrames <= LETTER_FADE_OUT_FRAME && mLetterFrames > LETTER_FADE_OUT_FRAME) ||
               (oldFrames <= LETTER_INTRO_FADE_FRAME && mLetterFrames > LETTER_INTRO_FADE_FRAME)) {
        func_02020214(this, LETTER_FADE_FRAMES);
        func_020201f0(this, LETTER_FADE_FRAMES);
    }
    if (mLetterFrames >= LETTER_SCROLL_FRAME) {
        u32 textHeight = mLineCount * 24 + 0xc0;
        u32 scroll = textHeight * (mLetterFrames - LETTER_SCROLL_FRAME) / 0xcf8;
        gLetterScrollY = scroll;
        if (scroll <= textHeight + 0xc0) {
            textHeight -= 0xc0;
            if (scroll < textHeight) {
                s32 x = (((s32) scroll / 8) << 11) / 2;
                s32 y = ((((s32) scroll + 0xc0) / 8) << 11) / 2;
                func_020c4b5c(mTextPixels + x, y & 0x7fff, 0x400);
            } else {
                u8 *blank = (u8 *) func_020b20e8(0x400);
                for (u32 i = 0; i < 0x400; i++) {
                    blank[i] = 0;
                }
                DC_FlushRange(blank, 0x400);
                func_020c4b5c(blank, ((((gLetterScrollY + 0xc0) / 8) << 11) / 2) & 0x7fff, 0x400);
                func_020b20b0(blank);
            }
        }
        s32 scrollY = gLetterScrollY;
        if (scrollY >= 0xc0) {
            s32 x = (((scrollY - 0xc0) / 8 << 11)) / 2;
            s32 y = ((scrollY / 8) << 11) / 2;
            func_020c4bc4(mTextPixels + x, y & 0x7fff, 0x400);
        }
    }
    return NULL;
}

void ModeLetter::func_v119() {
    if (mLetterFrames >= LETTER_END_FRAME) {
        return;
    }
    {
        if (mLetterFrames >= LETTER_PICTURE_FRAME) {
            if (mLetterFrames < LETTER_DIM_FRAME) {
                reg_G3_COLOR = 0x7fff;
            } else if (mLetterFrames < LETTER_SCROLL_FRAME) {
                s32 dimFrames = mLetterFrames - LETTER_DIM_FRAME;
                s32 redGreen = 31 - dimFrames * 11 / 60;
                s32 blue = 31 - dimFrames * 21 / 60;
                reg_G3_COLOR = (u16) ((blue << 10) | (redGreen | (redGreen << 5)));
            } else {
                reg_G3_COLOR = 0x2a94;
            }
            G3X_InitMtxStack();
            reg_G3_TEXIMAGE_PARAM = 0x4e4f0000;
            reg_G3_TEXPLTT_BASE = 0;
            reg_G3_POLYGON_ATTR = 0x1f00c0;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_16 = 0x0955f800;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x800;
            reg_G3_VTX_XY = 0x09550800;
            reg_G3_TEXCOORD = 0x07000800;
            reg_G3_VTX_XY = 0xf6ab0800;
            reg_G3_TEXCOORD = 0x07000000;
            reg_G3_VTX_XY = 0xf6abf800;
            reg_G3_END_VTXS = 0;
        }
        u32 frames = mLetterFrames;
        if (frames < 60) {
            reg_G2_BG1CNT |= 0x40;
            u32 mosaic = (60 - frames) * 15 / 60;
            ((vu8 *) &reg_G2_MOSAIC)[0] = mosaic | (mosaic << 4);
        } else {
            reg_G2_BG1CNT &= ~0x40;
            ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
        }
    }
}

void ModeLetterVBlank() {
    reg_G2_BG1OFS = (gLetterScrollY << 16) & 0x1ff0000;
    reg_G2S_DB_BG0OFS = ((gLetterScrollY - 0xc0) << 16) & 0x1ff0000;
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}
