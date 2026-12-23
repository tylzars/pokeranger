#include "ov008/code_020fa3a0_ov008.h"
#include "ov008/code_020fbe64.h"
#include "main/code_02006e80.h"
#include "main/code_02001af4.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
#include "main/code_02096248.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_02096af4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6508.h"
#include "main/code_020d93b4.h"
#include "main/code_020dac8c.h"
#include "code_020c1f28.h"
#include "code_020c39b8.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "code_020c52ec.h"
#include "display_blend_affine_setup.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_020aef18.h"
#include "code_020c1734.h"
#include "code_020c5094.h"

extern s16 gSinCosTable[];

static ModeStaffroll *gModeStaffroll;

static char gStaffrollPtblDatName[] = "ptbl10x11.dat";
static char gStaffrollFontDatName[] = "font10x11.dat";
static UnkStruct_020e89dc gStaffrollFontTable[1] = {{0, gStaffrollFontDatName, gStaffrollPtblDatName, 10, 14}};
// Frames of the staff roll at which each part begins
#define STAFFROLL_SCROLL_FRAME 240
#define STAFFROLL_BACK_FRAME 540
#define STAFFROLL_END_FRAME 0x1860
#define STAFFROLL_FADE_OUT_FRAME 0x1a4e
#define STAFFROLL_EXIT_FRAME 0x1a8a
// Frames each back picture is shown for, and how many there are
#define STAFFROLL_BACK_FRAME_COUNT 475
#define STAFFROLL_BACK_COUNT 12

#pragma thumb off

static inline s32 IsStaffrollFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *LoadStaffrollFont() {
    CompressibleFile file;
    u32 size;
    const char *widthName;
    const char *glyphName;
    Unk020f4fd0 *holder;
    UnkStruct_020e89dc *fontEntry;
    s32 i;
    FontData *fontData;
    holder = data_020f4fd0;
    if (holder->mUnk_00 == 0) {
        fontEntry = gStaffrollFontTable;
        for (i = 0; i < 1; i++) {
            if (gStaffrollFontTable[i].mUnk_00 == 0) {
                fontEntry = &gStaffrollFontTable[i];
                break;
            }
        }
        fontData = new FontData;
        if (fontData != 0) {
            u8 b = fontEntry->mUnk_0d;
            widthName = fontEntry->mUnk_08;
            glyphName = fontEntry->mUnk_04;
            fontData->mCellWidth = fontEntry->mUnk_0c;
            fontData->mGlyphHeight = b;
            InitAndOpenFile(&file, glyphName);
            size = GetFileDataSize(&file);
            fontData->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, fontData->mGlyphs, 0);
            DC_FlushRange(fontData->mGlyphs, size);
            OpenCompressibleFile(&file, widthName);
            size = GetFileDataSize(&file);
            fontData->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, fontData->mWidths, 0);
            DC_FlushRange(fontData->mWidths, size);
            if (IsStaffrollFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mUnk_00 = fontData;
    }
    return holder;
}

static inline u32 GetStaffrollFileSize(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}

static inline u32 GetStaffrollPaddedSize(CompressibleFile *file, s32 count) {
    return RoundUpToWord(GetFileDataSize(file)) * count;
}

static inline void SetStaffrollEndPointer(void **slot, Unk020fb0c0A ref) {
    void *end = ref.mUnk_00;
    void *oldEnd = *slot;
    if (oldEnd != ref.mUnk_00) {
        if (oldEnd != 0) {
            ::operator delete(oldEnd);
        }
        *slot = end;
    }
}

static inline void EnableStaffrollInput(Unk02001af4 *input) {
    input->mDisabled = 0;
    input->mKeysDisabled = input->mDisabled;
}

static inline void PrintStaffrollChar(TextPrinter *printer, u32 character) {
    if (character == 94) {
        character = 0x1a9;
    }
    PrintChar(printer, (u16) character);
}

ModeStaffroll::ModeStaffroll() {
    Unk020fc4f4G m[3];
    u32 *data;
    void *nameData;
    u16 **postTable;
    u16 **nameTable;
    u32 n;
    u32 i;
    u32 j;
    u32 k;
    s32 outlineX;
    s32 outlineY;
    s32 sine;
    s32 cosine;
    s32 w;
    s32 partWidth;
    s32 glyphCount;
    s16 x;
    s16 y;
    s16 z;
    u16 charCode;
    mStaffrollFrames = 0;
    mStaffrollEnd = 0;
    mBacks.mUnk_00 = 0;
    Unk020a9b4cA *backs = &mBacks;
    backs->mUnk_04 = 0;
    backs->mUnk_08 = 0;
    mBottomOam = (Unk020fa8b0A *) AllocBlock(0x400);
    mTopOam = (Unk020fa8b0A *) AllocBlock(0x400);
    gModeStaffroll = this;
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    func_0201ef40(*this);
    func_0201f114(*this, 4);
    func_0201f0f4(*this, 2);
    func_0201f054(*this, 8);
    func_0201f0b4(*this, 1);
    func_0201f094(*this, 16);
    GX_SetGraphicsMode(1, 0, 1);
    QueueCallOneArg(gCallQueue, 50, 0x00200010);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x00200010;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x84;
    reg_G2_BG0CNT = reg_G2_BG0CNT & ~3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~0xe000;
    data = (u32 *) AllocBlock(0x9880);
    Unk020f4fd0 fontHolder;
    TextPrinter printer;
    DataFile dataFile;
    u32 glyphPixels[32];
    CompressibleFile frameFile;
    CompressibleFile framePlttFile;
    CompressibleFile nameFile;
    Unk020f4fd0 *defaultFont = LoadStaffrollFont();
    SetTextFont(&printer, defaultFont->mUnk_00);
    for (i = 0; i < 0x131; i++) {
        SetTextBuffer(&printer, 1, 2, data + i * 32);
        ClearTextBuffer(&printer);
        SetTextPos(&printer, 1, 1);
        PrintStaffrollChar(&printer, i + 32);
        SetTextBuffer(&printer, 1, 2, glyphPixels);
        ClearTextBuffer(&printer);
        for (j = 0; j < 32; j++) {
            s32 t = (s32) ((j << 12) & 0xffff) >> 4;
            outlineX = gSinCosTable[t * 2 + 1];
            outlineY = gSinCosTable[t * 2];
            if (outlineX > 0x800) {
                outlineX = 1;
            } else if (outlineX < -0x800) {
                outlineX = -1;
            } else {
                outlineX = 0;
            }
            if (outlineY > 0x800) {
                outlineY = 1;
            } else if (outlineY < -0x800) {
                outlineY = -1;
            } else {
                outlineY = 0;
            }
            SetTextPos(&printer, outlineX + 1, outlineY + 1);
            PrintStaffrollChar(&printer, i + 32);
            for (k = 0; k < 128; k++) {
                ((u8(*)[128]) data)[i][k] |= (((u8 *) glyphPixels)[k] << 1) & 0xff;
            }
        }
    }
    DC_FlushRange(data, 0x9880);
    GX_LoadOBJ(data, 0, 0x9880);
    GXS_LoadOBJ(data, 0, 0x9880);
    FreeBlock(data);
    u16 palette[4] = {0, 0x7fff, 0x318c, 0x7fff};
    QueueCallThreeArgs(gCallQueue, 55, (s32) palette, 0, 8);
    QueueCallThreeArgs(gCallQueue, 104, (s32) palette, 0, 8);
    for (i = 0; i < 128; i += 4) {
        s32 t = (s32) (i << 9) >> 4;
        sine = gSinCosTable[t * 2];
        cosine = gSinCosTable[t * 2 + 1];
        s32 scaledCos = cosine >> 4;
        s32 negatedSin = -sine >> 4;
        s32 scaledSin = sine >> 4;
        Unk020fa8b0A *o = mBottomOam + i;
        o[0].mUnk_06 = scaledCos;
        o[1].mUnk_06 = negatedSin;
        o[2].mUnk_06 = scaledSin;
        o[3].mUnk_06 = scaledCos;
        o = mTopOam + i;
        o[0].mUnk_06 = scaledCos;
        o[1].mUnk_06 = negatedSin;
        o[2].mUnk_06 = scaledSin;
        o[3].mUnk_06 = scaledCos;
    }
    VBlankIntrWait();
    InitAndOpenFile(&frameFile, "/staffroll/staffroll_frame_t");
    data = (u32 *) AllocBlock(GetStaffrollFileSize(&frameFile, 1));
    ReadFileData(&frameFile, data, 0);
    DC_FlushRange(data, GetFileDataSize(&frameFile));
    GX_BeginLoadTex();
    GX_LoadTex(data, 0, GetFileDataSize(&frameFile));
    GX_EndLoadTex();
    FreeBlock(data);
    InitAndOpenFile(&framePlttFile, "/staffroll/staffroll_frame_p");
    data = (u32 *) AllocBlock(GetStaffrollPaddedSize(&framePlttFile, 1));
    ReadFileData(&framePlttFile, data, 0);
    DC_FlushRange(data, GetFileDataSize(&framePlttFile));
    GX_BeginLoadTexPltt();
    LoadTexPltt(data, 0, RoundUpToWord(GetFileDataSize(&framePlttFile)));
    EndLoadTexPltt();
    FreeBlock(data);
    if (IsStaffrollFileOpen(&framePlttFile) != 0) {
        FS_CloseFile(&framePlttFile);
    }
    if (IsStaffrollFileOpen(&frameFile) != 0) {
        FS_CloseFile(&frameFile);
    }
    InitAndOpenFile(&nameFile, "/staffroll/staffroll_name");
    nameData = AllocBlock(GetStaffrollFileSize(&nameFile, 1));
    ReadFileData(&nameFile, nameData, 0);
    n = GetFileDataSize(&nameFile);
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, nameData, n);
    postTable = (u16 **) FindDataFileEntry(&dataFile, "table_post");
    nameTable = (u16 **) FindDataFileEntry(&dataFile, "table_name");
    glyphCount = 0;
    i = 0;
    while (postTable[i] != 0 && *postTable[i] != 0) {
        u16 *p = postTable[i];
        for (j = 0; p[j] != 0; j++) {
            if (p[j] != 32) {
                glyphCount++;
            }
        }
        p = nameTable[i];
        for (j = 0; p[j] != 0; j++) {
            if (p[j] != 32 && p[j] != 10) {
                glyphCount++;
            }
        }
        i++;
    }
    mGlyphCount = glyphCount;
    mGlyphs = (StaffrollGlyph *) __cxa_vec_new(glyphCount, 0x24, 0, (void (*)(void *)) ConstructStaffrollGlyph, 0);
    k = 0;
    y = 0;
    i = 0;
    while (postTable[i] != 0 && *postTable[i] != 0) {
        w = 0;
        for (j = 0; postTable[i][j] != 0; j++) {
            w += GetGlyphWidth(&printer, postTable[i][j]) + 1;
        }
        x = (256 - w) / 2;
        for (j = 0; postTable[i][j] != 0; j++) {
            charCode = postTable[i][j];
            if (charCode != 32 && charCode != 95) {
                u8 isPinned = 1;
                if ((postTable + i)[1] != 0 && *(postTable + i)[1] != 0) {
                    isPinned = 0;
                }
                StaffrollGlyph *o = &mGlyphs[k++];
                if (charCode == 95) {
                    charCode = 32;
                }
                new (o) StaffrollGlyph(x, y, charCode, isPinned);
                x += GetGlyphWidth(&printer, charCode) + 1;
            } else {
                x += 10;
            }
        }
        u16 *p = nameTable[i];
        y += 30;
        while (*p != 0) {
            partWidth = 0;
            for (j = 0; p[j] != 10 && p[j] != 32 && p[j] != 0; j++) {
                partWidth += GetGlyphWidth(&printer, p[j]) + 1;
            }
            if (p[j] == 32) {
                z = 123 - partWidth;
                for (j = 0; p[j] != 32; j++) {
                    charCode = p[j];
                    StaffrollGlyph *o = &mGlyphs[k++];
                    if (charCode == 95) {
                        charCode = 32;
                    }
                    new (o) StaffrollGlyph(z, y, charCode, 0);
                    z += GetGlyphWidth(&printer, charCode) + 1;
                }
                p = p + (j + 1);
                x = 133;
            } else {
                x = (256 - partWidth) / 2;
            }
            for (j = 0; p[j] != 10 && p[j] != 0; j++) {
                charCode = p[j];
                StaffrollGlyph *o = &mGlyphs[k++];
                if (charCode == 95) {
                    charCode = 32;
                }
                new (o) StaffrollGlyph(x, y, charCode, 0);
                x += GetGlyphWidth(&printer, charCode) + 1;
            }
            while (*p != 10 && *p != 0) {
                p++;
            }
            while (*p == 10) {
                y += 24;
                p++;
            }
        }
        y += 88;
        i++;
    }
    mTextHeight = y;
    FreeBlock(nameData);
    if (IsStaffrollFileOpen(&nameFile) != 0) {
        FS_CloseFile(&nameFile);
    }
    m[1] = *(Unk020fc4f4G *) __clear(&m[0], 1);
    n = mBacks.mUnk_04;
    if (n < STAFFROLL_BACK_COUNT) {
        func_ov008_020fc510(&mBacks, STAFFROLL_BACK_COUNT - n, m[1]);
    } else if (n > STAFFROLL_BACK_COUNT) {
        __clear(&m[2], 1);
        mBacks.mUnk_04 = mBacks.mUnk_04 - (n - STAFFROLL_BACK_COUNT);
    }
    for (i = 0; i < STAFFROLL_BACK_COUNT; i++) {
        StaffrollBack *q = new StaffrollBack;
        if (q != 0) {
            q = InitStaffrollBack(q, i);
        }
        mBacks.mUnk_00[i] = (Com *) q;
    }
    VBlankIntrWait();
    GX_DispOn();
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT | 0x10000;
    G3X_InitMtxStack();
    G2x_SetBlendBrightnessExt_(&reg_G2_BLDCNT, 1, 2, 25, 10, 0);
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 0, 0x7fff, 0, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    {
        void *q = ::operator new(1);
        if (q != 0) {
            q = InitStaffrollEnd(q);
        }
        Unk020fb0c0B h(q);
        SetStaffrollEndPointer(&mStaffrollEnd, h.func_release());
    }
    FadeInMainScreen(this, 60);
    FadeInSubScreen(this, 60);
    SetIntrHandler(1, ModeStaffrollVBlank);
    UpdateInputStateEmpty(&gInputMgr->mUnk_1c);
    EnableStaffrollInput(&gInputMgr->mUnk_1c);
}

ModeStaffroll::~ModeStaffroll() {
    u32 i;
    StaffrollBack *e;
    for (i = 0; i < STAFFROLL_BACK_COUNT; i++) {
        e = (StaffrollBack *) mBacks.mUnk_00[i];
        if (e != 0) {
            func_ov008_020fc560(&e->mPalette);
            func_ov008_020fc560(&e->mScreenMap);
            func_ov008_020fc560(&e->mChars);
            ::operator delete(e);
        }
    }
    FreeBlock(mBottomOam);
    FreeBlock(mTopOam);
    FreeBlock(mGlyphs);
    QueueCall(gCallQueue, 27);
    QueueCall(gCallQueue, 26);
    QueueCall(gCallQueue, 34);
    QueueCall(gCallQueue, 30);
    QueueCall(gCallQueue, 31);
    StopSoundSeq(gSound, 0);
    SetIntrHandler(1, 0);
    gModeStaffroll = 0;
    mBacks.func_t0();
    if (mStaffrollEnd != 0) {
        ::operator delete(mStaffrollEnd);
    }
}

FactoryBase *ModeStaffroll::func_v118() {
    Unk02001af4 *input;
    s32 scrollY;
    s32 loudness;
    s32 touchX;
    u32 i;
    s32 touchY;
    s32 micStrength;
    u32 isPressed;
    bool isHeld;
    u32 prevFrames = mStaffrollFrames;
    u32 frames;
    mStaffrollFrames = prevFrames + 1;
    frames = mStaffrollFrames;
    if (prevFrames < 120 && frames >= 120) {
        func_v84(0x441049, 0);
    }
    if (mStaffrollFrames >= STAFFROLL_SCROLL_FRAME && mStaffrollFrames < STAFFROLL_END_FRAME) {
        input = &gInputMgr->mUnk_1c;
        scrollY = MUL_FIXED12_ROUNDED(mTextHeight + 0x180,
                                      DivideFixed((mStaffrollFrames - STAFFROLL_SCROLL_FRAME) << 12, 0x01770000));
        for (loudness = 100; loudness > 0; loudness--) {
            if (IsMicrophoneLoud(gMicrophoneHistory, loudness) != 0) {
                break;
            }
        }
        micStrength = (loudness << 12) / 100;
        isPressed = GetPressedKeys(input) != 0;
        isHeld = GetHeldKeys(input) != 0;
        if (mStaffrollFrames > 0x17e8) {
            isPressed = 0;
            micStrength = 0;
        }
        touchY = input->mTouchY + (scrollY - 192);
        touchX = input->mTouchX;
        for (i = 0; i < mGlyphCount; i++) {
            UpdateStaffrollGlyph(&mGlyphs[i], touchX, touchY, isPressed, isHeld, 128, scrollY - 96, micStrength);
        }
    }
    if (mStaffrollFrames == STAFFROLL_FADE_OUT_FRAME) {
        StartMainFadeToBlack(this, 60);
        StartSubFadeToBlack(this, 60);
    }
    return mStaffrollFrames >= STAFFROLL_EXIT_FRAME ? data_020f18d8 : 0;
}

void ModeStaffroll::func_v119() {
    u32 backFrames;
    u32 alpha;
    u32 frames = mStaffrollFrames;
    if (frames < STAFFROLL_END_FRAME) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        QueueCallOneArg(gCallQueue, 40, 19);
        QueueCallOneArg(gCallQueue, 44, 16);
        frames = mStaffrollFrames;
    }
    if (frames >= STAFFROLL_BACK_FRAME && frames < STAFFROLL_END_FRAME) {
        G3X_InitMtxStack();
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        reg_G3_COLOR = 0;
        reg_G3_TEXIMAGE_PARAM = 0x7ad00000;
        reg_G3_TEXPLTT_BASE = 0;
        reg_G3_POLYGON_ATTR = 0x001f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_TEXCOORD = 0x1000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_TEXCOORD = 0x0c001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = 0x0c000000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
        alpha = (mStaffrollFrames - STAFFROLL_BACK_FRAME) % STAFFROLL_BACK_FRAME_COUNT;
        alpha = alpha > 0x1bd ? ((alpha - 0x1bd) * 31) / 30 : (alpha >= 30 ? 0 : 31 - (alpha * 31) / 30);
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x010000c0 | (alpha << 16);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
    if (mStaffrollFrames >= STAFFROLL_BACK_FRAME && mStaffrollFrames < STAFFROLL_END_FRAME) {
        backFrames = mStaffrollFrames - STAFFROLL_BACK_FRAME;
        if (backFrames % STAFFROLL_BACK_FRAME_COUNT == 0) {
            QueueStaffrollBack((StaffrollBack *) mBacks.mUnk_00[backFrames / STAFFROLL_BACK_FRAME_COUNT]);
        }
    }
    if (mStaffrollFrames >= STAFFROLL_END_FRAME && mStaffrollFrames < STAFFROLL_EXIT_FRAME) {
        reg_G2_BLDCNT = 0;
        QueueCallOneArg(gCallQueue, 40, 1);
        DrawStaffrollEnd(mStaffrollEnd, mStaffrollFrames - STAFFROLL_END_FRAME);
    }
}

s32 StaffrollGlyph::GetDrawX() {
    return mX + (mOffsetX >> 12);
}

s32 StaffrollGlyph::GetDrawY() {
    return mY + (mOffsetY >> 12);
}

void Unk020fa8b0A::func_ov008_020fa8b0(s16 b, s16 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l) {
    if (g == 0x100 || g == 0x300) {
        if (e == 3) {
            mUnk_00 = g | ((h | ((((c & 0xff) | (l << 25)) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        } else {
            mUnk_00 =
                g | ((h | ((((c & 0xff) | ((l << 25) | (i << 13))) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        }
    } else {
        if (e == 3) {
            mUnk_00 = g | ((h | ((((c & 0xff) | (e << 10))) | (f << 12))) | ((b & 0x1ff) << 16));
        } else {
            mUnk_00 = g | ((h | ((((c & 0xff) | (i << 13)) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        }
    }
    mUnk_04 = j | (d << 10) | (k << 12);
}

void ModeStaffrollVBlank() {
    u32 frames;
    u32 i;
    StaffrollGlyph *p;
    u32 topCount;
    u32 bottomCount;
    s32 scrollY;
    s32 y;
    topCount = 0;
    frames = gModeStaffroll->mStaffrollFrames;
    bottomCount = 0;
    scrollY = MUL_FIXED12_ROUNDED(gModeStaffroll->mTextHeight + 0x180,
                                  DivideFixed((frames - STAFFROLL_SCROLL_FRAME) << 12, 0x01770000));
    for (i = 0; i < gModeStaffroll->mGlyphCount; i++) {
        p = &gModeStaffroll->mGlyphs[i];
        if (p->mIsPinned == 0) {
            y = p->mY + (p->mOffsetY >> 12);
            if (416 - scrollY + y >= 0 && 384 - scrollY + y <= 192 && topCount < 128) {
                Unk020fa8b0A *q = &gModeStaffroll->mTopOam[topCount++];
                s32 a = p->GetDrawX();
                s32 b = p->GetDrawY();
                q->func_ov008_020fa8b0(a, 384 - scrollY + b, 0, 0, 0, 0x300, 0x8000, 0, p->mCharCode - 32, 0,
                                       (p->mAngle >> 7) & 31);
            }
        } else {
            y = p->mY + (p->mOffsetY >> 12);
            if (384 - scrollY + y <= 192 && topCount < 128) {
                if (y + 384 - scrollY > 66) {
                    Unk020fa8b0A *q = &gModeStaffroll->mTopOam[topCount++];
                    s32 a = p->GetDrawX();
                    s32 b = p->GetDrawY();
                    q->func_ov008_020fa8b0(a, 384 - scrollY + b, 0, 0, 0, 0x300, 0x8000, 0, p->mCharCode - 32, 0,
                                           (p->mAngle >> 7) & 31);
                } else {
                    Unk020fa8b0A *q = &gModeStaffroll->mTopOam[topCount++];
                    s32 a = p->GetDrawX();
                    s32 b = p->GetDrawY();
                    q->func_ov008_020fa8b0(a, 66 - y + b, 0, 0, 0, 0x300, 0x8000, 0, p->mCharCode - 32, 0,
                                           (p->mAngle >> 7) & 31);
                }
            }
        }
        y = p->mY + (p->mOffsetY >> 12);
        if (408 - scrollY + y >= 192 && 384 - scrollY + y <= 384 && bottomCount < 128) {
            Unk020fa8b0A *q = &gModeStaffroll->mBottomOam[bottomCount++];
            s32 a = p->GetDrawX();
            s32 b = p->GetDrawY();
            q->func_ov008_020fa8b0(a, 192 - scrollY + b, 0, 0, 0, 0x300, 0x8000, 0, p->mCharCode - 32, 0,
                                   (p->mAngle >> 7) & 31);
        }
    }
    for (; bottomCount < 128; bottomCount++) {
        gModeStaffroll->mBottomOam[bottomCount].mUnk_00 =
            (gModeStaffroll->mBottomOam[bottomCount].mUnk_00 & 0xc1fffcff) | 0x200;
    }
    for (; topCount < 128; topCount++) {
        gModeStaffroll->mTopOam[topCount].mUnk_00 = (gModeStaffroll->mTopOam[topCount].mUnk_00 & 0xc1fffcff) | 0x200;
    }
    if (frames == STAFFROLL_END_FRAME) {
        reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    }
    DC_FlushRange(gModeStaffroll->mBottomOam, 0x400);
    if (frames < STAFFROLL_END_FRAME) {
        GXS_LoadOAM(gModeStaffroll->mBottomOam, 0, 0x400);
    } else {
        GX_LoadOAM(gModeStaffroll->mBottomOam, 0, 0x400);
    }
    DC_FlushRange(gModeStaffroll->mTopOam, 0x400);
    if (frames < STAFFROLL_END_FRAME) {
        GX_LoadOAM(gModeStaffroll->mTopOam, 0, 0x400);
    } else {
        GXS_LoadOAM(gModeStaffroll->mTopOam, 0, 0x400);
    }
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
    UploadStaffrollEndPalette(gModeStaffroll->mStaffrollEnd, frames - STAFFROLL_END_FRAME);
}

#pragma thumb on
