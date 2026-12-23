#include "Nameselect/nameselect_mode.h"
#include "Input/input_key_getters.h"
#include "Sprite/billboard_position_colors.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Sprite/anim_player_construct.h"
#include "Sprite/anim_player.h"
#include "Sprite/billboard_init.h"
#include "Graphics/palette_blend_construct.h"
#include "Graphics/texture_vram.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "File/compressible_file.h"
#include "File/compressible_file_open.h"
#include "Message/message_text_mgr.h"
#include "Menu/menu_screens.h"
#include "file_open_read_and_seek.h"
#include "registers.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Sprite/anim_player_set.h"
#include "Math/vector_arithmetic.h"
#include "Graphics/vblank_interrupt.h"
#include "Mode/mode_bank.h"
#include "Mode/mode_mgr_classes.h"
#include "Memory/region_ranges.h"
#include "Memory/range_allocator_global.h"
#include "Graphics/texture_vram_mgr.h"
#include "Graphics/call_queue.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Memory/two_end_heap_init.h"
#include "Memory/heap_base.h"
#include "Memory/heap_swap.h"
#include "Input/demo_pen_script.h"
#include "File/data_file_cache_sweep.h"
#include "File/data_file_cache_instance.h"
#include "Graphics/bg_sizes_set.h"
#include "Graphics/bg_external_screen_map.h"
#include "Graphics/bg_init.h"
#include "Graphics/bg_setup.h"
#include "Graphics/bg_chars_block.h"
#include "Memory/region_block_offset.h"
#include "Sprite/obj_set_desc.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Sprite/obj_park.h"
#include "Graphics/screen_fade.h"
#include "Message/text_printer.h"
#include "Message/msg_window_and_mgr.h"
#include "File/file_init_and_open.h"
#include "background_sprite_and_palette_loading.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "display_mode_and_brightness.h"
#include "Memory/range_allocator.h"
#include "File/data_file_cache_release.h"
#include "Script/script_threads.h"
#include "Memory/heap_find_and_current_alloc.h"
#include "Message/message_window.h"
#include "Script/script_commands.h"
#include "Memory/region_allocator_global.h"
#include "Mode/sound_mgr_and_game.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Camera/camera.h"
#include "Graphics/bg_palette_block.h"
#include "Message/message_window_show_close.h"
#include "Message/message_colors.h"
#include "Message/message_bitmap_class.h"
#include "dma_and_halfword_copy_and_fill.h"
#define NAMESELECT_PLAYER_DESC_STAND2 1
#define NAMESELECT_PLAYER_DESC_POSE 2
#define NAMESELECT_PLAYER_DESC_POSE_KO 3
#define NAMESELECT_CHAR_SPACE 32
#define NAMESELECT_INPUT_STATE_FADE_IN 0
#define NAMESELECT_INPUT_STATE_TYPE 1
#define NAMESELECT_INPUT_STATE_POSE 2
#define NAMESELECT_CONFIRM_STATE_FADE_IN 0
#define NAMESELECT_CONFIRM_STATE_MESSAGE 1
#define NAMESELECT_CONFIRM_STATE_CHOOSE 2
#define NAMESELECT_CONFIRM_STATE_CHOSEN 3
#define NAMESELECT_CONFIRM_STATE_FADE_OUT 4
#define NAMESELECT_FINISH_STATE_WAIT 0
#define NAMESELECT_FINISH_STATE_SHOW 1
#define NAMESELECT_PLAYER_DESC_STAND 0

#pragma thumb on

static u32 gNameselectLineTextIds[] = {0xce0006, 0xce0007, 0xce0008, 0xce0009, 0xce000a, 0xce000b, 0xce000c, 0xce000d};
static CharVariantRange gFirstVariantRanges[] = {
    {139, 162, 2}, {164, 169, 2}, {175, 189, 3}, {235, 258, 2}, {260, 265, 2}, {271, 285, 3},
};
#include "Sound/sound_mgr.h"
#include "Message/menu_font_load.h"
#include "Input/input_mgr_and_random_player_id.h"
static u32 gNameselectKeyTextIds[] = {0xce0010};
static CharVariantRange gSecondVariantRanges[] = {{175, 189, 3}, {271, 285, 3}};
// Not copied, as NameselectSetString.mPage stays 0.
static u16 gNameselectKeyOverrides[] = {0x184, 0x196, 0x19c, 0x1a4, 0x1b6, 0x1bc, 0};
static const OrthoBounds gNameselectOrthoBounds = {0xc00, -0xc00, -0x1000, 0x1000};

inline Billboard::Billboard() {
    InitBillboard(this);
}

inline Billboard::~Billboard() {}

inline Billboard::Billboard(ObjDescEntry *data) {
    InitBillboard(this);
    SetBillboardDataAndRestart(*this, data);
}

inline NameselectPlayerS::SubEffect::SubEffect(ObjDescEntry *data) : Billboard(data) {}

NameselectPlayer::NameselectPlayer(u8 playerKind) : mFile(NULL) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    if (playerKind == 0) {
        OpenCompressibleFile(&file, "mainmenu/icon_hero.dat");
    } else {
        OpenCompressibleFile(&file, "mainmenu/icon_heroine.dat");
    }
    mFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mFile, GetFileDataSize(&file));
    SetBillboardDataAndRestart(*this, (ObjDescEntry *) FindDataFileEntry(&data, "standObjDesc"));
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

NameselectPlayer::~NameselectPlayer() {
    if (mFile != NULL) {
        FreeBlock(mFile);
    }
}

void UpdateNameselectPlayer(NameselectPlayer *player) {
    AdvanceBillboardAnim(player);
}

void DrawNameselectPlayer(NameselectPlayer *player) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    player->Draw();
}

NameselectPlayerS::NameselectPlayerS(u8 playerKind)
    : mFile(NULL), mEffect(NULL), mPlayerKind(playerKind), mDescIndex(NAMESELECT_PLAYER_DESC_STAND), mFgmTimer(0) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    if (mPlayerKind == 0) {
        OpenCompressibleFile(&file, "player/hero");
    } else {
        OpenCompressibleFile(&file, "player/heroine");
    }
    mFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mFile, GetFileDataSize(&file));
    mDescs[NAMESELECT_PLAYER_DESC_STAND] = (ObjDescEntry *) FindDataFileEntry(&data, "standObjDesc");
    mDescs[NAMESELECT_PLAYER_DESC_STAND2] = (ObjDescEntry *) FindDataFileEntry(&data, "stand2ObjDesc");
    mDescs[NAMESELECT_PLAYER_DESC_POSE] = (ObjDescEntry *) FindDataFileEntry(&data, "poseObjDesc");
    mDescs[NAMESELECT_PLAYER_DESC_POSE_KO] = (ObjDescEntry *) FindDataFileEntry(&data, "pose_koObjDesc");
    SetNameselectPlayerSDesc(this, NAMESELECT_PLAYER_DESC_STAND);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

NameselectPlayerS::~NameselectPlayerS() {
    if (mEffect != NULL) {
        delete mEffect;
        mEffect = NULL;
    }
    if (mFile != NULL) {
        FreeBlock(mFile);
    }
}

void UpdateNameselectPlayerS(NameselectPlayerS *player) {
    AdvanceBillboardAnim(player);
    if (player->mFgmTimer != 0) {
        player->mFgmTimer--;
        if (player->mFgmTimer == 0) {
            player->mFgm.Play(SE_RESULT_STAR);
        }
    }
    if (player->mEffect != NULL) {
        AdvanceBillboardAnim(player->mEffect);
        if (player->mEffect->mAnim.IsAnimEnding(player->mEffect->mData) != FALSE) {
            delete player->mEffect;
            player->mEffect = NULL;
        }
    }
}

void DrawNameselectPlayerS(NameselectPlayerS *player) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    player->Draw();
    if (player->mEffect != NULL) {
        DrawNameselectPlayerSEffect(player->mEffect);
    }
}

void SetNameselectPlayerSDesc(NameselectPlayerS *player, s32 descIndex) {
    NameselectPlayerS::SubEffect *effect;
    player->mDescIndex = descIndex;
    SetBillboardDataAndRestart(*player, player->mDescs[player->mDescIndex]);
    if (descIndex == NAMESELECT_PLAYER_DESC_POSE) {
        if (player->mPlayerKind == 0) {
            player->mFgmTimer = 150;
        } else {
            player->mFgmTimer = 135;
        }
        if (player->mDescs[NAMESELECT_PLAYER_DESC_POSE_KO] != NULL) {
            effect = new NameselectPlayerS::SubEffect(player->mDescs[NAMESELECT_PLAYER_DESC_POSE_KO]);
            player->mEffect = effect;
            SetBillboardPosition(*player->mEffect, *player->GetPosition());
        }
    }
}

void DrawNameselectPlayerSEffect(NameselectPlayerS::SubEffect *effect) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    effect->Draw();
}

NameselectSetString::NameselectSetString(s32 maxLength) {
    DataFile data;
    CompressibleFile file;
    ObjDescEntry *desc;
    mKeyCursor = NULL;
    mPosCursor = NULL;
    mPosBillboard = NULL;
    mCursorFile = NULL;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/charmake_cursor.dat");
    mCursorFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mCursorFile, 0);
    DC_FlushRange(mCursorFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mCursorFile, GetFileDataSize(&file));
    desc = (ObjDescEntry *) FindDataFileEntry(&data, "standObjDesc");
    mKeyCursor = new NameselectSetString::NameselectCursor(desc);
    mPosCursor = new NameselectSetString::NameselectCursor(desc);
    mPosBillboard = new NameselectSetString::NameselectCursor(desc);
    Reset(maxLength);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

NameselectSetString::~NameselectSetString() {
    if (mKeyCursor != NULL) {
        delete mKeyCursor;
    }
    if (mPosCursor != NULL) {
        delete mPosCursor;
    }
    if (mPosBillboard != NULL) {
        delete mPosBillboard;
    }
    if (mCursorFile != NULL) {
        FreeBlock(mCursorFile);
    }
}

void NameselectSetString::Reset(s32 maxLength) {
    mMaxLength = maxLength;
    mPos = 0;
    mPage = 0;
    mTextChanged = FALSE;
    mPageChanged = FALSE;
    mKeyCursor->Place(8, 0, 0, 0x400, 0);
    mPosCursor->Place(8, 0, 0, 0x400, 0);
    mPosBillboard->Place(1, 0, 0, 0x800, 0);
    mPosBillboard->mAlpha = 31;
    mEnabled = FALSE;
}

// Handles a touch on the name entry keys and edits the text; TRUE when confirm is touched.
BOOL UpdateNameselectSetString(NameselectSetString *keys, u16 *text) {
    s32 x;
    s32 y;
    s32 textPos;
    s32 j;
    s32 k;
    u16 keyCode;
    u16 *keyText;
    u16 *keyChar;
    u16 *textChar;
    InputMgr *input;
    keys->mKeyCursor->Update();
    keys->mPosCursor->Update();
    keys->mPosBillboard->Update();
    keys->mTextChanged = FALSE;
    keys->mPageChanged = FALSE;
    keys->mPosCursor->Place(8, 97 + keys->mPos * 11, 150, 0x400, -1);
    textPos = keys->mPos;
    if (textPos == keys->mMaxLength - 1 && text[textPos] != 0) {
        keys->mPosBillboard->Place(7, 96, 150, 0x800, -1);
    } else {
        keys->mPosBillboard->Place(textPos, 96, 150, 0x800, -1);
    }
    if (keys->mEnabled == 0) {
        return FALSE;
    }
    // Work out which key of the grid was touched.
    if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
        input = gInputMgr;
        x = (u32) (input->mInput.mTouchX - 12) / 13;
        y = (u32) (input->mInput.mTouchY - 99) / 15;
        if (x >= 0 && x < 18 && y >= 0 && y < 5) {
            if (x >= 14 && x <= 17) {
                // Confirm: a name made only of spaces is emptied first.
                if (y == 4) {
                    keys->mKeyCursor->Place(9, 195, 106 - (y + 1) * 15, 0x400, 15);
                    textPos = keys->mPos;
                    if (textPos != 0) {
                        for (j = textPos; j >= 0; j--) {
                            if (text[j] != 0 && text[j] != NAMESELECT_CHAR_SPACE) {
                                break;
                            }
                        }
                        if (j < 0) {
                            for (; textPos >= 0; textPos--) {
                                text[textPos] = 0;
                            }
                            keys->mPos = 0;
                            keys->mTextChanged = TRUE;
                        }
                    } else {
                        keys->mTextChanged = TRUE;
                    }
                    keys->mFgm.Play(SE_ENTER_B);
                    return TRUE;
                }
                // Delete: remove the last character, also when the name is full.
                if (y == 3) {
                    keys->mKeyCursor->Place(9, 195, 106 - (y + 1) * 15, 0x400, 15);
                    keys->mTextChanged = TRUE;
                    textPos = keys->mPos;
                    if (textPos == keys->mMaxLength - 1 && text[textPos] != 0) {
                        text[textPos] = 0;
                    } else {
                        if (textPos != 0) {
                            keys->mPos--;
                        }
                        text[keys->mPos] = 0;
                    }
                    keys->mFgm.Play(SE_CLOSE_B);
                    return FALSE;
                }
            }
            if (x >= 6 && x <= 9) {
                keys->mKeyCursor->Place(9, 90, 106 - (y + 1) * 15, 0x400, 15);
                if (y == 4) {
                    text[keys->mPos] = NAMESELECT_CHAR_SPACE;
                    if (keys->mPos < keys->mMaxLength - 1) {
                        keys->mPos = keys->mPos + 1;
                    }
                    keys->mFgm.Play(SE_ENTER_B);
                    keys->mTextChanged = TRUE;
                    return FALSE;
                }
            }
            keyText = GetKindText(gMessageTextMgr, 21, gNameselectKeyTextIds[keys->mPage]);
            // One page has some of its keys replaced for one setting.
            if (gGameData->mUnk_0003 == 1 && keys->mPage == 2) {
                for (k = 0; k < gNameselectKeyOverrides[k]; k++) {
                    keyText[k + 57] = gNameselectKeyOverrides[k];
                }
            }
            keyChar = &keyText[x + y * 18];
            keyCode = *keyChar;
            keys->mKeyCursor->Place(8, x * 13 + 14, 105 - (y + 1) * 15, 0x400, 15);
            // Two special keys turn the previous character into a variant form instead of adding one.
            if (keyCode == 0x144 || keyCode == 0x145) {
                textPos = keys->mPos;
                if (textPos != 0) {
                    if (textPos != keys->mMaxLength - 1 || text[textPos] == 0) {
                        textPos--;
                    }
                    if (keyCode == 0x144) {
                        j = 0;
                        textChar = &text[textPos];
                        for (; j < 6; j++) {
                            u16 charCode = *textChar;
                            if (gFirstVariantRanges[j].mFirst <= charCode && charCode <= gFirstVariantRanges[j].mLast) {
                                s32 variantIndex =
                                    (charCode - gFirstVariantRanges[j].mFirst) % gFirstVariantRanges[j].mGroupSize;
                                if (variantIndex < gFirstVariantRanges[j].mGroupSize) {
                                    *textChar += 1 - variantIndex;
                                }
                                break;
                            }
                        }
                        if (*textChar == 230) {
                            *textChar = 0x134;
                        }
                    } else {
                        j = 0;
                        textChar = &text[textPos];
                        for (; j < 2; j++) {
                            u16 charCode = *textChar;
                            if (gSecondVariantRanges[j].mFirst <= charCode &&
                                charCode <= gSecondVariantRanges[j].mLast) {
                                s32 variantIndex =
                                    (charCode - gSecondVariantRanges[j].mFirst) % gSecondVariantRanges[j].mGroupSize;
                                if (variantIndex < gSecondVariantRanges[j].mGroupSize) {
                                    *textChar += 2 - variantIndex;
                                }
                                break;
                            }
                        }
                    }
                }
            } else {
                text[keys->mPos] = *keyChar;
                if (keys->mPos < keys->mMaxLength - 1) {
                    keys->mPos = keys->mPos + 1;
                }
            }
            keys->mFgm.Play(SE_ENTER_B);
            keys->mTextChanged = TRUE;
        }
    }
    return FALSE;
}

void DrawNameselectSetString(NameselectSetString *keys) {
    keys->mKeyCursor->DrawWithAlpha();
    keys->mPosCursor->DrawWithAlpha();
    keys->mPosBillboard->DrawWithAlpha();
}

NameselectSetString::NameselectCursor::NameselectCursor(ObjDescEntry *desc) {
    mAnimId = 0;
    mAlpha = 15;
    SetBillboardDataAndRestart(*this, desc);
    SetAnim(&mAnim, mData, mAnimId);
    mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
}

NameselectSetString::NameselectCursor::~NameselectCursor() {}

void NameselectSetString::NameselectCursor::Update() {
    if (mTimer > 0) {
        mTimer--;
        if (mTimer == 0) {
            mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        }
    }
}

void NameselectSetString::NameselectCursor::DrawWithAlpha() {
    if (mAlpha != 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, 21, mAlpha, 0);
        DrawOrAddZSort(*this, GetPosition()->z, 3);
    }
}

void NameselectSetString::NameselectCursor::Place(s8 animId, s32 x, s32 y, s32 z, s8 frames) {
    Vec3 position;
    mAnimId = animId;
    mTimer = frames;
    SetAnim(&mAnim, mData, mAnimId);
    if (mTimer == 0) {
        mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    } else {
        mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    }
    SetVec(&position, (x - 128) << 5, (y - 96) << 5, z);
    SetBillboardPosition(*this, position);
}

void ModeNameselectVBlank() {
    IRQ_CHECK_FLAGS |= 1;
}

// Sets up video memory, the background layers and the VBlank handler for name selection.
ModeNameselectInit::ModeNameselectInit() {
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 1);
    SetBgBank(*this, 2);
    SetSubBgBank(*this, 4);
    SetTexPlttBank(*this, 0x10);
    SetObjBank(*this, 0x60);
    SetSubObjBank(*this, 0x100);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG0_PRIORITY, 1);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 0x10, 0x10);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x110;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 2;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x218;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x104;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x208;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x310;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    ResetVramHeaps(gTextureVramMgr, 0x20000, 0x10000);
    SetRegionRangesEx(gRegionAllocator, 0, 0, 0x4000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0, 0, 0x4000, 0x8000,
                      0x8000, 0x10000, 0x10000, 0x18000);
    ResetRanges(gRangeAllocator);
    SetIntrHandler(1, ModeNameselectVBlank);
}

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = NULL;
}

inline HSN::HeapExpBuf::HeapExpBuf(u32 size)
    : std::auto_ptr<u8>(static_cast<u8 *>(AllocBlock(size))), HeapExp((u32 *) get(), size) {}

inline HSN::HeapExpBuf::~HeapExpBuf() {}

// Loads the background and icons of name selection and opens its first menu.
ModeNameselect::ModeNameselect()
    : mHeap(0x3d000), mMenu(NULL), mSyoumei2File(NULL), mSyoumei1File(NULL), mSyoumei2Bg(0), mSyoumei1Bg(0) {
    DataFile data;
    CompressibleFile file;
    BgDesc *bgDesc;
    u8 *objDesc;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1a00;
    HeapSwap heapScope(&mHeap);
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/menu_syoumei2.dat");
    mSyoumei2File = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mSyoumei2File, 0);
    DC_FlushRange(mSyoumei2File, GetFileDataSize(&file));
    LoadDataFileData(&data, mSyoumei2File, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_syoumei2Desc");
    SetBgScreenEntryCount(&mSyoumei2Bg, 0x400);
    SetBgScreenMap(&mSyoumei2Bg, mScreenMaps);
    InitBg(&mSyoumei2Bg, 5, 0x4000, 0x100, 0x400);
    SetupBg(&mSyoumei2Bg, bgDesc, 5, 0, 0);
    OpenCompressibleFile(&file, "mainmenu/menu_syoumei1.dat");
    mSyoumei1File = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mSyoumei1File, 0);
    DC_FlushRange(mSyoumei1File, GetFileDataSize(&file));
    LoadDataFileData(&data, mSyoumei1File, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&data, "menu_syoumei1Desc");
    SetBgScreenEntryCount(&mSyoumei1Bg, 0x400);
    SetBgScreenMap(&mSyoumei1Bg, mScreenMaps + 0x800);
    InitBg(&mSyoumei1Bg, 7, 0x8000, 0xc0, 0x400);
    SetupBg(&mSyoumei1Bg, bgDesc, 7, 0, 0);
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
        OpenCompressibleFile(&file, "mainmenu/icon_hero2.dat");
    } else {
        OpenCompressibleFile(&file, "mainmenu/icon_heroine2.dat");
    }
    mIconFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mIconFile, 0);
    DC_FlushRange(mIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mIconFile, GetFileDataSize(&file));
    objDesc = FindDataFileEntry(&data, "standObjDesc");
    mIconObj = new Obj(32);
    SetObjDesc(mIconObj, objDesc, 2, TRUE);
    SetObjAnim(mIconObj, 0);
    SetObjPriority(mIconObj, 1);
    SetObjPosition(mIconObj, 204, 115);
    SetObjReverseParts(mIconObj, TRUE);
    OpenCompressibleFile(&file, "mainmenu/icon_clip.dat");
    mClipFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mClipFile, 0);
    DC_FlushRange(mClipFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mClipFile, GetFileDataSize(&file));
    objDesc = FindDataFileEntry(&data, "standObjDesc");
    mClipObj = new Obj(32);
    SetObjDesc(mClipObj, objDesc, 1, TRUE);
    SetObjAnim(mClipObj, 0);
    SetObjPriority(mClipObj, 0);
    SetObjPosition(mClipObj, 223, 18);
    SetObjReverseParts(mClipObj, TRUE);
    ChangeMenu(MENU_ID_NAMESELECT_FIRST);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

ModeNameselect::~ModeNameselect() {
    SetIntrHandler(1, NULL);
    if (mSyoumei2File != NULL) {
        FreeBlock(mSyoumei2File);
    }
    if (mSyoumei1File != NULL) {
        FreeBlock(mSyoumei1File);
    }
    if (mIconFile != NULL) {
        FreeBlock(mIconFile);
    }
    if (mClipFile != NULL) {
        FreeBlock(mClipFile);
    }
    if (mIconObj != NULL) {
        delete mIconObj;
    }
    if (mClipObj != NULL) {
        delete mClipObj;
    }
    if (mMenu != NULL) {
        delete mMenu;
    }
    RemoveUnusedDataFiles(GetDataFileCache());
}

// Runs the menu in this mode's heap; menu id 26 sets up the start mission and leaves for the field.
FactoryBase *ModeNameselect::UpdateMode() {
    HSN::HeapExpBase *volatile previousHeap;
    HSN::HeapExpBase *heap;
    HSN::HeapExpBase *restoredHeap;
    s32 menuId;
    UpdateMessageWindows(&mMessageWindowMgr);
    heap = &mHeap;
    previousHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &heap);
    menuId = mMenu->UpdateMenu();
    restoredHeap = previousHeap;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &restoredHeap);
    if (menuId != mMenu->GetMenuId()) {
        if (menuId == MENU_ID_EXIT) {
            SetupStartAtMission1012(gGameData);
            return gFactoryModeField;
        }
        ChangeMenu(menuId);
    }
    return NULL;
}

void ModeNameselect::DrawMode() {
    mMenu->DrawMenu();
}

// Replaces the current menu, handing its settings on to the new one.
void ModeNameselect::ChangeMenu(s32 menuId) {
    MenuParams params;
    ClearMenuParams(&params);
    if (mMenu != NULL) {
        mMenu->WriteParams(&params);
        delete mMenu;
    }
    {
        HeapSwap heapScope(&mHeap);
        switch (menuId) {
            case MENU_ID_NAMESELECT_FIRST:
                mMenu = new MenuNameselectFirst(params);
                break;
            case MENU_ID_NAMESELECT_INPUT:
                mMenu = new MenuNameselectInput(params);
                break;
            case MENU_ID_NAMESELECT_CONFIRM:
                mMenu = new MenuNameselectConfirm(params);
                break;
            case MENU_ID_NAMESELECT_FINISH:
                mMenu = new MenuNameselectFinish(params);
                break;
        }
    }
}

MenuNameselectBase::MenuNameselectBase(const MenuParams &params)
    : MenuBase(params), mSyoumei4File(NULL), mSyoumei3File(NULL), mSyoumei4Bg(0), mSyoumei3Bg(0) {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1a00;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/menu_syoumei4.dat");
    mSyoumei4File = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mSyoumei4File, 0);
    DC_FlushRange(mSyoumei4File, GetFileDataSize(&file));
    LoadDataFileData(&data, mSyoumei4File, GetFileDataSize(&file));
    desc = (BgDesc *) FindDataFileEntry(&data, "menu_syoumei4Desc");
    desc->mChars->mSize = 0x20;
    SetBgScreenEntryCount(&mSyoumei4Bg, 0x400);
    SetBgScreenMap(&mSyoumei4Bg, mSyoumei4ScreenMap);
    InitBg(&mSyoumei4Bg, 2, 0x8000, 0x20, 0x400);
    SetupBg(&mSyoumei4Bg, desc, 2, 0, 0);
    OpenCompressibleFile(&file, "mainmenu/menu_syoumei3.dat");
    mSyoumei3File = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mSyoumei3File, 0);
    DC_FlushRange(mSyoumei3File, GetFileDataSize(&file));
    LoadDataFileData(&data, mSyoumei3File, GetFileDataSize(&file));
    desc = (BgDesc *) FindDataFileEntry(&data, "menu_syoumei3Desc");
    SetBgScreenEntryCount(&mSyoumei3Bg, 0x400);
    SetBgScreenMap(&mSyoumei3Bg, mSyoumei3ScreenMap);
    InitBg(&mSyoumei3Bg, 3, 0x8000, 0xc0, 0x400);
    SetupBg(&mSyoumei3Bg, desc, 3, 0, 0);
    PrintLines();
    FadeInMainScreen(30);
    FadeInSubScreen(30);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

MenuNameselectBase::~MenuNameselectBase() {
    if (mSyoumei4File != NULL) {
        FreeBlock(mSyoumei4File);
    }
    if (mSyoumei3File != NULL) {
        FreeBlock(mSyoumei3File);
    }
}

s32 MenuNameselectBase::UpdateMenu() {
    return UpdateNameselectMenu();
}

// Draws the screen's eight lines of text and then the player's name into the background's tiles.
void MenuNameselectBase::PrintLines() {
    s32 i = 0;
    s32 firstRow = 0;
    s32 glyphMaxSize = 0;
    s32 widthMaxSize = 0;
    s32 falseValue = 0;
    s32 trueValue = 1;
    s32 textColor = 1;
    s32 backColor = 0;
    s32 textY = 0;
    s32 charSpacing = 0;
    u16 tileIndex = 1;
    CompressibleFile file;
    FontHolder *fontSlot;
    FontHolder *nameFontSlot;
    FontTableRow *fontRow;
    FontTableRow *row;
    FontData *fontData;
    const char *widthPath;
    s32 j;
    s32 glyphSize;
    u32 widthSize;
    const char *glyphPath;
    u16 *lineText;
    for (i = 0; i < 8; i++) {
        SetTextBuffer(&mTextPrinter, 22, 2, mTextPixels);
        // The font is loaded on first use and then kept.
        fontSlot = gFontHolder;
        if (fontSlot->mFont == NULL) {
            fontRow = gMenuFontTable;
            for (j = firstRow; j < 1; j++) {
                row = &gMenuFontTable[j];
                if (row->mId == 0) {
                    fontRow = row;
                    break;
                }
            }
            fontData = new FontData;
            if (fontData != NULL) {
                u8 glyphHeight = fontRow->mGlyphHeight;
                widthPath = fontRow->mWidthFileName;
                glyphPath = fontRow->mGlyphFileName;
                fontData->mCellWidth = fontRow->mCellWidth;
                fontData->mGlyphHeight = glyphHeight;
                InitAndOpenFile(&file, glyphPath);
                glyphSize = GetFileDataSize(&file);
                fontData->mGlyphs = (u8 *) AllocBlock(glyphSize);
                ReadFileData(&file, fontData->mGlyphs, glyphMaxSize);
                DC_FlushRange(fontData->mGlyphs, glyphSize);
                OpenCompressibleFile(&file, widthPath);
                widthSize = GetFileDataSize(&file);
                fontData->mWidths = (u8 *) AllocBlock(widthSize);
                ReadFileData(&file, fontData->mWidths, widthMaxSize);
                DC_FlushRange(fontData->mWidths, widthSize);
                if ((file.mStat & 0x10) != 0 ? trueValue : falseValue) {
                    FS_CloseFile(&file);
                }
            }
            fontSlot->mFont = fontData;
        }
        SetTextFont(&mTextPrinter, fontSlot->mFont);
        SetTextColors(&mTextPrinter, textColor, 2, backColor);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        lineText = GetKindText(gMessageTextMgr, 21, gNameselectLineTextIds[i]);
        SetTextStart(&mTextPrinter, 2, textY);
        SetTextSpacing(&mTextPrinter, charSpacing, 3);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, lineText);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        u32 *pixels = mTextPrinter.mPixels;
        LoadBG2Char(pixels, tileIndex * 32 + GetBlockOffset(GetBgCharsBlock(&mSyoumei4Bg)), mTextPrinter.mPixelsSize);
        tileIndex += 44;
    }
    // The name has its own, narrower text buffer.
    SetTextBuffer(&mTextPrinter, 9, 2, mTextPixels);
    nameFontSlot = LoadFont(0);
    SetTextFont(&mTextPrinter, nameFontSlot->mFont);
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, (u16 *) &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]] + 1);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    {
        u32 *pixels = mTextPrinter.mPixels;
        LoadBG2Char(pixels, tileIndex * 32 + GetBlockOffset(GetBgCharsBlock(&mSyoumei4Bg)), mTextPrinter.mPixelsSize);
    }
}

s32 MenuNameselectFirst::UpdateNameselectMenu() {
    if (mFadingOut == 0) {
        if (mTimer != 0) {
            mTimer--;
        } else if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0 ||
                   (GetPressedKeys(&gInputMgr->mInput) & KEY_A) != 0) {
            mMenuFgm.Play(SE_ENTER_A);
            StartMenuClose();
        }
    } else if (IsMenuCloseDone() != FALSE) {
        return MENU_ID_NAMESELECT_INPUT;
    }
    return MENU_ID_NAMESELECT_FIRST;
}

BOOL MenuNameselectFirst::IsMenuCloseDone() {
    return IsMainScreenFadeDone();
}

void MenuNameselectFirst::StartMenuClose() {
    StartMainFadeToBlack(10);
    mFadingOut = TRUE;
}

// Builds the name entry screen: keyboard backgrounds, name window, camera and player figure.
MenuNameselectInput::MenuNameselectInput(const MenuParams &params)
    : MenuBase(params), mToumeiFile(NULL), mKeyBgFile(NULL), mToumeiBg(0), mKeyBg(0), mNameWindow(NULL), mKeys(7),
      mPlayer(NULL), mStandTimer(600), mState(NAMESELECT_INPUT_STATE_FADE_IN), mFadingOut(FALSE) {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, 0);
    vu16 fillValue = 0;
    MIi_CpuClear16(fillValue, mName, 32);
    LoadBgs(0);
    MessageWindowParams windowParams;
    windowParams.mBgNumber = 2;
    windowParams.mCol = 12;
    windowParams.mRow = 5;
    windowParams.mWidth = 10;
    windowParams.mHeight = 2;
    MessageColors textColors = {1, 5, 15};
    windowParams.mTextColors = textColors;
    MessageColors highlightColors = {3, 5, 15};
    windowParams.mHighlightColors = highlightColors;
    windowParams.mFontId = 0;
    windowParams.mStyle = 0;
    mNameWindow = new MessageWindow(&windowParams);
    SetMessageTextOrigin(mNameWindow, 1, 0);
    MessageWindow *spacingWindow = mNameWindow;
    spacingWindow->mCharSpacing = 1;
    spacingWindow->mLineSpacing = 0;
    mNameWindow->mCharDelay = 0;
    MessageWindow *fgmWindow = mNameWindow;
    fgmWindow->mKeyWaitFgmNumber = 0;
    fgmWindow->mEndFgmNumber = 0;
    SetMessageColors(mNameWindow, (MessageColors){1, 7, 0});
    mNameWindow->Reset();
    SetMessageProportional(mNameWindow, FALSE);
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = gNameselectOrthoBounds.mTop;
    mCamera.mBottom = gNameselectOrthoBounds.mBottom;
    mCamera.mFovSinOrLeft = gNameselectOrthoBounds.mLeft;
    mCamera.mFovCosOrRight = gNameselectOrthoBounds.mRight;
    Vec3 cameraPos;
    Vec3 origin;
    Vec3 playerPos;
    SetVec(&cameraPos, 0, 0, 0x1000);
    SetCameraPosition(&mCamera, &cameraPos);
    SetVec(&origin, 0, 0, 0);
    CopyPosition(&mCamera.mLookAt, &origin);
    SetVec(&playerPos, -0x800, 0x400, 0x400);
    mPlayer = new NameselectPlayerS(gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind);
    mPlayer->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    SetBillboardPosition(*mPlayer, playerPos);
    mPlayer->mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    SetNameselectPlayerSDesc(mPlayer, NAMESELECT_PLAYER_DESC_STAND);
    FadeInMainScreen(10);
}

static KeyBgFile gNameselectKeyBgFiles[] = {{"mainmenu/charmake_eisuu.dat", "charmake_eisuuDesc"}};

MenuNameselectInput::~MenuNameselectInput() {
    if (IsMessageWindowAdded(gMessageWindowMgr, mNameWindow) != FALSE) {
        delete mNameWindow;
    }
    if (mPlayer != NULL) {
        delete mPlayer;
    }
    if (mToumeiFile != NULL) {
        FreeBlock(mToumeiFile);
    }
    if (mKeyBgFile != NULL) {
        FreeBlock(mKeyBgFile);
    }
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, 2);
}

// Runs name entry: the player figure's idle motions, typing, then a pose before closing.
s32 MenuNameselectInput::UpdateMenu() {
    if (mFadingOut != 0) {
        if (IsMenuCloseDone() != FALSE) {
            return MENU_ID_NAMESELECT_CONFIRM;
        }
        return MENU_ID_NAMESELECT_INPUT;
    }
    if (mPlayer != NULL) {
        switch (mPlayer->mDescIndex) {
            case NAMESELECT_PLAYER_DESC_STAND:
                mStandTimer--;
                if (mStandTimer == 0) {
                    mStandTimer = 600;
                    SetNameselectPlayerSDesc(mPlayer, NAMESELECT_PLAYER_DESC_STAND2);
                }
                break;
            case NAMESELECT_PLAYER_DESC_STAND2:
                if (mPlayer->mAnim.IsAnimEnding(mPlayer->mData) != FALSE) {
                    SetNameselectPlayerSDesc(mPlayer, NAMESELECT_PLAYER_DESC_STAND);
                }
                break;
        }
        UpdateNameselectPlayerS(mPlayer);
    }
    s32 isDecided = UpdateNameselectSetString(&mKeys, mName);
    switch (mState) {
        case NAMESELECT_INPUT_STATE_FADE_IN:
            if (IsMainScreenFadeDone() != FALSE) {
                mKeys.mEnabled = TRUE;
                mState = NAMESELECT_INPUT_STATE_TYPE;
            }
            break;
        case NAMESELECT_INPUT_STATE_TYPE:
            if (isDecided != 0) {
                // An empty name gets the default one for the player's kind.
                if (mName[0] == 0) {
                    u16 *defaultName;
                    s32 i;
                    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 0) {
                        defaultName = GetKindText(gMessageTextMgr, 21, 0xce0011);
                    } else {
                        defaultName = GetKindText(gMessageTextMgr, 21, 0xce0012);
                    }
                    for (i = 0; defaultName[i] != 0; i++) {
                        mName[i] = defaultName[i];
                    }
                    mKeys.mPos = 6;
                }
                s32 j;
                u16 *name = mName;
                PlayerRecord *record = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]];
                for (j = 0; j < 16; j++) {
                    record->mName[j] = *name++;
                }
                record->mName[15] = 0;
                SetNameselectPlayerSDesc(mPlayer, NAMESELECT_PLAYER_DESC_POSE);
                mKeys.mEnabled = FALSE;
                mState = NAMESELECT_INPUT_STATE_POSE;
            }
            if (mKeys.mPageChanged != 0) {
                LoadBgs(mKeys.mPage);
                mStandTimer = 600;
            }
            if (mKeys.mTextChanged != 0) {
                mNameWindow->Reset();
                if (mName[0] != 0) {
                    RestartMessageWithText(mNameWindow, mName);
                    SetMessageColors(mNameWindow, (MessageColors){1, 7, 0});
                }
                mStandTimer = 600;
            }
            break;
        case NAMESELECT_INPUT_STATE_POSE:
            if (mPlayer->mAnim.IsAnimEnding(mPlayer->mData) != FALSE) {
                mPlayer->mAnim.mFlags |= ANIM_FLAG_PAUSED;
                StartMenuClose();
            }
            break;
        default:
            break;
    }
    return MENU_ID_NAMESELECT_INPUT;
}

void MenuNameselectInput::DrawMenu() {
    if (mCamera.SetupView() != FALSE) {
        if (mPlayer != 0) {
            DrawNameselectPlayerS(mPlayer);
        }
        DrawNameselectSetString(&mKeys);
        mCamera.ReleaseView();
    }
}

BOOL MenuNameselectInput::IsMenuCloseDone() {
    return IsMainScreenFadeDone();
}

void MenuNameselectInput::StartMenuClose() {
    StartMainFadeToBlack(10);
    mFadingOut = TRUE;
}

// Loads the keyboard background of a page, and the shared background the first time.
void MenuNameselectInput::LoadBgs(s32 page) {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    u32 maxSize;
    ClearDataFile(&data);
    InitFile(&file);
    if (mToumeiFile == NULL) {
        OpenCompressibleFile(&file, "menubg/menu_toumei.dat");
        mToumeiFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mToumeiFile, 0);
        DC_FlushRange(mToumeiFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mToumeiFile, GetFileDataSize(&file));
        desc = (BgDesc *) FindDataFileEntry(&data, "menu_toumeiDesc");
        SetBgScreenEntryCount(&mToumeiBg, 0x800);
        SetBgScreenMap(&mToumeiBg, pad_0042);
        InitBg(&mToumeiBg, 2, 0x2c00, 32, 0x800);
        SetupBg(&mToumeiBg, desc, 2, 0, 0);
    }
    // The buffer is sized by the first page's file and used for every page.
    if (mKeyBgFile == NULL) {
        maxSize = 0;
        if (OpenCompressibleFile(&file, gNameselectKeyBgFiles[0].mPath) != FALSE) {
            u32 zero = 0;
            if (GetFileDataSize(&file) > zero) {
                maxSize = GetFileDataSize(&file);
            }
        }
        mKeyBgFile = AllocBlock(((maxSize >> 2) + 1) << 2);
    }
    OpenCompressibleFile(&file, gNameselectKeyBgFiles[page].mPath);
    ReadFileData(&file, mKeyBgFile, 0);
    DC_FlushRange(mKeyBgFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mKeyBgFile, GetFileDataSize(&file));
    BgDesc *keyDesc = (BgDesc *) FindDataFileEntry(&data, gNameselectKeyBgFiles[page].mDescName);
    keyDesc->mPalette->mSize = 32;
    SetBgScreenEntryCount(&mKeyBg, 0x400);
    SetBgScreenMap(&mKeyBg, pad_0042 + 0x800);
    InitBg(&mKeyBg, 3, 0x8000, 128, 0x400);
    SetupBg(&mKeyBg, keyDesc, 3, 0, 0);
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind == 1) {
        s32 paletteData = (s32) keyDesc->mPalette->mData;
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, paletteData + 32,
                                       (*GetBgPaletteBlock(&mKeyBg))->mStart, 32);
    }
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

MenuNameselectConfirm::MenuNameselectConfirm(const MenuParams &params)
    : MenuBase(params), mToumeiFile(NULL), mCharmakeBackFile(NULL), mToumeiBg(0), mCharmakeBackBg(0),
      mMessageWindow(NULL), mPromptButtons(0, 2), mNextMenuId(0), mState(NAMESELECT_CONFIRM_STATE_FADE_IN) {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, 0);
    LoadBgs();
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = gNameselectOrthoBounds.mTop;
    mCamera.mBottom = gNameselectOrthoBounds.mBottom;
    mCamera.mFovSinOrLeft = gNameselectOrthoBounds.mLeft;
    mCamera.mFovCosOrRight = gNameselectOrthoBounds.mRight;
    Vec3 cameraPos;
    Vec3 origin;
    Vec3 playerPos;
    SetVec(&cameraPos, 0, 0, 0x1000);
    SetCameraPosition(&mCamera, &cameraPos);
    SetVec(&origin, 0, 0, 0);
    CopyPosition(&mCamera.mLookAt, &origin);
    mPlayer = new NameselectPlayer(gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mPlayerKind);
    SetVec(&playerPos, 0, -0x3e0, 0x400);
    SetBillboardPosition(*mPlayer, playerPos);
    FadeInMainScreen(10);
}

MenuNameselectConfirm::~MenuNameselectConfirm() {
    if (mToumeiFile != NULL) {
        FreeBlock(mToumeiFile);
    }
    if (mCharmakeBackFile != NULL) {
        FreeBlock(mCharmakeBackFile);
    }
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
        delete mMessageWindow;
    }
    if (mPlayer != NULL) {
        delete mPlayer;
    }
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, 2);
}

// Asks to confirm the name and returns the menu to show once an answer is given.
s32 MenuNameselectConfirm::UpdateMenu() {
    UpdateNameselectPlayer(mPlayer);
    UpdateMenuIcons(&mPromptButtons);
    switch (mState) {
        case NAMESELECT_CONFIRM_STATE_FADE_IN:
            if (IsMainScreenFadeDone() != FALSE) {
                mMessageWindow = ShowMessageWithArgs(6, 0xce0003, 0, 0, 0, 0);
                SetupMessageWindowBg(mMessageWindow, 2);
                MessageWindow *window = mMessageWindow;
                window->mKeyWaitFgmNumber = 0;
                window->mEndFgmNumber = 0;
                mState = NAMESELECT_CONFIRM_STATE_MESSAGE;
            }
            break;
        case NAMESELECT_CONFIRM_STATE_MESSAGE:
            if (IsMessageWindowBusy(6) == FALSE) {
                OpenMenuIcons(&mPromptButtons, 28, 128, 96, 30, 0);
                mState = NAMESELECT_CONFIRM_STATE_CHOOSE;
            }
            break;
        case NAMESELECT_CONFIRM_STATE_CHOOSE: {
            s32 button = GetPromptButton(gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
            switch (button) {
                case MENU_ICON_KIND_YES:
                    mMenuFgm.Play(SE_ENTER_A);
                    mState = NAMESELECT_CONFIRM_STATE_CHOSEN;
                    CloseMenuIcons(&mPromptButtons, (u8) button, MENU_ICON_STATE_RETURN_RELEASE,
                                   MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                    mNextMenuId = MENU_ID_NAMESELECT_FINISH;
                    break;
                case MENU_ICON_KIND_NO:
                    mMenuFgm.Play(SE_CLOSE_B);
                    mState = NAMESELECT_CONFIRM_STATE_CHOSEN;
                    CloseMenuIcons(&mPromptButtons, (u8) button, MENU_ICON_STATE_RETURN_RELEASE,
                                   MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                    mNextMenuId = MENU_ID_NAMESELECT_INPUT;
                    break;
            }
            break;
        }
        case NAMESELECT_CONFIRM_STATE_CHOSEN:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                CloseMessageWindow(6);
                StartMenuClose();
            }
            break;
        case NAMESELECT_CONFIRM_STATE_FADE_OUT:
            if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                delete mMessageWindow;
            }
            if (IsMenuCloseDone() != FALSE) {
                return mNextMenuId;
            }
            break;
    }
    return MENU_ID_NAMESELECT_CONFIRM;
}

void MenuNameselectConfirm::DrawMenu() {
    if (mCamera.SetupView() != FALSE) {
        if (mPlayer != NULL) {
            DrawNameselectPlayer(mPlayer);
        }
        mCamera.ReleaseView();
    }
}

BOOL MenuNameselectConfirm::IsMenuCloseDone() {
    return IsMainScreenFadeDone();
}

void MenuNameselectConfirm::StartMenuClose() {
    StartMainFadeToBlack(10);
    mState = NAMESELECT_CONFIRM_STATE_FADE_OUT;
}

void MenuNameselectConfirm::LoadBgs() {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    ClearDataFile(&data);
    InitFile(&file);
    if (mToumeiFile == NULL) {
        OpenCompressibleFile(&file, "menubg/menu_toumei.dat");
        mToumeiFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mToumeiFile, 0);
        DC_FlushRange(mToumeiFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mToumeiFile, GetFileDataSize(&file));
        desc = (BgDesc *) FindDataFileEntry(&data, "menu_toumeiDesc");
        SetBgScreenEntryCount(&mToumeiBg, 0x800);
        SetBgScreenMap(&mToumeiBg, pad_0042);
        InitBg(&mToumeiBg, 2, 0x2c00, 32, 0x800);
        SetupBg(&mToumeiBg, desc, 2, 0, 0);
    }
    if (mCharmakeBackFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/charmake_back.dat");
        mCharmakeBackFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mCharmakeBackFile, 0);
        DC_FlushRange(mCharmakeBackFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mCharmakeBackFile, GetFileDataSize(&file));
        desc = (BgDesc *) FindDataFileEntry(&data, "charmake_backDesc");
        SetBgScreenEntryCount(&mCharmakeBackBg, 0x400);
        SetBgScreenMap(&mCharmakeBackBg, pad_0042 + 0x800);
        InitBg(&mCharmakeBackBg, 3, 0x8000, 128, 0x400);
        SetupBg(&mCharmakeBackBg, desc, 3, 0, 0);
    }
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

s32 MenuNameselectConfirm::GetPromptButton(s32 x, s32 y) {
    if (IsAnyMenuIconOpen(&mPromptButtons) != FALSE) {
        if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
            s32 button = GetTouchedMenuIcon(&mPromptButtons, x, y);
            if (button != -1) {
                return button;
            }
        }
        if (gMenuKeysEnabled == 1 && mPromptButtons.mOpenTimer == 0) {
            if ((GetPressedKeys(&gInputMgr->mInput) & KEY_A) != 0) {
                return MENU_ICON_KIND_YES;
            }
            if ((GetPressedKeys(&gInputMgr->mInput) & KEY_B) != 0) {
                return MENU_ICON_KIND_NO;
            }
        }
    }
    return -1;
}

MenuNameselectFinish::MenuNameselectFinish(const MenuParams &params) : MenuNameselectBase(params) {
    DataFile data;
    CompressibleFile file;
    u8 *objDesc;
    mTimer = 120;
    mState = NAMESELECT_FINISH_STATE_WAIT;
    mFadingOut = FALSE;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/icon_syoumei.dat");
    mIconFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mIconFile, 0);
    DC_FlushRange(mIconFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mIconFile, GetFileDataSize(&file));
    objDesc = FindDataFileEntry(&data, "standObjDesc");
    mIconObj = new Obj(64);
    SetObjDesc(mIconObj, objDesc, 1, TRUE);
    SetObjAnim(mIconObj, 0);
    SetObjPriority(mIconObj, 3);
    SetObjPosition(mIconObj, 210, 148);
    SetObjParked(mIconObj, TRUE);
    FadeInMainScreen(10);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

MenuNameselectFinish::~MenuNameselectFinish() {
    if (mIconFile != NULL) {
        FreeBlock(mIconFile);
    }
    if (mIconObj != NULL) {
        delete mIconObj;
    }
}

s32 MenuNameselectFinish::UpdateNameselectMenu() {
    if (mFadingOut == 0) {
        switch (mState) {
            case NAMESELECT_FINISH_STATE_WAIT:
                mTimer--;
                if (mTimer == 0) {
                    mState = NAMESELECT_FINISH_STATE_SHOW;
                    mTimer = 120;
                    SetObjParked(mIconObj, FALSE);
                    mFgm.Play(SE_STAMP);
                }
                break;
            case NAMESELECT_FINISH_STATE_SHOW:
                mTimer--;
                if (mTimer == 0) {
                    StartMenuClose();
                }
                break;
        }
    } else if (IsMenuCloseDone() != FALSE) {
        return MENU_ID_EXIT;
    }
    return MENU_ID_NAMESELECT_FINISH;
}

BOOL MenuNameselectFinish::IsMenuCloseDone() {
    if (IsMainScreenFadeDone() != FALSE) {
        if (IsSubScreenFadeDone() != FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}

void MenuNameselectFinish::StartMenuClose() {
    StartMainFadeToBlack(30);
    StartSubFadeToBlack(30);
    mFadingOut = TRUE;
}

void MenuNameselectBase::DrawMenu() {}

s32 MenuNameselectFinish::GetMenuId() {
    return MENU_ID_NAMESELECT_FINISH;
}

s32 MenuNameselectConfirm::GetMenuId() {
    return MENU_ID_NAMESELECT_CONFIRM;
}

s32 MenuNameselectInput::GetMenuId() {
    return MENU_ID_NAMESELECT_INPUT;
}

inline s32 MenuNameselectFirst::GetMenuId() {
    return MENU_ID_NAMESELECT_FIRST;
}

inline MenuNameselectFirst::~MenuNameselectFirst() {}
