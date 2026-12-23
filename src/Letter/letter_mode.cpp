#include "Letter/letter_mode.h"
#include "Mode/mode_mgr_classes.h"
#include "Mode/mode_bank.h"
#include "Input/input_key_getters.h"
#include "Save/game_data.h"
#include "Mode/sound_mgr_and_game.h"
#include "Sound/sound_mgr.h"
#include "Message/menu_font_load.h"
#include "Item/item.h"
#include "Message/message_text_reader.h"
#include "Graphics/vblank_interrupt.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file.h"
#include "File/compressible_file_open.h"
#include "File/file_init_and_open.h"
#include "Graphics/call_queue.h"
#include "Graphics/screen_fade.h"
#include "Message/text_printer.h"
#include "display_mode_and_brightness.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "background_screen_and_character_addresses.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "background_sprite_and_palette_loading.h"
#include "texture_and_clear_image_loading.h"
#include "file_open_read_and_seek.h"
#include "registers.h"
#include "Message/msg_window_and_mgr.h"
#include "Script/script_threads.h"
#include "Player/player_data.h"
#include "Script/script_commands.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Input/input_mgr_and_random_player_id.h"
#define LETTER_INTRO_FADE_FRAME 0x168
#define LETTER_PICTURE_FRAME 0x1a4
#define LETTER_DIM_FRAME 0x258
#define LETTER_SCROLL_FRAME 0x294
#define LETTER_FADE_OUT_FRAME 0xf50
#define LETTER_END_FRAME 0xf8c
#define LETTER_FADE_FRAMES 60

#pragma thumb on

static u16 gLetterPalette[] = {0, 0x7fff, 0x318c, 0x7fff};
static ModeLetter *gModeLetter;
static s32 gLetterScrollY;

struct LetterBufferRef {
    u8 *mData;
};

struct LetterBuffer {
    LetterBuffer(u8 *data) : mData(data) {}
    ~LetterBuffer() {
        ::operator delete(mData);
    }
    LetterBufferRef Detach() {
        u8 *data = mData;
        mData = NULL;
        LetterBufferRef ref;
        ref.mData = data;
        return ref;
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

// Builds the letter screen: the scrolling text, the intro lines and the letter picture.
ModeLetter::ModeLetter() {
    s32 i;
    mPressFrame = 0;
    mLetterFrames = 0;
    mTextPixels = NULL;
    gModeLetter = this;
    gLetterScrollY = 0;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    QueueClearVideoMemory(*this);
    SetBgBank(*this, 2);
    SetSubBgBank(*this, 4);
    SetTexBank(*this, 1);
    SetTexPlttBank(*this, 0x40);
    VBlankIntrWait();
    GX_SetGraphicsMode(1, 0, 1);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_VISIBLE_PLANES, 3);
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 4;
    reg_G2S_DB_BG0CNT &= ~3;
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_SUB_VISIBLE_PLANES, 1);
    GX_LoadBGPltt(gLetterPalette, 0, 8);
    GXS_LoadBGPltt(gLetterPalette, 0, 8);
    u16 *screen1 = (u16 *) G2_GetBG1ScrPtr();
    u16 *screen0 = (u16 *) G2S_GetBG0ScrPtr();
    // Fill both screen maps with the tiles in order, so text drawn into tile memory shows up.
    for (u32 tile = 0; tile < 0x400; tile++) {
        u16 *source = screen0;
        *screen0++ = tile;
        *screen1++ = *source;
    }
    MessageTextReader messageFiles(0x800);
    u16 *scrollText = (u16 *) ReadBufferedMessageText(&messageFiles, 0xd00006, 0xd0);
    CompressibleFile textureFile;
    CompressibleFile paletteFile;
    FontHolder font;
    TextPrinter printer;
    SetTextSpacing(&printer, 0, 0);
    if (font.mFont == NULL) {
        FontTableRow *fontEntry = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            FontTableRow *candidate = &gMenuFontTable[i];
            if (0 == candidate->mId) {
                fontEntry = candidate;
                break;
            }
        }
        font.mFont = CreateFont(fontEntry);
    }
    SetTextFont(&printer, font.mFont);
    // One strip of text pixels per line of the scrolling text.
    mLineCount = 1;
    for (i = 0; scrollText[i] != 0; i++) {
        if (scrollText[i] == 10) {
            mLineCount++;
        }
    }
    {
        LetterBuffer textPixels((u8 *) AllocBlock(mLineCount * 0xc00));
        SetLetterTextPixels(this, textPixels.Detach());
    }
    s32 zero = 0;
    for (u32 line = 0; line < mLineCount; line++) {
        SetTextBuffer(&printer, 0x20, 3, (u32 *) (mTextPixels + line * 0xc00));
        ClearTextBuffer(&printer);
        SetTextPos(&printer, 0x10, zero);
        u16 character;
        while ((character = *scrollText) != 0 && character != 10) {
            PrintChar(&printer, character);
            scrollText++;
        }
        scrollText++;
    }
    DC_FlushRange(mTextPixels, mLineCount * 0xc00);
    SetTextBuffer(&printer, 0x20, 0x18, (u32 *) G2_GetBG1CharPtr());
    ClearTextBuffer(&printer);
    // The intro lines go straight into tile memory.
    i = 0;
    u16 *introText = (u16 *) ReadBufferedMessageText(&messageFiles, 0xd00005, 0xd0);
    for (;;) {
        u16 character;
        SetTextPos(&printer, 0x20, i * 24 + 0x40);
        while ((character = *introText) != 0 && character != 10) {
            PrintChar(&printer, character);
            introText++;
        }
        if (character == 0) {
            break;
        }
        introText++;
        i++;
    }
    InitAndOpenFile(&textureFile, "/letter/letter_t.dat");
    u8 *data = (u8 *) AllocBlock(((GetFileDataSize(&textureFile) >> 2) + 1) << 2);
    ReadFileData(&textureFile, data, 0);
    DC_FlushRange(data, GetFileDataSize(&textureFile));
    GX_BeginLoadTex();
    GX_LoadTex(data, 0, GetFileDataSize(&textureFile));
    GX_EndLoadTex();
    ::operator delete(data);
    InitAndOpenFile(&paletteFile, "/letter/letter_p.dat");
    data = (u8 *) AllocBlock(((GetFileDataSize(&paletteFile) >> 2) + 1) << 2);
    ReadFileData(&paletteFile, data, 0);
    DC_FlushRange(data, GetFileDataSize(&paletteFile));
    GX_BeginLoadTexPltt();
    LoadTexPltt(data, 0, GetFileDataSize(&paletteFile));
    EndLoadTexPltt();
    ::operator delete(data);
    if (IsFileOpen(&paletteFile) != FALSE) {
        FS_CloseFile(&paletteFile);
    }
    if (IsFileOpen(&textureFile) != FALSE) {
        FS_CloseFile(&textureFile);
    }
    FadeInMainScreen(LETTER_FADE_FRAMES);
    FadeInSubScreen(LETTER_FADE_FRAMES);
    SetIntrHandler(1, ModeLetterVBlank);
    VBlankIntrWait();
    GX_DispOn();
    reg_GXS_DB_DISPCNT |= 0x10000;
}

ModeLetter::~ModeLetter() {
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_TEXTURE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_TEXTURE_PALETTE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_MAIN_BG_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_SUB_BG_BANKS);
    SetIntrHandler(1, NULL);
    SetIntrHandler(1, NULL);
    gModeLetter = NULL;
    ::operator delete(mTextPixels);
}

// Advances the letter: fades, its picture, the scrolling text, then on to the next mode.
FactoryBase *ModeLetter::UpdateMode() {
    u32 oldFrames = mLetterFrames++;
    if ((GetPressedKeys(&gInputMgr->mInput) & (KEY_A | KEY_TOUCH)) != 0) {
        mPressFrame = mLetterFrames;
    }
    // Holding the button or stylus speeds up the text scroll, once either was pressed during the letter.
    if (mLetterFrames >= LETTER_SCROLL_FRAME && mLetterFrames < LETTER_FADE_OUT_FRAME && mPressFrame != 0) {
        if ((GetHeldKeys(&gInputMgr->mInput) & (KEY_A | KEY_TOUCH)) != 0) {
            mLetterFrames += 4;
        }
    }
    if (mLetterFrames > LETTER_END_FRAME) {
        SetupStartAtMission1011(gGameData);
        return gFactoryModeDistselect;
    }
    if (mLetterFrames >= LETTER_PICTURE_FRAME && oldFrames < LETTER_PICTURE_FRAME) {
        StartSoundSeqById(SOUND_SEQ_ID(GROUP_INTRODUCTION, SEQ_INTRODUCTION), 0x28);
        u16 *pixel = (u16 *) G2_GetBG1CharPtr();
        for (u32 i = 0; i < 0x3000; i++) {
            *pixel++ = 0;
        }
    }
    if ((oldFrames == 0 && mLetterFrames != 0) ||
        (oldFrames <= LETTER_PICTURE_FRAME && mLetterFrames > LETTER_PICTURE_FRAME)) {
        FadeInMainScreen(LETTER_FADE_FRAMES);
        FadeInSubScreen(LETTER_FADE_FRAMES);
    } else if ((oldFrames <= LETTER_FADE_OUT_FRAME && mLetterFrames > LETTER_FADE_OUT_FRAME) ||
               (oldFrames <= LETTER_INTRO_FADE_FRAME && mLetterFrames > LETTER_INTRO_FADE_FRAME)) {
        StartMainFadeToBlack(LETTER_FADE_FRAMES);
        StartSubFadeToBlack(LETTER_FADE_FRAMES);
    }
    // The text is loaded a row at a time as it scrolls into view on each screen.
    if (mLetterFrames >= LETTER_SCROLL_FRAME) {
        u32 textHeight = mLineCount * 24 + 0xc0;
        s32 scroll = textHeight * (mLetterFrames - LETTER_SCROLL_FRAME) / 0xcf8;
        gLetterScrollY = scroll;
        if (scroll <= textHeight + 0xc0) {
            textHeight -= 0xc0;
            if (scroll < textHeight) {
                s32 x = ((scroll / 8) << 11) / 2;
                s32 y = (((scroll + 0xc0) / 8) << 11) / 2;
                LoadBG1Char(mTextPixels + x, y & 0x7fff, 0x400);
            } else {
                u8 *blank = (u8 *) AllocBlock(0x400);
                for (u32 i = 0; i < 0x400; i++) {
                    blank[i] = 0;
                }
                DC_FlushRange(blank, 0x400);
                LoadBG1Char(blank, ((((gLetterScrollY + 0xc0) / 8) << 11) / 2) & 0x7fff, 0x400);
                FreeBlock(blank);
            }
        }
        s32 scrollY = gLetterScrollY;
        if (scrollY >= 0xc0) {
            s32 x = (((scrollY - 0xc0) / 8 << 11)) / 2;
            s32 y = ((scrollY / 8) << 11) / 2;
            LoadBG0CharSub(mTextPixels + x, y & 0x7fff, 0x400);
        }
    }
    return NULL;
}

// Draws the letter's picture, darkened before the text scrolls, with a mosaic at the start.
void ModeLetter::DrawMode() {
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
    IRQ_CHECK_FLAGS |= 1;
}
