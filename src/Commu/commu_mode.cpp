#include "Commu/commu_mode.h"
#include "Commu/text_digest_check.h"
#include "Sprite/billboard_draw.h"
#include "File/data_file_load.h"
#include "Graphics/texture_vram_mgr.h"
#include "overlay_load_start_and_unload.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "display_mode_and_brightness.h"
#include "Mode/sound_mgr_and_game.h"
#include "File/cartridge_data_read.h"
#include "reset_request_and_mac_address.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "background_sprite_and_palette_loading.h"
#include "Wireless/wireless_state.h"
#include "Message/message_window_show_close.h"
#include "Message/text_ids.h"
#include "File/signed_archive.h"
#include "Player/player.h"
#include "Runtime/memory_clear.h"

static EffectMgr *gCommuEffects;

static char gMenuHaishinBDatName[] = "mainmenu/menu_haishin_b.dat";

static char gSeikouObjDescName[] = "seikouObjDesc";

static EggCommand gEggScript3[8] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},    {3, 0, 0, 0},    {2, 0x32, 30, 21},
    {0, 0x32, 0, 0},    {2, 0x32, 30, 0}, {0, 0x32, 0, 0}, {6, 0, 0, 0},
};

// haishin is a delivery sent out to players
static u16 gRecoverEggText[] = L"Recover the Precious Egg!";

static EggCommand gEggScript4[8] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},    {3, 0, 0, 0},    {2, 0x1e, 30, 30},
    {0, 0x1e, 0, 0},    {2, 0x1e, 30, 0}, {0, 0x1e, 0, 0}, {7, 0, 2, 0},
};

static char gYattaObjDescName[] = "yattaObjDesc";

static char gMenuRnet5Up1DatName[] = "mainmenu/menu_rnet5_up1.dat";

static char gMenuRnet5Up2DatName[] = "mainmenu/menu_rnet5_up2.dat";

// kyorokyoro is looking around restlessly; yatta is a cheer of success
static char gActionObjDescName[] = "actionObjDesc";

// seikou is success and biribiri is an electric shock
static char gCommuStandObjDescName[] = "standObjDesc";

static EggCommand gEggScript1[29] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0}, {3, 0, 0, 0},       {0, 0x12c, 0, 0}, {1, 4, 4288, 3840}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 3840, 4288}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4224, 3904}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {1, 4, 3904, 4224}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4160, 3968}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 3968, 4160}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {6, 0, 0, 0},
};

static EggCommand gEggScript2[54] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},      {3, 0, 0, 0},       {0, 0x12c, 0, 0},   {1, 4, 4288, 3840},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3840, 4288}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 4224, 3904}, {0, 4, 0, 0},       {1, 4, 4096, 4096},
    {0, 4, 0, 0},       {1, 4, 3904, 4224}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 3968}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3968, 4160},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {0, 0x10, 0, 0},    {1, 4, 4288, 3840},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3840, 4288}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 4224, 3904}, {0, 4, 0, 0},       {1, 4, 4096, 4096},
    {0, 4, 0, 0},       {1, 4, 3904, 4224}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 3968}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3968, 4160},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {6, 0, 0, 0},
};

static char gBiribiriObjDescName[] = "biribiriObjDesc";

static u32 gErrorTextIds[] = {TEXT_ID_COMMU_DOWNLOADING_FAILED, TEXT_ID_COMMU_MISSION_DATA_CORRUPTED,
                              TEXT_ID_COMMU_ASK_DOWNLOAD_AGAIN, TEXT_ID_COMMU_EGG_TRADE_FAILED};

static ModeCommu *gModeCommu;

static char gMenuRnet1DatName[] = "mainmenu/menu_rnet1.dat";

static char *gHyoujiDescNames[] = {gCommuStandObjDescName, gSeikouObjDescName};

static const WirelessGameParameter gWirelessGameParameter = {{0x16, 1, 0, 0x15}, 0, 0};

static TitleBodyIds gTitleBodyIds[] = {
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_BLUE_JELLY},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_SIGNS_OF_LIFE},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_RIPPLES},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_DID_IT_MOVE},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_APPEARS_LIVELY},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_NO_CHANGES},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_STARTED_TO_GLOW},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_GLOWING_BEAUTIFULLY},
    {TEXT_ID_COMMU_MANAPHY_EGG_WATCH, TEXT_ID_COMMU_EGG_DID_IT_FLASH},
    {TEXT_ID_COMMU_RECRUITMENT_MESSAGE, TEXT_ID_COMMU_SEEKING_TRAINER},
    {TEXT_ID_COMMU_ALERT, TEXT_ID_COMMU_INSERT_DIAMOND_OR_PEARL},
    {TEXT_ID_COMMU_ALERT, TEXT_ID_COMMU_LINKING_WITH_DIAMOND_OR_PEARL},
    {TEXT_ID_COMMU_RESPONSE_FROM_SINNOH, TEXT_ID_COMMU_APPLICATIONS_FROM_SINNOH},
    {TEXT_ID_COMMU_ALERT, TEXT_ID_COMMU_TRANSFER_ONLY_ONCE},
};

static char gKyorokyoroObjDescName[] = "kyorokyoroObjDesc";

static char *gMachineDescNames[] = {gCommuStandObjDescName, gBiribiriObjDescName};

static SubBgFileNames gSubBgFileNames[] = {
    {0, 0},
    {"mainmenu/menu_haishin.dat", gMenuHaishinBDatName},
    {gMenuRnet1DatName, 0},
    {gMenuRnet5Up1DatName, gMenuRnet5Up2DatName},
    {"mainmenu/menu_rnet9_up1.dat", "mainmenu/menu_rnet9_up2.dat"},
    {gMenuRnet5Up1DatName, "mainmenu/password2.dat"},
};

static u16 gBlankText[] = L" ";

static EggCommand gEggScript5[26] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},      {3, 0, 0, 0}, {3, 0, 910, 0},  {0, 1, 0, 0},      {3, 0, 1820, 0},
    {0, 1, 0, 0},       {3, 0, 3641, 0},    {0, 1, 0, 0}, {3, 0, 6372, 0}, {0, 1, 0, 0},      {3, 0, 10012, 0},
    {0, 1, 0, 0},       {3, 0, 64625, 0},   {0, 1, 0, 0}, {3, 0, 910, 0},  {0, 1, 0, 0},      {3, 0, 0, 0},
    {0, 0x26, 0, 0},    {1, 0, 4608, 3712}, {0, 8, 0, 0}, {4, 0, 0, 361},  {5, 0, 0, SE_EGG}, {1, 0, 3264, 4928},
    {0, 0xc, 0, 0},     {8, 0, 0, 0},
};

static EggCommand gEggScript0[29] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0}, {3, 0, 0, 0},       {0, 0x258, 0, 0}, {1, 4, 4160, 4064}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4064, 4160}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 4064}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {1, 4, 4064, 4160}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4128, 4080}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4080, 4128}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {6, 0, 0, 0},
};

#include "Message/menu_font_load.h"

static EggCommand *gEggScripts[] = {
    gEggScript0, gEggScript1, gEggScript2, gEggScript3, gEggScript4, gEggScript5,
};

// hurimuki is turning round, mitsuketa found it, junbi getting ready and zannen too bad
static char *gCharDescNames[] = {
    "walkObjDesc",  "runObjDesc",         "hurimukiObjDesc", gKyorokyoroObjDescName, "mitsuketaObjDesc",
    "junbiObjDesc", gBiribiriObjDescName, gYattaObjDescName, "zannenObjDesc",
};

static char *gEggDescNames[] = {gCommuStandObjDescName, gActionObjDescName};

inline Billboard::Billboard() {
    InitBillboard(this);
}

inline Billboard::~Billboard() {}

void ReceiveBeaconEvent(u32 event) {
    gModeCommu->SetBeaconStatus(event);
}

void CommuAntennaObj::UpdateObj() {
    s32 level = -1;
    if (mVisible != 0) {
        switch (mKind) {
            case COMMU_ANTENNA_BEACON:
                level = GetBeaconLinkLevel();
                break;
            case COMMU_ANTENNA_PEER:
                if (HasConnectedPeer() != FALSE) {
                    level = GetLinkLevelUnlessFinished();
                }
                break;
        }
    }
    if (level < 0) {
        level = 0;
    }
    SetObjAnim(this, level);
}

void CommuAntennaObj::SetVisible(BOOL visible) {
    mVisible = visible;
    if (visible == 0) {
        SetObjPosition(this, 0, 0xe0);
    }
}

CommuCharCtrl::CommuChar::CommuChar(s32 charIndex) {
    DataFile data;
    CompressibleFile file;
    s32 i;
    mFile = 0;
    mEndX = 0;
    mEndY = 0;
    mXPerFrame = 0;
    mYPerFrame = 0;
    mDescIndex = 0;
    mMoving = 0;
    ClearDataFile(&data);
    InitFile(&file);
    if (charIndex == 0) {
        OpenCompressibleFile(&file, "mainmenu/DLplusle.dat");
    } else {
        OpenCompressibleFile(&file, "mainmenu/DLminun.dat");
    }
    mFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mFile, GetFileDataSize(&file));
    for (i = 0; i < 9; i++) {
        mDescs[i] = FindObjDesc(&data, gCharDescNames[i]);
    }
    GetBillboardTexture(*this)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
    SetDesc(mDescIndex);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

CommuCharCtrl::CommuChar::~CommuChar() {
    if (mFile != NULL) {
        FreeBlock(mFile);
    }
}

void CommuCharCtrl::CommuChar::Update() {
    if (mMoving != 0) {
        Vec3 pos = *GetPosition();
        if (pos.x > mEndX) {
            pos.x -= mXPerFrame;
            if (pos.x <= mEndX) {
                pos.x = mEndX;
            }
        } else if (pos.x < mEndX) {
            pos.x += mXPerFrame;
            if (pos.x >= mEndX) {
                pos.x = mEndX;
            }
        }
        if (pos.y > mEndY) {
            pos.y -= mYPerFrame;
            if (pos.y <= mEndY) {
                pos.y = mEndY;
            }
        } else if (pos.y < mEndY) {
            pos.y += mYPerFrame;
            if (pos.y >= mEndY) {
                pos.y = mEndY;
            }
        }
        if (pos.x == mEndX && pos.y == mEndY) {
            mMoving = 0;
        }
        SetBillboardPosition(*this, pos);
    }
    AdvanceBillboardAnim(this);
}

void CommuCharCtrl::CommuChar::DrawWithMaterial() {
    reg_G3_DIF_AMB = PACK_HALFWORDS(0x8000 | COLOR15_WHITE, COLOR15_WHITE);
    reg_G3_SPE_EMI = PACK_HALFWORDS(COLOR15_WHITE, 0);
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(21, 30, 3);
    DrawOrAddZSort(*this, -GetPosition()->y, 3);
}

void CommuCharCtrl::CommuChar::SetDesc(s8 descIndex) {
    mDescIndex = descIndex;
    ResetBillboardAnim(this);
    SetBillboardDescAndRestart(*this, mDescs[mDescIndex]);
}

void CommuCharCtrl::CommuChar::StartMove(s32 endX, s32 endY, s32 speed) {
    Vec3 posOrDistance = *GetPosition();
    if (posOrDistance.x >= endX) {
        SetMirrored(0);
    } else {
        SetMirrored(1);
    }
    s32 distance = posOrDistance.x - endX;
    if (distance < 0) {
        distance = -distance;
    }
    posOrDistance.x = distance;
    distance = posOrDistance.y - endY;
    if (distance < 0) {
        distance = -distance;
    }
    posOrDistance.y = distance;
    mMoving = 1;
    mEndX = endX;
    mEndY = endY;
    mXPerFrame = speed * posOrDistance.x / (posOrDistance.x + posOrDistance.y) + 1;
    mYPerFrame = speed * posOrDistance.y / (posOrDistance.x + posOrDistance.y) + 1;
}

void CommuCharCtrl::CommuChar::SetMirrored(s32 mirrored) {
    if (mirrored != 0) {
        mScale.x = -0x1000;
        mScale.y = 0x1000;
        mScale.z = 0x1000;
    } else {
        mScale.x = 0x1000;
        mScale.y = 0x1000;
        mScale.z = 0x1000;
    }
}

BOOL CommuCharCtrl::CommuChar::IsTapped(s32 touchX, s32 touchY) {
    if (mTappable == 1) {
        if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
            Vec3 screenPos = *GetPosition();
            screenPos.x = (screenPos.x >> 5) + 128;
            screenPos.y = 96 - (screenPos.y >> 5);
            if (touchX >= screenPos.x - 16 && touchX <= screenPos.x + 16 && touchY >= screenPos.y - 48 &&
                touchY <= screenPos.y) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

CommuCharCtrl::CommuCharCtrl() {
    s32 i;
    s32 tick = OS_GetTickLo();
    mRandom = new RandomState(tick | 1);
    for (i = 0; i < 2; i++) {
        mCommuChars[i] = new CommuCharCtrl::CommuChar(i);
        mStates[i] = 0;
        mPrevStates[i] = 0;
    }
}

CommuCharCtrl::~CommuCharCtrl() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (mCommuChars[i] != NULL) {
            delete mCommuChars[i];
        }
    }
    delete mRandom;
}

// Runs the two characters each frame: moves each on when its animation ends or when it is tapped.
void CommuCharCtrl::Update(s32 touchX, s32 touchY) {
    s32 i;
    s32 stopState = 0;
    CommuCharCtrl::CommuChar *p;
    for (i = 0; i < 2; i++) {
        switch (mStates[i]) {
            case CHAR_STATE_WANDER:
                if (mCommuChars[i]->IsTapped(touchX, touchY) != FALSE) {
                    SetState(CHAR_STATE_HURIMUKI, i);
                    break;
                }
            // A wandering character that was not tapped goes on like an entering one.
            case CHAR_STATE_ENTER:
                if (mCommuChars[i]->mMoving == 0) {
                    if ((s8) mCommuChars[i]->mDescIndex != CHAR_DESC_KYOROKYORO ||
                        mCommuChars[i]->mAnim.IsAnimEnding(mCommuChars[i]->mObjDesc) != FALSE) {
                        SetState(CHAR_STATE_WANDER, i);
                    }
                }
                break;
            case CHAR_STATE_HURIMUKI:
                if (mCommuChars[i]->mAnim.IsAnimEnding(mCommuChars[i]->mObjDesc) != FALSE) {
                    SetState(mPrevStates[i], i);
                }
                break;
            case CHAR_STATE_KYOROKYORO:
                if (mCommuChars[i]->IsTapped(touchX, touchY) != FALSE) {
                    SetState(CHAR_STATE_HURIMUKI, i);
                    break;
                }
                p = mCommuChars[i];
                if (p->mMoving == 0) {
                    if ((s8) p->mDescIndex == CHAR_DESC_KYOROKYORO) {
                        if (p->mAnim.IsAnimEnding(p->mObjDesc) == FALSE) {
                            break;
                        }
                    }
                    SetState(CHAR_STATE_KYOROKYORO, i);
                }
                break;
            case CHAR_STATE_MITSUKETA:
                if (mCommuChars[i]->mAnim.IsAnimEnding(mCommuChars[i]->mObjDesc) != FALSE) {
                    SetState(CHAR_STATE_JUNBI, i);
                }
                break;
            case CHAR_STATE_JUNBI:
                if (mCommuChars[i]->mMoving == 0) {
                    if ((s8) mCommuChars[i]->mDescIndex != CHAR_DESC_JUNBI) {
                        SetState(CHAR_STATE_JUNBI, i);
                    }
                }
                break;
            case CHAR_STATE_BIRIBIRI:
                if (mCommuChars[i]->mMoving == 0) {
                    if ((s8) mCommuChars[i]->mDescIndex != CHAR_DESC_BIRIBIRI) {
                        SetState(CHAR_STATE_BIRIBIRI, i);
                    }
                }
                break;
            case CHAR_STATE_LEAVE:
                if (mCommuChars[i]->mMoving == 0) {
                    SetState(stopState, i);
                }
                break;
        }
        mCommuChars[i]->Update();
    }
}

void CommuCharCtrl::Draw() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mCommuChars[i]->DrawWithMaterial();
    }
}

void CommuCharCtrl::SetAllStates(s32 state) {
    s32 i;
    for (i = 0; i < 2; i++) {
        SetState(state, i);
    }
}

// Gives one of the two connection screen characters a new action, animation and movement.
void CommuCharCtrl::SetState(s32 state, s32 index) {
    s32 endY;
    s32 otherEndX;
    s32 otherEndY;
    s32 lookOtherEndX;
    s32 lookOtherEndY;
    Vec3 pos;
    Vec3 otherPos;
    s32 endX;
    s32 i;
    pos.x = pos.y = pos.z = 0;
    otherPos.x = otherPos.y = otherPos.z = 0;
    mPrevStates[index] = mStates[index];
    mStates[index] = state;
    switch (mStates[index]) {
        case CHAR_STATE_STOP:
            mCommuChars[index]->mMoving = 0;
            break;
        // The first comes in from the left, the second from the right.
        case CHAR_STATE_ENTER:
            if (index == 0) {
                pos.x = -0x1000;
                pos.y = -0x400;
                pos.z = 0x400;
                SetBillboardPosition(*mCommuChars[index], pos);
                mCommuChars[index]->StartMove(-0x700, -0x400, 32);
            } else {
                pos.x = 0x1000;
                pos.y = -0x400;
                pos.z = 0x400;
                SetBillboardPosition(*mCommuChars[index], pos);
                mCommuChars[index]->StartMove(0x700, -0x400, 32);
            }
            mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
            mCommuChars[index]->mTappable = 1;
            break;
        case CHAR_STATE_WANDER:
            CopyPosition(&pos, mCommuChars[index]->GetPosition());
            if (index == 0) {
                otherEndX = mCommuChars[1]->mEndX;
                otherEndY = mCommuChars[1]->mEndY;
                CopyPosition(&otherPos, mCommuChars[1]->GetPosition());
            } else {
                otherEndX = mCommuChars[0]->mEndX;
                otherEndY = mCommuChars[0]->mEndY;
                CopyPosition(&otherPos, mCommuChars[0]->GetPosition());
            }
            // Try a few random spots for one whose path does not cross the other character's.
            for (i = 0; i < 10; i++) {
                endX = (RandomBelow(mRandom, 5) * 44 - 96) << 5;
                endY = (RandomBelow(mRandom, 4) * 24 - 44) << 5;
                if (DoPathsCross(pos.x, pos.y, endX, endY, otherPos.x, pos.y, otherEndX, otherEndY) == FALSE) {
                    break;
                }
            }
            if (i == 10 || pos.x == endX) {
                mCommuChars[index]->mMoving = 0;
                mCommuChars[index]->SetDesc(CHAR_DESC_KYOROKYORO);
            } else {
                s32 distance = pos.x - endX;
                if (distance < 0) {
                    distance = -distance;
                }
                // Run if the new spot is far to the side, walk if it is near.
                if (distance > 0x800) {
                    mCommuChars[index]->StartMove(endX, endY, 32);
                    mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
                } else {
                    mCommuChars[index]->StartMove(endX, endY, 8);
                    mCommuChars[index]->SetDesc(CHAR_DESC_WALK);
                }
            }
            break;
        case CHAR_STATE_HURIMUKI:
            mCommuChars[index]->SetDesc(CHAR_DESC_HURIMUKI);
            mCommuChars[index]->mMoving = 0;
            break;
        case CHAR_STATE_KYOROKYORO:
            // The first request only looks around; asking again sets off running.
            if ((s8) mCommuChars[index]->mDescIndex != CHAR_DESC_KYOROKYORO) {
                mCommuChars[index]->mMoving = 0;
                mCommuChars[index]->SetDesc(CHAR_DESC_KYOROKYORO);
            } else {
                CopyPosition(&pos, mCommuChars[index]->GetPosition());
                if (index == 0) {
                    lookOtherEndX = mCommuChars[1]->mEndX;
                    lookOtherEndY = mCommuChars[1]->mEndY;
                    CopyPosition(&otherPos, mCommuChars[1]->GetPosition());
                } else {
                    lookOtherEndX = mCommuChars[0]->mEndX;
                    lookOtherEndY = mCommuChars[0]->mEndY;
                    CopyPosition(&otherPos, mCommuChars[0]->GetPosition());
                }
                for (i = 0; i < 10; i++) {
                    endX = (RandomBelow(mRandom, 5) * 44 - 96) << 5;
                    endY = (RandomBelow(mRandom, 4) * 24 - 44) << 5;
                    if (DoPathsCross(pos.x, pos.y, endX, endY, otherPos.x, pos.y, lookOtherEndX, lookOtherEndY) ==
                        FALSE) {
                        break;
                    }
                }
                if (i == 10 || pos.x == endX) {
                    mCommuChars[index]->mMoving = 0;
                    mCommuChars[index]->SetDesc(CHAR_DESC_KYOROKYORO);
                } else {
                    mCommuChars[index]->StartMove(endX, endY, 32);
                    mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
                }
            }
            break;
        case CHAR_STATE_MITSUKETA:
            mCommuChars[index]->mMoving = 0;
            mCommuChars[index]->SetDesc(CHAR_DESC_MITSUKETA);
            break;
        case CHAR_STATE_JUNBI:
            CopyPosition(&pos, mCommuChars[index]->GetPosition());
            if (index == 0) {
                // Return to its own side first; it strikes the pose once there.
                if (pos.x != -0x700) {
                    mCommuChars[index]->StartMove(-0x700, -0x400, 64);
                    mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
                    break;
                }
            } else {
                if (pos.x != 0x700) {
                    mCommuChars[index]->StartMove(0x700, -0x400, 32);
                    mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
                    break;
                }
            }
            mCommuChars[index]->SetMirrored(0);
            mCommuChars[index]->mMoving = 0;
            mCommuChars[index]->SetDesc(CHAR_DESC_JUNBI);
            break;
        case CHAR_STATE_BIRIBIRI:
            CopyPosition(&pos, mCommuChars[index]->GetPosition());
            if (index == 0) {
                if (pos.x != -0x700) {
                    mCommuChars[index]->StartMove(-0x700, -0x400, 32);
                    mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
                    break;
                }
            } else {
                if (pos.x != 0x700) {
                    mCommuChars[index]->StartMove(0x700, -0x400, 32);
                    mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
                    break;
                }
            }
            mCommuChars[index]->SetMirrored(0);
            mCommuChars[index]->mMoving = 0;
            mCommuChars[index]->SetDesc(CHAR_DESC_BIRIBIRI);
            break;
        case CHAR_STATE_YATTA:
            mCommuChars[index]->SetMirrored(0);
            mCommuChars[index]->mMoving = 0;
            mCommuChars[index]->SetDesc(CHAR_DESC_YATTA);
            break;
        case CHAR_STATE_ZANNEN:
            mCommuChars[index]->SetMirrored(0);
            mCommuChars[index]->mMoving = 0;
            mCommuChars[index]->SetDesc(CHAR_DESC_ZANNEN);
            break;
        // Run off toward the nearest corner.
        case CHAR_STATE_LEAVE:
            CopyPosition(&pos, mCommuChars[index]->GetPosition());
            if (pos.x < 0) {
                endX = -0x1000;
            } else {
                endX = 0x1000;
            }
            if (pos.y < 0) {
                endY = -0xc00;
            } else {
                endY = 0xc00;
            }
            mCommuChars[index]->StartMove(endX, endY, 128);
            mCommuChars[index]->SetDesc(CHAR_DESC_RUN);
            break;
    }
}

// true when the walking paths look crossed or both end at the same x or y
BOOL CommuCharCtrl::DoPathsCross(s32 fromX, s32 fromY, s32 toX, s32 toY, s32 otherFromX, s32 otherFromY, s32 otherToX,
                                 s32 otherToY) {
    s32 deltaY;
    s32 deltaX;
    s32 crossTermX;
    s32 crossTermY;
    s32 isOtherEndNegative;
    s32 otherStartCross;
    u32 startCross;
    if (toX == otherToX || toY == otherToY) {
        return TRUE;
    }
    if (fromX >= toX) {
        if (fromX < otherFromX && fromX < otherToX || toX > otherFromX && toX > otherToX) {
            return FALSE;
        }
    } else {
        if (toX < otherFromX && toX < otherToX || fromX > otherFromX && fromX > otherToX) {
            return FALSE;
        }
    }
    if (fromY >= toY) {
        if (fromY < otherFromY && fromY < otherToY || toY > otherFromY && toY > otherToY) {
            return FALSE;
        }
    } else {
        if (toY < otherFromY && toY < otherToY || fromY > otherFromY && fromY > otherToY) {
            return FALSE;
        }
    }
    deltaY = fromY - toY;
    deltaX = fromX - toX;
    crossTermX = deltaX;
    crossTermX *= otherToY - fromY;
    crossTermY = deltaY;
    crossTermY *= fromX - otherToX;
    if (crossTermX + crossTermY < 0) {
        isOtherEndNegative = 1;
    } else {
        isOtherEndNegative = 0;
    }
    deltaX *= otherFromY - fromY;
    deltaY *= fromX - otherFromX;
    otherStartCross = deltaX + deltaY;
    if (otherStartCross * isOtherEndNegative != 0) {
        return TRUE;
    }
    {
        s32 otherDeltaY = otherFromY - otherToY;
        s32 otherDeltaX = otherFromX - otherToX;
        s32 endCross = otherDeltaX * (toY - otherFromY) + otherDeltaY * (otherFromX - toX);
        s32 isEndNegative;
        if (endCross < 0) {
            isEndNegative = 1;
        } else {
            isEndNegative = 0;
        }
        startCross = otherDeltaX * (fromY - otherFromY) + otherDeltaY * (otherFromX - fromX);
        if (startCross * isEndNegative != 0) {
            return TRUE;
        }
        return FALSE;
    }
}

CommuMachineCtrl::CommuMachine::CommuMachine(s32 machineKind) {
    DataFile data;
    CompressibleFile file;
    s32 i;
    mFile = 0;
    mEndY = 0;
    mYPerFrame = 0;
    mDescIndex = 0;
    mMoving = 0;
    ClearDataFile(&data);
    InitFile(&file);
    if (machineKind == 0) {
        OpenCompressibleFile(&file, "mainmenu/DLmachine.dat");
        mFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mFile, 0);
        DC_FlushRange(mFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mFile, GetFileDataSize(&file));
        for (i = 0; i < 2; i++) {
            mDescs[i] = FindObjDesc(&data, gMachineDescNames[i]);
        }
    } else {
        OpenCompressibleFile(&file, "mainmenu/DLmachine_hyouji.dat");
        mFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mFile, 0);
        DC_FlushRange(mFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mFile, GetFileDataSize(&file));
        for (i = 0; i < 2; i++) {
            mDescs[i] = FindObjDesc(&data, gHyoujiDescNames[i]);
        }
    }
    GetBillboardTexture(*this)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
    SetDesc(mDescIndex);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

CommuMachineCtrl::CommuMachine::~CommuMachine() {
    if (mFile != NULL) {
        FreeBlock(mFile);
    }
}

void CommuMachineCtrl::CommuMachine::Update() {
    if (mMoving != 0) {
        Vec3 position = *GetPosition();
        if (position.y != mEndY) {
            if (mYPerFrame != 0xc0) {
                mYPerFrame += 16;
                if (mYPerFrame > 0xc0) {
                    mYPerFrame = 0xc0;
                }
            }
            if (position.y > mEndY) {
                position.y -= mYPerFrame;
                if (position.y <= mEndY) {
                    position.y = mEndY;
                    mMoving = 0;
                }
            } else if (position.y < mEndY) {
                position.y += mYPerFrame;
                if (position.y >= mEndY) {
                    position.y = mEndY;
                    mMoving = 0;
                }
            }
        }
        SetBillboardPosition(*this, position);
    }
    AdvanceBillboardAnim(this);
}

void CommuMachineCtrl::CommuMachine::DrawWithMaterial() {
    reg_G3_DIF_AMB = PACK_HALFWORDS(0x8000 | COLOR15_WHITE, COLOR15_WHITE);
    reg_G3_SPE_EMI = PACK_HALFWORDS(COLOR15_WHITE, 0);
    reg_G3_POLYGON_ATTR = POLYGON_ATTRIBUTES(21, 30, 3);
    Draw();
}

void CommuMachineCtrl::CommuMachine::SetDesc(s8 descIndex) {
    mDescIndex = descIndex;
    ResetBillboardAnim(this);
    SetBillboardDescAndRestart(*this, mDescs[descIndex]);
}

void CommuMachineCtrl::CommuMachine::StartMove(s32 endY) {
    mEndY = endY;
    mMoving = 1;
}

CommuMachineCtrl::CommuMachineCtrl() : mHyouji(1), mMachine(0) {
    Vec3 pos;
    pos.z = 0;
    pos.y = 0;
    pos.x = 0;
    pos.x = 0;
    pos.y = 0xc00;
    pos.z = 0x400;
    SetBillboardPosition(mHyouji, pos);
    mHyouji.mAnim.mFlags |= ANIM_FLAG_PAUSED;
    SetBillboardPosition(mMachine, pos);
    mMachine.mAnim.mFlags |= ANIM_FLAG_PAUSED;
}

void CommuMachineCtrl::Update() {
    mHyouji.Update();
    mMachine.Update();
}

void CommuMachineCtrl::Draw() {
    mHyouji.DrawWithMaterial();
    mMachine.DrawWithMaterial();
}

void CommuMachineCtrl::Lower(BOOL atOnce) {
    if (atOnce == 0) {
        mHyouji.StartMove(0xfffffc00);
        mMachine.StartMove(0xfffffc00);
    } else {
        Vec3 pos;
        pos.z = 0;
        pos.y = 0;
        pos.x = 0;
        pos.x = 0;
        pos.y = 0xfffffc00;
        pos.z = 0x400;
        SetBillboardPosition(mHyouji, pos);
        SetBillboardPosition(mMachine, pos);
    }
}

void CommuMachineCtrl::SetMachineDesc(s32 descIndex) {
    mMachine.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    mMachine.SetDesc(descIndex);
}

void CommuMachineCtrl::CommuMachine::SetDescAndLevel(s32 descIndex, s32 level) {
    mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    if (descIndex == 1) {
        SetAnim(&mAnim, mObjDesc, 0);
        SetDesc(descIndex);
        return;
    }
    if (descIndex != mDescIndex) {
        SetDesc(descIndex);
    }
    SetAnim(&mAnim, mObjDesc, level);
}

CommuEggCtrl::CommuEgg::CommuEgg(u8 eggIndex) : mScript(0), mEffectEmitter(0), mEffectSerial(0) {
    mEndY = 0;
    mYPerFrame = 0;
    mScaleX = 0x1000;
    mScaleY = 0x1000;
    mEndScaleX = 0x1000;
    mEndScaleY = 0x1000;
    mScaleTimer = 0;
    mAlpha = 0;
    mEndAlpha = 0;
    mAlphaTimer = 0;
    mCurrentAngle = 0;
    mEndAngle = 0;
    mAngleTimer = 0;
    mScriptPos = 0;
    mScriptTimer = 0;
    mIndex = eggIndex;
    mMoving = 0;
    GetBillboardTexture(*this)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
}

// Advances the egg one frame: its script, then any move, resize, fade or turn under way.
void CommuEggCtrl::CommuEgg::Update() {
    ExecScript();
    AdvanceBillboardAnim(this);
    if (mMoving != 0) {
        Vec3 position = *GetPosition();
        if (position.y != mEndY) {
            if (position.y > mEndY) {
                position.y -= mYPerFrame;
                if (position.y <= mEndY) {
                    position.y = mEndY;
                    mMoving = 0;
                }
            } else if (position.y < mEndY) {
                position.y += mYPerFrame;
                if (position.y >= mEndY) {
                    position.y = mEndY;
                    mMoving = 0;
                }
            }
        }
        SetBillboardPosition(*this, position);
    }
    if (mScaleTimer != 0) {
        s32 scaleStepY = (mEndScaleY - mScaleY) / mScaleTimer;
        mScaleX += (mEndScaleX - mScaleX) / mScaleTimer;
        mScaleY += scaleStepY;
        mScaleTimer--;
        s32 scaleY = mScaleY;
        mScale.x = mScaleX;
        mScale.y = scaleY;
        mScale.z = 0x1000;
    }
    if (mAlphaTimer != 0) {
        mAlpha += (mEndAlpha - mAlpha) / mAlphaTimer;
        mAlphaTimer--;
    }
    if (mAngleTimer != 0) {
        mCurrentAngle += (mEndAngle - mCurrentAngle) / mAngleTimer;
        mAngleTimer--;
        mAngle = mCurrentAngle;
    }
}

void CommuEggCtrl::CommuEgg::DrawWithAlpha() {
    s32 alpha = mAlpha >> 12;
    if (alpha != 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, 21, alpha, 0);
        DrawOrAddZSort(*this, GetPosition()->z, 3);
    }
}

void CommuEggCtrl::CommuEgg::SetDesc(ObjDescEntry *desc) {
    ResetBillboardAnim(this);
    SetBillboardDescAndRestart(*this, desc);
    SetAnim(&mAnim, mObjDesc, mIndex);
}

void CommuEggCtrl::CommuEgg::StartMove(s32 endY) {
    mEndY = endY;
    mYPerFrame = 0x140;
    mMoving = 1;
}

void CommuEggCtrl::CommuEgg::StartAlpha(s32 alpha, s32 frames) {
    s32 alphaFx = alpha << 12;
    mEndAlpha = alphaFx;
    mAlphaTimer = frames;
    if (frames == 0) {
        mAlpha = alphaFx;
    }
}

void CommuEggCtrl::CommuEgg::StartScale(s32 scaleX, s32 scaleY, s32 frames) {
    mEndScaleX = scaleX;
    mEndScaleY = scaleY;
    mScaleTimer = frames;
    if (frames == 0) {
        mScaleX = scaleX;
        mScaleY = scaleY;
        s32 appliedY = mScaleY;
        mScale.x = mScaleX;
        mScale.y = appliedY;
        mScale.z = 0x1000;
    }
}

void CommuEggCtrl::CommuEgg::StartAngle(s32 angle, s32 frames) {
    mEndAngle = angle;
    mAngleTimer = frames;
    if (frames == 0) {
        mCurrentAngle = angle;
        mAngle = mCurrentAngle;
    }
}

void CommuEggCtrl::CommuEgg::SetScript(s32 scriptIndex) {
    if (scriptIndex == -1) {
        mScript = 0;
    } else {
        mScript = gEggScripts[scriptIndex];
    }
    mScriptPos = 0;
    mScriptTimer = 0;
}

// Runs the script of the egg until it reaches a wait or the script ends.
void CommuEggCtrl::CommuEgg::ExecScript() {
    EffectHandle effect;
    if (mScript == 0) {
        return;
    }
    if (mScriptTimer != 0) {
        mScriptTimer = mScriptTimer - 1;
    }
    if (mScriptTimer == 0) {
        while (mScriptTimer == 0) {
            s32 pos = mScriptPos;
            EggCommand *command = &mScript[pos];
            switch (mScript[pos].mCommand) {
                case COMMU_EGG_COMMAND_WAIT:
                    mScriptPos++;
                    mScriptTimer = mScript[(u32) pos].mFrameCount;
                    break;
                case COMMU_EGG_COMMAND_SCALE:
                    StartScale(command->mFirstArg, command->mSecondArg, command->mFrameCount);
                    mScriptPos++;
                    break;
                // Some commands differ, or are skipped, by which of the eggs this is.
                case COMMU_EGG_COMMAND_ALPHA:
                    if (mIndex == 0) {
                        StartAlpha(command->mFirstArg, command->mFrameCount);
                    } else if (mIndex == 1) {
                        StartAlpha(command->mSecondArg, command->mFrameCount);
                    }
                    mScriptPos++;
                    break;
                case COMMU_EGG_COMMAND_ANGLE:
                    StartAngle(command->mFirstArg, command->mFrameCount);
                    mScriptPos++;
                    break;
                case COMMU_EGG_COMMAND_EFFECT:
                    if (mIndex == command->mFirstArg) {
                        SetEffectHandle(&effect,
                                        SpawnEffect(gCommuEffects, command->mSecondArg, 0, 0, 0, 0, 0xffff, 0, 0, 6));
                        mEffectEmitter = effect.mEmitter;
                        mEffectSerial = effect.mSerial;
                    }
                    mScriptPos++;
                    break;
                case COMMU_EGG_COMMAND_FGM:
                    if (mIndex == command->mFirstArg) {
                        mFgmHandle.Play(command->mSecondArg);
                    }
                    mScriptPos++;
                    break;
                case COMMU_EGG_COMMAND_LOOP:
                    mScriptPos = 0;
                    break;
                case COMMU_EGG_COMMAND_SET_SCRIPT:
                    SetScript(command->mFirstArg);
                    break;
                case COMMU_EGG_COMMAND_END:
                    mScript = 0;
                    mScriptTimer = -1;
                    break;
            }
        }
    }
}

CommuEggCtrl::CommuEggCtrl() {
    DataFile data;
    CompressibleFile file;
    u8 i;
    s32 j;
    mFile = NULL;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/tamago.dat");
    mFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mFile, GetFileDataSize(&file));
    for (j = 0; j < 2; j++) {
        mDescs[j] = FindObjDesc(&data, gEggDescNames[j]);
    }
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
    for (i = 0; i < 2; i++) {
        mEggs[i] = new CommuEggCtrl::CommuEgg(i);
        mStates[i] = COMMU_EGG_STATE_RESET;
        mPrevStates[i] = COMMU_EGG_STATE_RESET;
        ResetPosition(i);
    }
}

CommuEggCtrl::~CommuEggCtrl() {
    u8 i;
    for (i = 0; i < 2; i++) {
        if (mEggs[i] != NULL) {
            delete mEggs[i];
        }
    }
    if (mFile != NULL) {
        FreeBlock(mFile);
    }
}

void CommuEggCtrl::Update() {
    s32 i;
    s32 resetState = COMMU_EGG_STATE_RESET;
    s32 stopState = COMMU_EGG_STATE_RESET;
    s32 noScript = -1;
    for (i = 0; i < 2; i++) {
        mEggs[i]->Update();
        switch (mStates[i]) {
            case COMMU_EGG_STATE_MOVE_IN:
                if (mEggs[i]->mMoving == 0) {
                    SetState(COMMU_EGG_STATE_STAY, i);
                }
                break;
            case 7: {
                CommuEggCtrl::CommuEgg *egg = mEggs[i];
                if (egg->mAnim.IsAnimEnding(egg->mObjDesc) != FALSE) {
                    SetState(resetState, i);
                }
                break;
            }
            case COMMU_EGG_STATE_MOVE_OUT:
                if (mEggs[i]->mMoving == 0) {
                    SetState(stopState, i);
                    SetAllScripts(noScript);
                }
                break;
        }
    }
}

void CommuEggCtrl::Draw() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mEggs[i]->DrawWithAlpha();
    }
}

void CommuEggCtrl::ResetPosition(s32 index) {
    Vec3 pos;
    pos.z = 0;
    pos.y = 0;
    pos.x = 0;
    if (index == 0) {
        pos.x = -128;
        pos.y = 0x1200;
        pos.z = 0x200;
    } else {
        pos.x = -128;
        pos.y = 0x1200;
        pos.z = 0x400;
    }
    SetBillboardPosition(*mEggs[index], pos);
}

void CommuEggCtrl::SetAllStates(s32 state) {
    s32 i;
    for (i = 0; i < 2; i++) {
        SetState(state, i);
    }
}

// Puts one egg in a state and starts the script or movement that goes with it.
void CommuEggCtrl::SetState(s32 state, s32 index) {
    mPrevStates[index] = mStates[index];
    mStates[index] = state;
    switch (mStates[index]) {
        case COMMU_EGG_STATE_RESET:
            ResetPosition(index);
            mEggs[index]->SetDesc(mDescs[0]);
            mEggs[index]->mMoving = 0;
            break;
        case COMMU_EGG_STATE_MOVE_IN:
            ResetPosition(index);
            mEggs[index]->StartMove(0x200);
            mEggs[index]->SetDesc(mDescs[0]);
            mEggs[index]->SetScript(0);
            break;
        case 2:
            mEggs[index]->SetScript(0);
            break;
        case 3:
            mEggs[index]->SetScript(1);
            break;
        case 4:
            mEggs[index]->SetScript(2);
            break;
        case 5:
            mEggs[index]->SetScript(3);
            break;
        case 6:
            mEggs[index]->SetScript(4);
            break;
        case 7:
            if (index == 0) {
                mEggs[index]->SetDesc(mDescs[1]);
            }
            mEggs[index]->SetScript(5);
            break;
        case COMMU_EGG_STATE_MOVE_OUT:
            mEggs[index]->StartMove(-0xe00);
            break;
        case COMMU_EGG_STATE_STAY:
            break;
    }
}

void CommuEggCtrl::SetAllScripts(s32 scriptIndex) {
    s32 i;
    for (i = 0; i < 2; i++) {
        mEggs[i]->SetScript(scriptIndex);
    }
}

void CommuScrollBarCtrl::CommuArrowObj::UpdateObj() {
    ScrollBarBase::ArrowObj::UpdateObj();
    if (mShowTimer != 0) {
        mShowTimer -= 1;
        if (mShowTimer == 0) {
            SetTouchObjParked(this, TRUE);
        }
    }
}

void CommuScrollBarCtrl::CommuArrowObj::ShowBriefly() {
    mShowTimer = 10;
    SetTouchObjParked(this, FALSE);
}

CommuScrollBarCtrl::CommuScrollBarCtrl(s32 pageRows) : ScrollBarBase(pageRows) {
    s32 i;
    mFile = 0;
    for (i = 0; i < 4; i++) {
        mArrowObjs[i] = 0;
    }
}

CommuScrollBarCtrl::~CommuScrollBarCtrl() {
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (mArrowObjs[i] != 0) {
            delete mArrowObjs[i];
        }
    }
    if (mFile != NULL) {
        FreeBlock(mFile);
    }
}

void CommuScrollBarCtrl::UpdateParts(s32 input, u32 touchY) {
    switch (input) {
        case SCROLL_BAR_INPUT_KNOB:
            mScroll = ComputeScrollFromTouch(this, touchY, 42, 115);
            if (mScrollMax != 0) {
                if (touchY < 50) {
                    SetObjPosition(mArrowObjs[0], 240, 50);
                } else if (touchY > 123) {
                    SetObjPosition(mArrowObjs[0], 240, 123);
                } else {
                    SetObjPosition(mArrowObjs[0], 240, touchY);
                }
            }
            break;
        case SCROLL_BAR_INPUT_ROW_UP:
            mArrowObjs[1]->ShowBriefly();
            break;
        case SCROLL_BAR_INPUT_ROW_DOWN:
            mArrowObjs[2]->ShowBriefly();
            break;
    }
}

// Loads the four scroll arrows of the list, building only those that are missing.
void CommuScrollBarCtrl::InitArrows() {
    DataFile data;
    CompressibleFile file;
    CommuScrollBarCtrl::CommuArrowObj *arrow;
    u8 *desc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/icon_rnet_obj.dat");
    if (mFile == NULL) {
        mFile = AllocBlock(GetFileBufferSize(&file, 1));
    }
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    if (mArrowObjs[0] == 0) {
        arrow = new CommuArrowObj(0);
        mArrowObjs[0] = arrow;
        SetObjDesc(mArrowObjs[0], desc, 2, TRUE);
        SetObjPosition(mArrowObjs[0], 240, 50);
        SetScrollArrowRestAnim(mArrowObjs[0], 1);
        SetTouchObjArea(mArrowObjs[0], TOUCH_AREA_AT_OBJ, -12, -8, 6, 8);
        mArrowObjs[0]->mTouchEnabled = 1;
        SetTouchObjParked(mArrowObjs[0], TRUE);
        SetObjPriority(mArrowObjs[0], 2);
    }
    if (mArrowObjs[1] == 0) {
        arrow = new CommuArrowObj(*mArrowObjs[0]);
        mArrowObjs[1] = arrow;
        SetScrollArrowRestAnim(mArrowObjs[1], 3);
        SetObjPosition(mArrowObjs[1], 240, 36);
        SetTouchObjArea(mArrowObjs[1], TOUCH_AREA_AT_OBJ, -12, -8, 6, 8);
    }
    if (mArrowObjs[2] == 0) {
        arrow = new CommuArrowObj(*mArrowObjs[0]);
        mArrowObjs[2] = arrow;
        SetScrollArrowRestAnim(mArrowObjs[2], 4);
        SetObjPosition(mArrowObjs[2], 240, 138);
        SetTouchObjArea(mArrowObjs[2], TOUCH_AREA_AT_OBJ, -12, -8, 6, 8);
    }
    if (mArrowObjs[3] == 0) {
        arrow = new CommuArrowObj(*mArrowObjs[0]);
        mArrowObjs[3] = arrow;
        SetScrollArrowRestAnim(mArrowObjs[3], 0);
        SetObjPosition(mArrowObjs[3], 231, 29);
        SetTouchObjArea(mArrowObjs[3], TOUCH_AREA_ON_SCREEN, 227, 42, 243, 131);
        SetObjPriority(mArrowObjs[3], 3);
    }
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void CommuScrollBarCtrl::SetParked(BOOL parked) {
    SetTouchObjParked(mArrowObjs[0], parked);
    if (parked == 1) {
        SetTouchObjParked(mArrowObjs[1], parked);
        SetTouchObjParked(mArrowObjs[2], parked);
    }
    SetTouchObjParked(mArrowObjs[3], parked);
    mEnabled = parked == 0 ? TRUE : FALSE;
}

void CommuScrollBarCtrl::RefreshKnob() {
    SetObjPosition(mArrowObjs[0], 240, mScroll * 73 / mScrollMax + 50);
}

s32 CommuScrollBarCtrl::GetInput(s32 touchX, s32 touchY) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
        if (IsPointInTouchArea(mArrowObjs[0], touchX, touchY) != FALSE) {
            return SCROLL_BAR_INPUT_KNOB;
        }
    }
    if ((mArrowHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) ||
        (mArrowHeld != 0 && (GetRepeatKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0)) {
        for (i = 1; i < 3; i++) {
            if (IsPointInTouchArea(mArrowObjs[i], touchX, touchY) != FALSE) {
                mArrowHeld = 1;
                return i;
            }
        }
        mArrowHeld = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & KEY_TOUCH) == 0) {
        mArrowHeld = 0;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & KEY_UP) != 0) {
        return SCROLL_BAR_INPUT_ROW_UP;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & KEY_DOWN) != 0) {
        return SCROLL_BAR_INPUT_ROW_DOWN;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & KEY_LEFT) != 0) {
        return SCROLL_BAR_INPUT_PAGE_UP;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & KEY_RIGHT) != 0) {
        return SCROLL_BAR_INPUT_PAGE_DOWN;
    }
    return -1;
}

s32 CommuScrollBarCtrl::GetDraggedScroll(u32 touchX, u32 touchY) {
    if ((mBarHeld == 0 && (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) ||
        (mBarHeld != 0 && (GetRepeatKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0)) {
        if (IsPointInTouchArea(mArrowObjs[3], touchX, touchY) != FALSE) {
            mBarHeld = 1;
            return ComputeScrollFromTouch(this, touchY, 42, 115);
        }
        mBarHeld = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & KEY_TOUCH) == 0) {
        mBarHeld = 0;
    }
    return -1;
}

CommuSetString::CommuSetString(u8 maxLength) {
    DataFile data;
    CompressibleFile file;
    u8 *desc;
    mKeyCursor = NULL;
    mPosCursor = NULL;
    mPosObj = NULL;
    mTextObj = NULL;
    mCursorFile = NULL;
    mPasswordCursorFile = NULL;
    mMaxLength = maxLength;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/charmake_cursor.dat");
    mCursorFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mCursorFile, 0);
    DC_FlushRange(mCursorFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mCursorFile, GetFileDataSize(&file));
    desc = FindDataFileEntry(&data, gCommuStandObjDescName);
    mKeyCursor = new CommuSetString::CommuCursor((ObjDescEntry *) desc);
    OpenCompressibleFile(&file, "mainmenu/password_cursor.dat");
    mPasswordCursorFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mPasswordCursorFile, 0);
    DC_FlushRange(mPasswordCursorFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mPasswordCursorFile, GetFileDataSize(&file));
    desc = FindDataFileEntry(&data, gCommuStandObjDescName);
    mPosCursor = new CommuSetString::CommuCursorSub(desc);
    mPosObj = new CommuSetString::CommuCursorSub(desc);
    SetObjPriority(mPosObj, 1);
    mTextObj = new CommuSetString::CommuCursorSub(desc);
    Reset();
    mEnabled = 0;
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

CommuSetString::~CommuSetString() {
    if (mKeyCursor != NULL) {
        delete mKeyCursor;
    }
    if (mPosCursor != NULL) {
        delete mPosCursor;
    }
    if (mPosObj != NULL) {
        delete mPosObj;
    }
    if (mTextObj != NULL) {
        delete mTextObj;
    }
    if (mCursorFile != NULL) {
        FreeBlock(mCursorFile);
    }
    if (mPasswordCursorFile != NULL) {
        FreeBlock(mPasswordCursorFile);
    }
}

void CommuSetString::Reset() {
    mPos = 0;
    mTextChanged = 0;
    mUnk_2c = 0;
}

static inline EffectMgr *ConstructCommuEffects(void *memory) {
    return new (memory) EffectMgr(0x2e, 14, 0x19000, 0);
}

// Runs the on-screen keyboard: shows its cursors and types or erases on a touch. TRUE when done is touched.
BOOL CommuSetString::Update(u16 *text, s32 scrollY, s32 scrollX) {
    InputMgr *input;
    s32 x;
    s32 y;
    s32 i;
    mKeyCursor->Update(scrollY);
    mTextChanged = 0;
    mUnk_2c = 0;
    i = mPos;
    if (i == mMaxLength - 1 && text[i] != 0) {
        ShowObjAt(mPosObj, 12, 128 - scrollX, 82);
    } else {
        ShowObjAt(mPosObj, i, 128 - scrollX, 82);
    }
    i = mPos;
    if (i < 4) {
        ShowObjAt(mPosCursor, 13, i * 11 + 57 - scrollX, 66);
    } else if (i < 8) {
        ShowObjAt(mPosCursor, 13, i * 11 + 66 - scrollX, 66);
    } else {
        ShowObjAt(mPosCursor, 13, i * 11 + 75 - scrollX, 66);
    }
    ShowObjAt(mTextObj, 15, 136 - scrollX, 81);
    if (mEnabled == 0) {
        return FALSE;
    }
    if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
        input = gInputMgr;
        x = (u32) (input->mInput.mTouchX - 12) / 13;
        y = (u32) (input->mInput.mTouchY - 47) / 15;
        if (x >= 0 && x < 18 && y >= 0 && y < 5) {
            if (x >= 14 && x <= 17) {
                if (y == 4) {
                    mKeyCursor->Place(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    i = mPos;
                    if (i != 0) {
                        // Text of nothing but spaces is emptied first.
                        s32 k = i;
                        while (k >= 0) {
                            if (text[k] != 0 && text[k] != 32) {
                                break;
                            }
                            k--;
                        }
                        if (k < 0) {
                            for (; i >= 0; i--) {
                                text[i] = 0;
                            }
                            mPos = 0;
                            mTextChanged = 1;
                        }
                    } else {
                        mTextChanged = 1;
                    }
                    mFgmHandle.Play(SE_ENTER_B);
                    return TRUE;
                } else if (y == 3) {
                    mKeyCursor->Place(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    mTextChanged = 1;
                    i = mPos;
                    if (i == mMaxLength - 1 && text[i] != 0) {
                        text[i] = 0;
                    } else {
                        if (i != 0) {
                            mPos--;
                        }
                        text[mPos] = 0;
                    }
                    mFgmHandle.Play(SE_CLOSE_B);
                    return FALSE;
                }
            }
            {
                u32 letter;
                u16 *keys = GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_KEY_CHARS) + (x + y * 18);
                letter = *keys;
                mKeyCursor->Place(8, x * 13 + 14, 157 - (y + 1) * 15, 0x400, 15);
                // Keys that hold either of two special characters type nothing.
                if (letter != 0x144 && letter != 0x145) {
                    text[mPos] = *keys;
                    if (mPos < mMaxLength - 1) {
                        mPos = mPos + 1;
                    }
                }
                mFgmHandle.Play(SE_ENTER_B);
                mTextChanged = 1;
            }
        }
    }
    return FALSE;
}

void CommuSetString::Draw() {
    mKeyCursor->DrawWithAlpha();
}

CommuSetString::CommuCursor::CommuCursor(ObjDescEntry *desc) {
    mX = 0;
    mY = 0;
    mZ = 0;
    mAnimId = 0;
    mAlpha = 15;
    SetBillboardDescAndRestart(*this, desc);
    SetAnim(&mAnim, mObjDesc, 0);
    mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
}

CommuSetString::CommuCursor::~CommuCursor() {}

void CommuSetString::CommuCursor::Update(s32 scrollY) {
    s16 y;
    Vec3 position;
    if (mTimer > 0) {
        mTimer = mTimer - 1;
        if (mTimer == 0) {
            mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        }
    }
    y = mY + scrollY;
    if (y > 0x200) {
        y -= 0x200;
    } else if (y < 0) {
        y += 0x200;
    }
    SetVec(&position, (mX - 128) << 5, (y - 96) << 5, mZ);
    SetBillboardPosition(*this, position);
}

void CommuSetString::CommuCursor::DrawWithAlpha() {
    if (mAlpha != 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, 21, mAlpha, 0);
        DrawOrAddZSort(*this, GetPosition()->z, 3);
    }
}

void CommuSetString::CommuCursor::Place(u8 animId, s32 x, s32 y, s32 z, s8 frames) {
    Vec3 pos;
    mX = x;
    mY = y;
    mZ = z;
    mAnimId = animId;
    mTimer = frames;
    SetAnim(&mAnim, mObjDesc, mAnimId);
    if (mTimer == 0) {
        mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    } else {
        mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    }
    SetVec(&pos, (mX - 128) << 5, (mY - 96) << 5, mZ);
    SetBillboardPosition(*this, pos);
}

CommuSetString::CommuCursorSub::CommuCursorSub(u8 *desc) : Obj(32) {
    SetObjDesc(this, desc, 0, TRUE);
    SetObjAnim(this, 0);
    SetObjParked(this, TRUE);
}

CommuSetString::CommuCursorSub::~CommuCursorSub() {}

void ShowObjAt(Obj *obj, s8 number, s32 x, s32 y) {
    SetObjAnim(obj, number);
    SetObjParked(obj, FALSE);
    SetObjPosition(obj, x, y);
}

void ModeCommuVBlank() {
    IRQ_CHECK_FLAGS |= 1;
}

// Loads the wireless overlay and sets up video memory, both screens and sounds for the link screen.
ModeCommuInit::ModeCommuInit() {
    EffectMgr *effects;
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 3);
    SetSubBgBank(*this, 4);
    SetBgBank(*this, 8);
    SetTexPlttBank(*this, 0x10);
    SetObjBank(*this, 0x60);
    SetSubObjBank(*this, 0x100);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = VIEWPORT_WHOLE_SCREEN;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x8008;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x410;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT &= ~3;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x518;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG0CNT &= ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4208;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x40c;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x510;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    ResetVramHeaps(gTextureVramMgr, 0x20000, 0x10000);
    SetRegionRangesEx(gRegionAllocator, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0x4000,
                      0x8000, 0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    ResetRanges(gRangeAllocator);
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind1SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind1SoundGroup(GROUP_SYSTEM);
    gModeMgr->LoadKind1SoundGroup(GROUP_COMMU);
    SetIntrHandler(1, ModeCommuVBlank);
    effects = ConstructCommuEffects(::operator new(0x2c));
    gCommuEffects = effects;
    FindOrLoadEffectFile(effects->mFileCache.mCache, "ef/koori_pika_m.dat");
}

static inline u32 GetCommuBeaconWorkSize(s32 count) {
    return GetBeaconDownloadWorkSize() * count;
}

// Seeds the random numbers, sets up the cameras and decides between reading a cartridge and wireless.
ModeCommu::ModeCommu()
    : mMessageWindow(0), mMainBg1File(0), mMainBg2File(0), mMainBg3File(0), mSubBg0File(0), mSubBg1File(0),
      mSubBg2File(0), mSubBg3File(0), mMainBg1(0), mMainBg2(0), mMainBg3(0), mSubBg0(0), mSubBg1(0), mSubBg2(0),
      mSubBg3(0), mMainBg2Desc(0), mSubBg0Palettes(0), mSubBg1Palettes(0), mPromptButtons(0, 2), mHaishinIcon(0),
      mRnetBase3File(0), mRnetBase1File(0), mRnetBase2File(0), mRnetBase4File(0), mRnet6File(0),
      mWirelessStrengthFile(0), mWirelessOnFile(0), mRnet5File(0), mRnet9UpFile(0), mConfirmButton(0), mStartButton(0),
      mBackButton(0), mAntennaIcon(0), mWeakLinkIcon(0), mWirelessOnIcon(0), mDayCountObj(0), mRnet9UpObj(0),
      mCharacterObj(0), mRnetBase1Desc(0), mRnetBase2Desc(0), mRnetBase4Desc(0), mRnet6Desc(0), mRnet5Desc(0),
      mRnet9UpDesc(0), mScrollBar(4) {
    u8 macAddress[6];
    u32 seed;
    s32 i;
    mRandom = 0;
    mPasswordKeys = NULL;
    mPassword = NULL;
    mBeaconStatus = 0;
    mDownloadTimer = 0;
    mBeaconWork = NULL;
    mDataBuffer = NULL;
    mDataSize = 0;
    mCartridgeReadOk = 0;
    mWirelessWork = NULL;
    mReceiveBuffer = NULL;
    mSendBuffer = 0;
    mPeerCount = 0;
    mWirelessRunning = 0;
    mListNames = NULL;
    mHasCartridgeDelivery = 0;
    mPeerIds = NULL;
    mEntryIndex = -1;
    mTimer = 0;
    mWeakLinkTimer = 0;
    mMainScrollY = 0;
    mSubScrollX = 0;
    mMainScrollState = 0;
    mSubScrollState = 0;
    mSubBlend = -1;
    mSubBlendEnd = 0;
    mState = COMMU_STATE_TOP_MENU;
    mPrevState = COMMU_STATE_TOP_MENU;
    mStep = 0;
    mPeerStep = 0;
    mGaugeLevel = 0;
    mErrorIndex = -1;
    mListCount = 0;
    mScroll = 0;
    mListMoving = 0;
    mAnswer = PROMPT_ANSWER_NONE;
    mSeqId = 0xffff0000;
    mNextSeqId = 0xffff0000;
    mSeqFadeFrameCount = 0;
    mDayCount = 0;
    mEggKind = 0;
    mSaveCopy = NULL;
    mSaveEntryIndex = 0;
    mSaveRunning = 0;
    mHasAnyDelivery = 0;
    mPasswordUnlocked = IsPasswordUnlocked(gGameData);
    // The seed mixes the clock with the address of the console.
    seed = OS_GetTickLo();
    OS_GetMacAddress(macAddress);
    seed *= macAddress[3] * (macAddress[2] * (macAddress[0] * macAddress[1]));
    mRandom = new RandomState(seed | 1);
    for (i = 0; i < reg_GX_VCOUNT; i++) {
        NextRandom(mRandom);
    }
    Vec4 billboardBounds = {0xc00, -0xc00, -0x1000, 0x1000};
    mBillboardCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mBillboardCamera.mAspectOrTop = billboardBounds.x;
    mBillboardCamera.mBottom = billboardBounds.y;
    mBillboardCamera.mFovSinOrLeft = billboardBounds.z;
    mBillboardCamera.mFovCosOrRight = billboardBounds.wComponent;
    Vec3 cameraPos;
    SetVec(&cameraPos, 0, 0, 0x1000);
    SetCameraPosition(&mBillboardCamera, &cameraPos);
    Vec3 lookAt;
    SetVec(&lookAt, 0, 0, 0);
    CopyPosition(&mBillboardCamera.mLookAt, &lookAt);
    Vec4 effectBounds = {0x10f81, 0, 0, 0x20000};
    mEffectCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mEffectCamera.mAspectOrTop = effectBounds.x;
    mEffectCamera.mBottom = effectBounds.y;
    mEffectCamera.mFovSinOrLeft = effectBounds.z;
    mEffectCamera.mFovCosOrRight = effectBounds.wComponent;
    Vec3 effectLookAt;
    effectLookAt.x = 0xffff0000;
    effectLookAt.y = 0;
    effectLookAt.z = 0xc000;
    Vec3 effectCameraPos = effectLookAt;
    effectCameraPos.y += 0x40000;
    effectCameraPos.z += 0x40000;
    SetCameraPosition(&mEffectCamera, &effectCameraPos);
    CopyPosition(&mEffectCamera.mLookAt, &effectLookAt);
    for (i = 0; i < 3; i++) {
        mMenuButtons[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mListButtons[i] = 0;
        mNewMarks[i] = 0;
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1c00;
    if (mMainBg1File == NULL) {
        mMainBg1File = AllocBlock(0x3000);
    }
    if (mMainBg3File == NULL) {
        mMainBg3File = AllocBlock(0x4000);
    }
    if (mSubBg0File == NULL) {
        mSubBg0File = AllocBlock(0x4800);
    }
    if (mSubBg1File == NULL) {
        mSubBg1File = AllocBlock(0x3c00);
    }
    LoadMainBg2(TEXT_ID_COMMU_TOUCH_TO_SELECT);
    LoadMainBg3("mainmenu/menu_rnet4.dat");
    LoadSubBgPalettes();
    LoadSubBg2And3();
    InitIcons();
    mMainScrollY = 0x100;
    reg_G2_BG1OFS = (mMainScrollY << 16) & 0x01ff0000;
    mSubScrollX = 0x100;
    reg_G2S_DB_BG0OFS = mSubScrollX & 0x1ff;
    reg_G2S_DB_BG1OFS = mSubScrollX & 0x1ff;
    mDataSize = GetCartridgeDataSize();
    if (mDataSize != 0) {
        mDataBuffer = (u8 *) AllocBlock(mDataSize);
        mState = COMMU_STATE_CARTRIDGE_READ;
        mPrevState = COMMU_STATE_CARTRIDGE_READ;
    } else {
        mWirelessWork = AllocBlock(GetWirelessWorkSize());
        mReceiveBuffer = new PeerPlayerInfo;
        mSendBuffer = new PeerPlayerInfo;
        mBeaconWork = AllocBlock(GetCommuBeaconWorkSize(1));
        mDataBuffer = (u8 *) AllocBlock(0xf000);
        // Which eggs can come up depends on the days passed since a stored date.
        if (IsStampDated(gGameData) != FALSE) {
            mDayCount = CountDaysSinceStoredDate();
            if (mDayCount < 22) {
                if (RandomBelow(mRandom, 2) != 0) {
                    mEggKind = 0;
                } else {
                    mEggKind = 1;
                }
            } else if (RandomBelow(mRandom, 16) == 0) {
                mEggKind = 8;
            } else if (mDayCount < 43) {
                if (RandomBelow(mRandom, 2) != 0) {
                    mEggKind = 2;
                } else {
                    mEggKind = 3;
                }
            } else if (mDayCount < 64) {
                if (RandomBelow(mRandom, 2) != 0) {
                    mEggKind = 3;
                } else {
                    mEggKind = 4;
                }
            } else if (mDayCount < 83) {
                if (RandomBelow(mRandom, 2) != 0) {
                    mEggKind = 4;
                } else {
                    mEggKind = 5;
                }
            } else {
                if (RandomBelow(mRandom, 2) != 0) {
                    mEggKind = 6;
                } else {
                    mEggKind = 7;
                }
            }
        }
        for (i = 0; i < DELIVERY_MISSION_COUNT; i++) {
            if (IsDeliveryMissionUnlocked(gGameData, i + DELIVERY_MISSION_FIRST_ID) != FALSE) {
                mHasAnyDelivery = 1;
                break;
            }
        }
    }
    RequestSeq(SOUND_SEQ_ID(GROUP_COLOSSEUM, SEQ_COLOSSEUM), 0);
    FadeInMainScreen(0x3c);
    FadeInSubScreen(0x3c);
    gModeCommu = this;
}

// Frees what the connection screen loaded, turns sleep and reset on again, unloads an overlay.
ModeCommu::~ModeCommu() {
    WhitePaletteCursorObj *backButton;
    Obj *obj;
    EffectMgr *effectMgr;
    s32 i;
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
        delete mMessageWindow;
    }
    ReleaseMenuButtons();
    ReleaseListButtons();
    ReleaseConfirmButton();
    ReleaseStartButton();
    ReleaseDayCountObj();
    ReleaseRnet9UpObj();
    if (mSaveCopy != 0) {
        delete mSaveCopy;
    }
    if (mDataBuffer != 0) {
        FreeBlock(mDataBuffer);
    }
    if (mBeaconWork != 0) {
        FreeBlock(mBeaconWork);
    }
    if (mWirelessWork != 0) {
        FreeBlock(mWirelessWork);
    }
    if (mReceiveBuffer != 0) {
        ::operator delete(mReceiveBuffer);
    }
    if (mSendBuffer != 0) {
        ::operator delete(mSendBuffer);
    }
    if (mListNames != 0) {
        FreeBlock(mListNames);
    }
    if (mPeerIds != 0) {
        FreeBlock(mPeerIds);
    }
    backButton = mBackButton;
    if (backButton != 0) {
        delete backButton;
    }
    obj = mWeakLinkIcon;
    if (obj != 0) {
        delete obj;
    }
    obj = mAntennaIcon;
    if (obj != 0) {
        delete obj;
    }
    obj = mWirelessOnIcon;
    if (obj != 0) {
        delete obj;
    }
    obj = mCharacterObj;
    if (obj != 0) {
        delete obj;
    }
    for (i = 0; i < 5; i++) {
        obj = mNewMarks[i];
        if (obj != 0) {
            delete obj;
        }
    }
    if (mHaishinIcon != 0) {
        delete mHaishinIcon;
    }
    if (mSubBg0Palettes != 0) {
        FreeBlock(mSubBg0Palettes);
    }
    if (mSubBg1Palettes != 0) {
        FreeBlock(mSubBg1Palettes);
    }
    if (mWirelessOnFile != NULL) {
        FreeBlock(mWirelessOnFile);
    }
    if (mWirelessStrengthFile != NULL) {
        FreeBlock(mWirelessStrengthFile);
    }
    if (mRnetBase2File != NULL) {
        FreeBlock(mRnetBase2File);
    }
    if (mRnetBase1File != NULL) {
        FreeBlock(mRnetBase1File);
    }
    if (mRnetBase3File != NULL) {
        FreeBlock(mRnetBase3File);
    }
    if (mMainBg1File != NULL) {
        FreeBlock(mMainBg1File);
    }
    if (mMainBg2File != NULL) {
        FreeBlock(mMainBg2File);
    }
    if (mMainBg3File != NULL) {
        FreeBlock(mMainBg3File);
    }
    if (mSubBg0File != NULL) {
        FreeBlock(mSubBg0File);
    }
    if (mSubBg1File != NULL) {
        FreeBlock(mSubBg1File);
    }
    if (mSubBg2File != NULL) {
        FreeBlock(mSubBg2File);
    }
    if (mSubBg3File != NULL) {
        FreeBlock(mSubBg3File);
    }
    if (mRandom != 0) {
        delete mRandom;
    }
    effectMgr = gCommuEffects;
    if (effectMgr != 0) {
        delete effectMgr;
        gCommuEffects = 0;
    }
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
    RemoveUnusedDataFiles(GetDataFileCache());
    SetIntrHandler(1, 0);
    gModeMgr->mSleepEnabled = 1;
    gModeMgr->mResetEnabled = 1;
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
}

// Runs the connection screen each frame: animations, wireless, music, then the current state.
FactoryBase *ModeCommu::UpdateMode() {
    FactoryBase *nextFactory = 0;
    u16 touchY;
    u16 touchX;
    UpdateEffectMgr(gCommuEffects);
    AdvanceAllEffectsAtPlayRate(gCommuEffects);
    touchY = gInputMgr->mInput.mTouchY;
    touchX = gInputMgr->mInput.mTouchX;
    mCommuChars.Update(touchX, touchY);
    mMachines.Update();
    UpdateMenuIcons(&mPromptButtons);
    UpdateMainScroll();
    UpdateSubScroll();
    UpdateSubBlend();
    if (mWirelessRunning != 0) {
        UpdateWireless();
        if (IsWirelessFinished() != FALSE) {
            mWirelessRunning = 0;
            mAntennaIcon->SetVisible(FALSE);
        }
    }
    // Fade the old music out before starting the requested one.
    if (mNextSeqId != 0xffff0000) {
        if (mSeqId != 0xffff0000) {
            StopCurrentSoundSeq(mSeqFadeFrameCount);
            mSeqId = 0xffff0000;
        } else if (gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
            StartSoundSeqById(mNextSeqId, 0);
            mSeqId = mNextSeqId;
            mNextSeqId = 0xffff0000;
        }
    }
    switch (mState) {
        case COMMU_STATE_TOP_MENU:
            nextFactory = UpdateTopMenuState(touchX, touchY);
            break;
        case COMMU_STATE_DELIVERY_LIST:
            nextFactory = UpdateDeliveryListState(touchX, touchY);
            break;
        case COMMU_STATE_BEACON_SEARCH:
            nextFactory = UpdateBeaconSearchState(touchX, touchY);
            break;
        case COMMU_STATE_BEACON_INFO:
            nextFactory = UpdateBeaconInfoState(touchX, touchY);
            break;
        case COMMU_STATE_DOWNLOAD:
            nextFactory = UpdateDownloadState(touchX, touchY);
            break;
        case COMMU_STATE_CARTRIDGE_READ:
            nextFactory = UpdateCartridgeReadState(touchX, touchY);
            break;
        case COMMU_STATE_CARTRIDGE_GAUGE:
            nextFactory = UpdateCartridgeGaugeState(touchX, touchY);
            break;
        case COMMU_STATE_DELIVERY_SAVE:
            nextFactory = UpdateDeliverySaveState(touchX, touchY);
            break;
        case COMMU_STATE_WEAK_LINK:
            nextFactory = UpdateWeakLinkState(touchX, touchY);
            break;
        case COMMU_STATE_ERROR:
            nextFactory = UpdateErrorState(touchX, touchY);
            break;
        case COMMU_STATE_SAVE_ERROR:
            nextFactory = UpdateSaveErrorState(touchX, touchY);
            break;
        case COMMU_STATE_EGG_REPORT:
            nextFactory = UpdateEggReportState(touchX, touchY);
            break;
        case COMMU_STATE_PEER_SEARCH:
            nextFactory = UpdatePeerSearchState(touchX, touchY);
            break;
        case COMMU_STATE_PEER_LIST:
            nextFactory = UpdatePeerListState(touchX, touchY);
            break;
        case COMMU_STATE_PEER_CONFIRM:
            nextFactory = UpdatePeerConfirmState(touchX, touchY);
            break;
        case COMMU_STATE_PEER_SEND:
            nextFactory = UpdatePeerSendState(touchX, touchY);
            break;
        case COMMU_STATE_PASSWORD_ENTRY:
            nextFactory = UpdatePasswordEntryState(touchX, touchY);
            break;
        case COMMU_STATE_PASSWORD_ACCEPT:
            nextFactory = UpdatePasswordAcceptState(touchX, touchY);
            break;
        case COMMU_STATE_PASSWORD_SAVE:
            nextFactory = UpdatePasswordSaveState(touchX, touchY);
            break;
    }
    mEggs.Update();
    return nextFactory;
}

void ModeCommu::DrawMode() {
    if (mBillboardCamera.SetupView() != FALSE) {
        if (mPasswordKeys != NULL) {
            mPasswordKeys->Draw();
        }
        mCommuChars.Draw();
        mMachines.Draw();
        mEggs.Draw();
        mBillboardCamera.ReleaseView();
    }
    if (mEffectCamera.SetupView() != FALSE) {
        DrawAllEffects(gCommuEffects, 0x7fff);
        mEffectCamera.ReleaseView();
    }
}

void ModeCommu::LoadMainBg2(u32 guideTextId) {
    DataFile data;
    CompressibleFile file;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/menu_rnet2.dat");
    if (mMainBg2File == NULL) {
        mMainBg2File = AllocBlock(GetFileBufferSize(&file, 1));
    }
    ReadFileData(&file, mMainBg2File, 0);
    DC_FlushRange(mMainBg2File, GetFileDataSize(&file));
    LoadDataFileData(&data, mMainBg2File, GetFileDataSize(&file));
    mMainBg2Desc = FindBgDesc(&data, "menu_rnet2Desc");
    mMainBg2Desc->mChars->mSize = 0x600;
    SetBgScreenEntryCount(&mMainBg2, 0x400);
    SetBgScreenMap(&mMainBg2, mMainBg2ScreenMap);
    InitBg(&mMainBg2, 2, 0x4000, 0x40, 0x400);
    SetupBg(&mMainBg2, mMainBg2Desc, 2, 0, 0);
    PrintTitleText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_RANGER_NET));
    PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, guideTextId));
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeCommu::LoadMainBg1(const char *path, s16 scrollY, s32 charCount) {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, path);
    ReadFileData(&file, mMainBg1File, 0);
    DC_FlushRange(mMainBg1File, GetFileDataSize(&file));
    LoadDataFileData(&data, mMainBg1File, GetFileDataSize(&file));
    desc = GetBgDesc(&data, 0);
    if (charCount != 0) {
        desc->mChars->mSize = charCount << 5;
    }
    SetBgScreenEntryCount(&mMainBg1, 0x800);
    SetBgScreenMap(&mMainBg1, mMainBg1ScreenMap);
    InitBg(&mMainBg1, 1, 0x4000, 0x40, 0x800);
    SetupBg(&mMainBg1, desc, 1, 0, 0);
    mMainScrollY = scrollY;
    reg_G2_BG1OFS = (mMainScrollY << 16) & 0x1ff0000;
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeCommu::LoadMainBg3(const char *path) {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, path);
    ReadFileData(&file, mMainBg3File, 0);
    DC_FlushRange(mMainBg3File, GetFileDataSize(&file));
    LoadDataFileData(&data, mMainBg3File, GetFileDataSize(&file));
    desc = GetBgDesc(&data, 0);
    SetBgScreenEntryCount(&mMainBg3, 0x400);
    SetBgScreenMap(&mMainBg3, mMainBg3ScreenMap);
    InitBg(&mMainBg3, 3, 0x4000, 0x20, 0x400);
    SetupBg(&mMainBg3, desc, 3, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

// A NULL file name leaves that layer as it is.
void ModeCommu::LoadSubBg0And1(s32 index) {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    vu16 z;
    vu16 y;
    ClearDataFile(&data);
    InitFile(&file);
    if (gSubBgFileNames[index].mSubBg0Name != NULL) {
        z = 0;
        MIi_CpuClear16(z, mSubBg0ScreenMap, sizeof(mSubBg0ScreenMap));
        OpenCompressibleFile(&file, gSubBgFileNames[index].mSubBg0Name);
        ReadFileData(&file, mSubBg0File, 0);
        DC_FlushRange(mSubBg0File, GetFileDataSize(&file));
        LoadDataFileData(&data, mSubBg0File, GetFileDataSize(&file));
        desc = GetBgDesc(&data, 0);
        SetBgScreenEntryCount(&mSubBg0, 0x800);
        SetBgScreenMap(&mSubBg0, mSubBg0ScreenMap);
        InitBg(&mSubBg0, 4, 0x4000, 0x60, 0x800);
        SetupBg(&mSubBg0, desc, 4, 0, 0);
    }
    if (gSubBgFileNames[index].mSubBg1Name != NULL) {
        y = 0;
        MIi_CpuClear16(y, mSubBg1ScreenMap, sizeof(mSubBg1ScreenMap));
        OpenCompressibleFile(&file, gSubBgFileNames[index].mSubBg1Name);
        ReadFileData(&file, mSubBg1File, 0);
        DC_FlushRange(mSubBg1File, GetFileDataSize(&file));
        LoadDataFileData(&data, mSubBg1File, GetFileDataSize(&file));
        desc = GetBgDesc(&data, 0);
        SetBgScreenEntryCount(&mSubBg1, 0x800);
        SetBgScreenMap(&mSubBg1, mSubBg1ScreenMap);
        InitBg(&mSubBg1, 5, 0x4000, 0xa0, 0x800);
        SetupBg(&mSubBg1, desc, 5, 0, 0);
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeCommu::LoadSubBg2And3() {
    DataFile data;
    CompressibleFile file;
    BgDesc *desc;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/menu_rnet4.dat");
    if (mSubBg2File == NULL) {
        mSubBg2File = AllocBlock(GetFileBufferSize(&file, 1));
    }
    ReadFileData(&file, mSubBg2File, 0);
    DC_FlushRange(mSubBg2File, GetFileDataSize(&file));
    LoadDataFileData(&data, mSubBg2File, GetFileDataSize(&file));
    desc = GetBgDesc(&data, 0);
    SetBgScreenEntryCount(&mSubBg2, 0x400);
    SetBgScreenMap(&mSubBg2, mSubBg2ScreenMap);
    InitBg(&mSubBg2, 6, 0x4000, 0x20, 0x400);
    SetupBg(&mSubBg2, desc, 6, 0, 0);
    OpenCompressibleFile(&file, "mainmenu/menu_rnet_up.dat");
    if (mSubBg3File == NULL) {
        mSubBg3File = AllocBlock(GetFileBufferSize(&file, 1));
    }
    ReadFileData(&file, mSubBg3File, 0);
    DC_FlushRange(mSubBg3File, GetFileDataSize(&file));
    LoadDataFileData(&data, mSubBg3File, GetFileDataSize(&file));
    desc = GetBgDesc(&data, 0);
    SetBgScreenEntryCount(&mSubBg3, 0x400);
    SetBgScreenMap(&mSubBg3, mSubBg3ScreenMap);
    InitBg(&mSubBg3, 7, 0x4400, 0x80, 0x400);
    SetupBg(&mSubBg3, desc, 7, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeCommu::LoadSubBgPalettes() {
    DataFile data;
    CompressibleFile file;
    void *buffer;
    BgDesc *desc;
    BgData *palette;
    ClearDataFile(&data);
    InitFile(&file);
    if (mSubBg0Palettes == NULL) {
        mSubBg0Palettes = AllocBlock(0xc0);
    }
    if (mSubBg1Palettes == NULL) {
        mSubBg1Palettes = AllocBlock(0xc0);
    }
    OpenCompressibleFile(&file, gMenuRnet5Up1DatName);
    buffer = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, buffer, 0);
    DC_FlushRange(buffer, GetFileDataSize(&file));
    LoadDataFileData(&data, buffer, GetFileDataSize(&file));
    desc = GetBgDesc(&data, 0);
    palette = desc->mPalette;
    MIi_CpuCopy16(palette->mData, mSubBg0Palettes, palette->mSize);
    FreeBlock(buffer);
    OpenCompressibleFile(&file, gMenuRnet5Up2DatName);
    buffer = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, buffer, 0);
    DC_FlushRange(buffer, GetFileDataSize(&file));
    LoadDataFileData(&data, buffer, GetFileDataSize(&file));
    desc = GetBgDesc(&data, 0);
    palette = desc->mPalette;
    MIi_CpuCopy16(palette->mData, mSubBg1Palettes, palette->mSize);
    FreeBlock(buffer);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeCommu::QueueSubBgPalettes(s32 row) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, (s32) mSubBg0Palettes + (row << 5),
                                   (*GetBgPaletteBlock(&mSubBg0))->mStart, 0x20);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, (s32) mSubBg1Palettes + ((row + 2) << 5),
                                   (*GetBgPaletteBlock(&mSubBg1))->mStart + 0x40, 0x20);
}

// Loads the buttons and icons of the link screen, most of them parked until needed.
void ModeCommu::InitIcons() {
    DataFile data;
    CompressibleFile file;
    WhitePaletteCursorObj *button;
    Obj *obj;
    CommuAntennaObj *antennaIcon;
    u8 *desc;
    s32 i;
    ClearDataFile(&data);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/icon_rnet_base1.dat");
    mRnetBase1File = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mRnetBase1File, 0);
    DC_FlushRange(mRnetBase1File, GetFileDataSize(&file));
    LoadDataFileData(&data, mRnetBase1File, GetFileDataSize(&file));
    mRnetBase1Desc = GetDataFileEntry(&data, 0);
    OpenCompressibleFile(&file, "mainmenu/icon_rnet_base2.dat");
    mRnetBase2File = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mRnetBase2File, 0);
    DC_FlushRange(mRnetBase2File, GetFileDataSize(&file));
    LoadDataFileData(&data, mRnetBase2File, GetFileDataSize(&file));
    mRnetBase2Desc = GetDataFileEntry(&data, 0);
    OpenCompressibleFile(&file, "mainmenu/icon_rnet_base3.dat");
    mRnetBase3File = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mRnetBase3File, 0);
    DC_FlushRange(mRnetBase3File, 4);
    LoadDataFileData(&data, mRnetBase3File, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    button = new WhitePaletteCursorObj(0x800);
    mBackButton = button;
    InitCursorObjWithWhitePalette(mBackButton, desc, 0, 2, 2, 1, 1);
    SetCursorObjPosition(&mBackButton->mCursorObj, 210, 13);
    SetTouchObjArea(&mBackButton->mCursorObj, TOUCH_AREA_AT_OBJ, -40, -10, 40, 10);
    mBackButton->mCursorObj.mTouchEnabled = 1;
    SetCursorObjPriority(&mBackButton->mCursorObj, 0, FALSE);
    PrintBackButtonText(TEXT_ID_COMMU_BACK);
    mScrollBar.InitArrows();
    for (i = 0; i < 5; i++) {
        obj = new Obj(*mScrollBar.mArrowObjs[0]);
        mNewMarks[i] = obj;
        SetObjAnim(mNewMarks[i], 2);
        SetObjPriority(mNewMarks[i], 2);
        SetObjParked(mNewMarks[i], TRUE);
    }
    OpenCompressibleFile(&file, "mainmenu/wireless_on.dat");
    mWirelessOnFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mWirelessOnFile, 0);
    DC_FlushRange(mWirelessOnFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mWirelessOnFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    mWirelessOnIcon = new Obj(0);
    SetObjDesc(mWirelessOnIcon, desc, 1, TRUE);
    SetObjAnim(mWirelessOnIcon, 0);
    SetObjPriority(mWirelessOnIcon, 2);
    SetObjParked(mWirelessOnIcon, TRUE);
    OpenCompressibleFile(&file, "mainmenu/wireless_strength.dat");
    mWirelessStrengthFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mWirelessStrengthFile, 0);
    DC_FlushRange(mWirelessStrengthFile, GetFileDataSize(&file));
    LoadDataFileData(&data, mWirelessStrengthFile, GetFileDataSize(&file));
    desc = GetDataFileEntry(&data, 0);
    antennaIcon = new CommuAntennaObj(32);
    mAntennaIcon = antennaIcon;
    SetObjDesc(mAntennaIcon, desc, 1, TRUE);
    SetObjAnim(mAntennaIcon, 0);
    SetObjPriority(mAntennaIcon, 0);
    SetObjPosition(mAntennaIcon, 0, 0xe0);
    antennaIcon = new CommuAntennaObj(0);
    mWeakLinkIcon = antennaIcon;
    SetObjDesc(mWeakLinkIcon, desc, 1, TRUE);
    SetObjAnim(mWeakLinkIcon, 0);
    SetObjPriority(mWeakLinkIcon, 0);
    SetObjPosition(mWeakLinkIcon, 0, 0xe0);
    mCommuChars.SetAllStates(CHAR_STATE_ENTER);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeCommu::InitMenuButtons() {
    WhitePaletteCursorObj *button;
    if (mMenuButtons[0] == 0) {
        button = new WhitePaletteCursorObj(0x800);
        mMenuButtons[0] = button;
        InitCursorObjWithWhitePalette(mMenuButtons[0], mRnetBase1Desc, 0, 0, 3, 1, 0);
        SetCursorObjPosition(&mMenuButtons[0]->mCursorObj, 0xd2, 13);
        SetCursorObjAnim(&mMenuButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&mMenuButtons[0]->mCursorObj, 2, TRUE);
        SetTouchObjArea(&mMenuButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
        mMenuButtons[0]->mCursorObj.mTouchEnabled = 1;
        SetCursorObjParked(&mMenuButtons[0]->mCursorObj, 1);
        PrintMenuButtonText(0, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_PLAY_DELIVERY_MISSION),
                            FALSE);
    }
    if (mPasswordUnlocked != 0 && IsStampUndated(gGameData) != FALSE && IsStampStateSet(gGameData) == FALSE) {
        if (mMenuButtons[1] == 0) {
            button = new WhitePaletteCursorObj(mMenuButtons[0]->mCursorObj);
            mMenuButtons[1] = button;
            SetCursorObjPosition(&mMenuButtons[1]->mCursorObj, 0, 0xe0);
            SetCursorObjAnim(&mMenuButtons[1]->mCursorObj, 1);
            SetCursorObjPriority(&mMenuButtons[1]->mCursorObj, 2, TRUE);
            SetTouchObjArea(&mMenuButtons[1]->mCursorObj, TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
            mMenuButtons[1]->mCursorObj.mTouchEnabled = 1;
            SetCursorObjParked(&mMenuButtons[1]->mCursorObj, 1);
            PrintMenuButtonText(1, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_ENTER_THE_PASSWORD),
                                FALSE);
        }
    } else {
        mMenuButtons[1] = 0;
    }
    mMenuButtons[2] = 0;
}

void ModeCommu::InitEggMenuButtons() {
    WhitePaletteCursorObj *button;
    if (mMenuButtons[0] == 0) {
        button = new WhitePaletteCursorObj(0x800);
        mMenuButtons[0] = button;
        InitCursorObjWithWhitePalette(mMenuButtons[0], mRnetBase1Desc, 0, 0, 3, 1, 0);
        SetCursorObjPosition(&mMenuButtons[0]->mCursorObj, 0xd2, 13);
        SetCursorObjAnim(&mMenuButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&mMenuButtons[0]->mCursorObj, 2, TRUE);
        SetTouchObjArea(&mMenuButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
        mMenuButtons[0]->mCursorObj.mTouchEnabled = 1;
        SetCursorObjParked(&mMenuButtons[0]->mCursorObj, 1);
        PrintMenuButtonText(0, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_PLAY_DELIVERY_MISSION),
                            FALSE);
    }
    if (mMenuButtons[1] == 0) {
        button = new WhitePaletteCursorObj(mMenuButtons[0]->mCursorObj);
        mMenuButtons[1] = button;
        SetCursorObjPosition(&mMenuButtons[1]->mCursorObj, 0, 0xe0);
        SetCursorObjAnim(&mMenuButtons[1]->mCursorObj, 1);
        SetCursorObjPriority(&mMenuButtons[1]->mCursorObj, 2, TRUE);
        SetTouchObjArea(&mMenuButtons[1]->mCursorObj, TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
        mMenuButtons[1]->mCursorObj.mTouchEnabled = 1;
        SetCursorObjParked(&mMenuButtons[1]->mCursorObj, 1);
        PrintMenuButtonText(1, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_CHECK_THE_EGG), FALSE);
    }
    mMenuButtons[2] = 0;
}

void ModeCommu::InitListButtons() {
    s32 i;
    WhitePaletteCursorObj *button;
    if (mListButtons[0] == 0) {
        button = new WhitePaletteCursorObj(0x800);
        mListButtons[0] = button;
        InitCursorObjWithWhitePalette(mListButtons[0], mRnetBase2Desc, 0, 0, 3, 1, 0);
        SetCursorObjPosition(&mListButtons[0]->mCursorObj, 0xd2, 13);
        SetCursorObjAnim(&mListButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&mListButtons[0]->mCursorObj, 2, TRUE);
        SetTouchObjArea(&mListButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -104, -10, 104, 10);
        mListButtons[0]->mCursorObj.mTouchEnabled = 1;
        SetCursorObjParked(&mListButtons[0]->mCursorObj, 1);
    }
    for (i = 1; i < 5; i++) {
        if (mListButtons[i] == 0) {
            button = new WhitePaletteCursorObj(mListButtons[0]->mCursorObj);
            mListButtons[i] = button;
            SetCursorObjPosition(&mListButtons[i]->mCursorObj, 0, 0xe0);
            SetCursorObjAnim(&mListButtons[i]->mCursorObj, i);
            SetCursorObjPriority(&mListButtons[i]->mCursorObj, 2, TRUE);
            SetTouchObjArea(&mListButtons[i]->mCursorObj, TOUCH_AREA_AT_OBJ, -104, -10, 104, 10);
            mListButtons[i]->mCursorObj.mTouchEnabled = 1;
            SetCursorObjParked(&mListButtons[i]->mCursorObj, 1);
        }
    }
}

// Loads the art and creates the button once; the text is printed again on every call.
void ModeCommu::InitConfirmButton(u32 textId, s32 x, s32 y, u32 priority) {
    DataFile data;
    CompressibleFile file;
    WhitePaletteCursorObj *button;
    if (mRnetBase4File == NULL) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "mainmenu/icon_rnet_base4.dat");
        mRnetBase4File = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRnetBase4File, 0);
        DC_FlushRange(mRnetBase4File, GetFileDataSize(&file));
        LoadDataFileData(&data, mRnetBase4File, GetFileDataSize(&file));
        mRnetBase4Desc = GetDataFileEntry(&data, 0);
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
    }
    if (mConfirmButton == NULL) {
        button = new WhitePaletteCursorObj(0x800);
        mConfirmButton = button;
        InitCursorObjWithWhitePalette(mConfirmButton, mRnetBase4Desc, 0, 2, 2, 1, 1);
        CreateCursorObjShadow(&mConfirmButton->mCursorObj, 2, 2, -1);
        SetCursorObjPosition(&mConfirmButton->mCursorObj, x, y);
        SetCursorObjAnim(&mConfirmButton->mCursorObj, 0);
        SetCursorObjPriority(&mConfirmButton->mCursorObj, priority, FALSE);
        SetTouchObjArea(&mConfirmButton->mCursorObj, TOUCH_AREA_AT_OBJ, -40, -10, 40, 10);
        mConfirmButton->mCursorObj.mTouchEnabled = 1;
        SetCursorObjParked(&mConfirmButton->mCursorObj, 0);
    }
    PrintConfirmButtonText(textId);
}

// Creates the button once; every call prints its text again and shows the wireless icon beside it.
void ModeCommu::InitStartButton() {
    DataFile data;
    CompressibleFile file;
    WhitePaletteCursorObj *button;
    if (mRnet6File == NULL) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "mainmenu/icon_rnet6.dat");
        mRnet6File = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRnet6File, 0);
        DC_FlushRange(mRnet6File, GetFileDataSize(&file));
        LoadDataFileData(&data, mRnet6File, GetFileDataSize(&file));
        mRnet6Desc = GetDataFileEntry(&data, 0);
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
    }
    if (mStartButton == NULL) {
        button = new WhitePaletteCursorObj(0x800);
        mStartButton = button;
        InitCursorObjWithWhitePalette(mStartButton, mRnet6Desc, 0, 2, 2, 1, 1);
        CreateCursorObjShadow(&mStartButton->mCursorObj, 2, 2, -1);
        SetCursorObjPosition(&mStartButton->mCursorObj, 0x80, 0x58 - mMainScrollY);
        SetCursorObjAnim(&mStartButton->mCursorObj, 0);
        SetCursorObjPriority(&mStartButton->mCursorObj, 1, FALSE);
        SetTouchObjArea(&mStartButton->mCursorObj, TOUCH_AREA_AT_OBJ, -48, -24, 48, 24);
        mStartButton->mCursorObj.mTouchEnabled = 1;
        SetCursorObjParked(&mStartButton->mCursorObj, 0);
    }
    PrintStartButtonText();
    if (mWirelessOnIcon != NULL) {
        SetObjParked(mWirelessOnIcon, FALSE);
        SetObjPriority(mWirelessOnIcon, 1);
        SetCursorObjFollowObj(&mStartButton->mCursorObj, mWirelessOnIcon, 31, 7);
    }
}

// Creates the object once; the day count is printed again on every call.
void ModeCommu::InitDayCountObj() {
    DataFile data;
    CompressibleFile file;
    Obj *obj;
    if (mRnet5File == NULL) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "mainmenu/icon_rnet5.dat");
        mRnet5File = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRnet5File, 0);
        DC_FlushRange(mRnet5File, GetFileDataSize(&file));
        LoadDataFileData(&data, mRnet5File, GetFileDataSize(&file));
        mRnet5Desc = GetDataFileEntry(&data, 0);
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
    }
    if (mDayCountObj == NULL) {
        obj = new Obj(0);
        mDayCountObj = obj;
        SetObjDesc(mDayCountObj, mRnet5Desc, 0, TRUE);
        SetObjPosition(mDayCountObj, 0xa1, 0x84 - mMainScrollY);
        SetObjAnim(mDayCountObj, 0);
        SetObjPriority(mDayCountObj, 1);
        SetObjParked(mDayCountObj, FALSE);
    }
    PrintDayCountText();
}

void ModeCommu::InitRnet9UpObj() {
    DataFile data;
    CompressibleFile file;
    Obj *obj;
    if (mRnet9UpFile == NULL) {
        ClearDataFile(&data);
        InitFile(&file);
        OpenCompressibleFile(&file, "mainmenu/icon_rnet9_up.dat");
        mRnet9UpFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRnet9UpFile, 0);
        DC_FlushRange(mRnet9UpFile, GetFileDataSize(&file));
        LoadDataFileData(&data, mRnet9UpFile, GetFileDataSize(&file));
        mRnet9UpDesc = GetDataFileEntry(&data, 0);
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
    }
    if (mRnet9UpObj == NULL) {
        obj = new Obj(32);
        mRnet9UpObj = obj;
        SetObjDesc(mRnet9UpObj, mRnet9UpDesc, 0, TRUE);
        SetObjPosition(mRnet9UpObj, 0x80 - mSubScrollX, 0x7c);
        SetObjAnim(mRnet9UpObj, 0);
        SetObjPriority(mRnet9UpObj, 0);
        SetObjParked(mRnet9UpObj, FALSE);
    }
}

void ModeCommu::PlaceConfirmButton(s32 x, s32 y) {
    WhitePaletteCursorObj *button = mConfirmButton;
    if (button != NULL) {
        y = y - mMainScrollY;
        if (y < 0) {
            y += 0x200;
        }
        if (y > 0xc0) {
            y = 0xc0;
        }
        SetCursorObjPosition(&button->mCursorObj, x, y);
    }
}

void ModeCommu::PlaceStartButton() {
    WhitePaletteCursorObj *button = mStartButton;
    s32 y;
    if (button != NULL) {
        y = 0x58 - mMainScrollY;
        if (y < 0) {
            y += 0x200;
        }
        SetCursorObjPosition(&button->mCursorObj, 0x80, y);
    }
}

void ModeCommu::PlaceDayCountObj() {
    Obj *obj = mDayCountObj;
    s32 y;
    if (obj != NULL) {
        y = 0x84 - mMainScrollY;
        if (y < 0) {
            y += 0x200;
        }
        if (y > 0xc0) {
            y = 0xc0;
        }
        SetObjPosition(obj, 0xa1, y);
    }
}

void ModeCommu::PlaceRnet9UpObj() {
    Obj *obj = mRnet9UpObj;
    s32 x;
    if (obj != NULL) {
        x = 0x80 - mSubScrollX;
        if (x < 0) {
            x += 0x200;
        }
        SetObjPosition(obj, x, 0x7c);
    }
}

void ModeCommu::PlaceAntennaIcon() {
    CommuAntennaObj *antennaIcon = mAntennaIcon;
    s32 x;
    if (antennaIcon != NULL && antennaIcon->mVisible != 0) {
        x = 0xe4 - mSubScrollX;
        if (x < 0) {
            x += 0x200;
        }
        SetObjPosition(antennaIcon, x, 0x14);
    }
}

void ModeCommu::ReleaseMenuButtons() {
    s32 i;
    WhitePaletteCursorObj *button;
    for (i = 0; i < 3; i++) {
        button = mMenuButtons[i];
        if (button != NULL) {
            delete button;
            mMenuButtons[i] = 0;
        }
    }
}

void ModeCommu::ReleaseListButtons() {
    s32 i;
    WhitePaletteCursorObj *button;
    for (i = 0; i < 5; i++) {
        button = mListButtons[i];
        if (button != NULL) {
            delete button;
            mListButtons[i] = 0;
        }
    }
}

void ModeCommu::ReleaseConfirmButton() {
    WhitePaletteCursorObj *button = mConfirmButton;
    if (button != NULL) {
        delete button;
        mConfirmButton = NULL;
    }
    if (mRnetBase4File != NULL) {
        FreeBlock(mRnetBase4File);
        mRnetBase4File = NULL;
    }
}

void ModeCommu::ReleaseStartButton() {
    WhitePaletteCursorObj *button = mStartButton;
    if (button != NULL) {
        delete button;
        mStartButton = NULL;
    }
    if (mRnet6File != NULL) {
        FreeBlock(mRnet6File);
        mRnet6File = NULL;
    }
}

void ModeCommu::ReleaseDayCountObj() {
    if (mDayCountObj != NULL) {
        delete mDayCountObj;
        mDayCountObj = NULL;
    }
    if (mRnet5File != NULL) {
        FreeBlock(mRnet5File);
        mRnet5File = NULL;
    }
}

void ModeCommu::ReleaseRnet9UpObj() {
    if (mRnet9UpObj != NULL) {
        delete mRnet9UpObj;
        mRnet9UpObj = NULL;
    }
    if (mRnet9UpFile != NULL) {
        FreeBlock(mRnet9UpFile);
        mRnet9UpFile = NULL;
    }
}

void ModeCommu::PrintBackButtonText(u32 textId) {
    SetTextBuffer(&mTextPrinter, 8, 2, mTextBuffer + 0xd00);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, textId));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels,
                                  mBackButton->mCursorObj.mCharsVram->mBlock->mStart + 0x3c0, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintMenuButtonText(u32 index, u16 *text, BOOL oneLine) {
    if (oneLine != 0 && index != 0) {
        SetTextBuffer(&mTextPrinter, 25, 2, mTextBuffer + 0x10c0 + (index - 1) * 400);
    } else {
        SetTextBuffer(&mTextPrinter, 25, 4, mTextBuffer + 0xda0 + index * 800);
    }
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, (s32) GX_LoadOBJ, (s32) mTextPrinter.mPixels,
                                  index != 2
                                      ? index * 0xe60 + mMenuButtons[index]->mCursorObj.mCharsVram->mBlock->mStart
                                      : mMenuButtons[index]->mCursorObj.mCharsVram->mBlock->mStart + 0x14a0,
                                  mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintListButtonText(u32 index, u16 *text) {
    SetTextBuffer(&mTextPrinter, 19, 2, mTextBuffer + 0xda0 + index * 0x130);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 4, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels,
                                  ((index * 0x26 + 0x40) << 5) +
                                      mListButtons[index]->mCursorObj.mCharsVram->mBlock->mStart,
                                  mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintConfirmButtonText(u32 textId) {
    SetTextBuffer(&mTextPrinter, 10, 2, mTextBuffer + 0xda0);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, textId));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels,
                                  mConfirmButton->mCursorObj.mCharsVram->mBlock->mStart + 0x600,
                                  mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintStartButtonText() {
    SetTextBuffer(&mTextPrinter, 8, 4, mTextBuffer + 0xda0);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_SEND_MESSAGE));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels,
                                  mStartButton->mCursorObj.mCharsVram->mBlock->mStart + 0x900,
                                  mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintDayCountText() {
    SetTextBuffer(&mTextPrinter, 14, 2, mTextBuffer + 0xda0);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_DAYS_UNDER_CARE));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels,
                                  mDayCountObj->mCharsVram->mBlock->mStart, mTextPrinter.mPixelsSize);
    gMessageTextMgr->mNumber1 = mDayCount;
    SetTextBuffer(&mTextPrinter, 7, 2, mTextBuffer + 0xe80);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    if (mDayCount < 100) {
        SetTextColors(&mTextPrinter, 11, 14, 0);
    } else {
        SetTextColors(&mTextPrinter, 12, 13, 0);
    }
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_DAY_COUNT_NUMBER));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels,
                                  mDayCountObj->mCharsVram->mBlock->mStart + 0x380, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintYesNoText() {
    SetTextBuffer(&mTextPrinter, 5, 2, mTextBuffer + 0xda0);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_YES));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(
        QUEUED_CALL_FUNCTION_THREE_ARGS, (s32) GX_LoadOBJ, (s32) mTextPrinter.mPixels,
        mPromptButtons.mIcons[FindMenuIcon(&mPromptButtons, MENU_ICON_KIND_RNET_YES)]->mObj.mCharsVram->mBlock->mStart +
            0x380,
        mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 5, 2, mTextBuffer + 0xdf0);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_NO));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(
        QUEUED_CALL_FUNCTION_THREE_ARGS, (s32) GX_LoadOBJ, (s32) mTextPrinter.mPixels,
        mPromptButtons.mIcons[FindMenuIcon(&mPromptButtons, MENU_ICON_KIND_RNET_NO)]->mObj.mCharsVram->mBlock->mStart +
            0x380,
        mTextPrinter.mPixelsSize);
}

// Prints 12 letters in three groups of four; nothing without the password keys.
void ModeCommu::PrintPasswordText(u16 *text) {
    vu16 z;
    u16 letter[2];
    s32 i;
    if (mPasswordKeys != NULL) {
        SetTextBuffer(&mTextPrinter, 20, 2, mTextBuffer + 0xda0);
        SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
        SetTextColors(&mTextPrinter, 5, 6, 0);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 3, 0);
        ClearTextBuffer(&mTextPrinter);
        z = 0;
        MIi_CpuClear16(z, letter, 4);
        for (i = 0; i < 12; i++) {
            letter[0] = text[i];
            if (i < 4) {
                mTextPrinter.mPenX = i * 11 + 3;
            } else if (i < 8) {
                mTextPrinter.mPenX = i * 11 + 12;
            } else {
                mTextPrinter.mPenX = i * 11 + 21;
            }
            PrintText(&mTextPrinter, &letter[0]);
        }
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GXS_LoadOBJ, mTextPrinter.mPixels,
                                      mPasswordKeys->mTextObj->mCharsVram->mBlock->mStart + 0x900,
                                      mTextPrinter.mPixelsSize);
    }
}

void ModeCommu::PrintMessageText(u16 *text) {
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 24, 8, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&mMainBg1)) + 0xe0, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintStatusText(u16 *text) {
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 22, 10, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 4);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&mMainBg1)) + 0xc0, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintPeerInfoText(s32 peer) {
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 28, 6, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 5, 6, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 8, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    gMessageTextMgr->mText1 = mReceiveBuffer->mIdText;
    gMessageTextMgr->mText2 = BuildPeerIdText(GetReadyPeerId(peer));
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TRAINER_ID_APPLICATION_NO));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&mMainBg1)) + 0x40, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 24, 2, mTextBuffer);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    SetTextColors(&mTextPrinter, 1, 2, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_ASK_EGG_TRANSFER));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&mMainBg1)) + 0x15e0, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintTitleText(u16 *text) {
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 12, 2, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 14, 10);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG2Char(pixels, GetBlockOffset(GetBgCharsBlock(&mMainBg2)) + 0x600, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintGuideText(u16 *text) {
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 25, 4, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 1);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG2Char(pixels, GetBlockOffset(GetBgCharsBlock(&mMainBg2)) + 0x900, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintDeliveryDetail(s32 deliveryIndex) {
    s32 deliveryId;
    if (deliveryIndex >= 0 && deliveryIndex < DELIVERY_MISSION_COUNT) {
        deliveryId = deliveryIndex + DELIVERY_MISSION_FIRST_ID;
        SetTextBuffer(&mTextPrinter, 23, 2, mTextBuffer);
        SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
        SetTextColors(&mTextPrinter, 2, 3, 0);
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 0, 0);
        SetTextSpacing(&mTextPrinter, 0, 2);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, GetDeliveryMissionTitle(gGameData, deliveryId));
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG0CharSub(mTextPrinter.mPixels, 32, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 15, 2, mTextBuffer);
        SetTextColors(&mTextPrinter, 2, 4, 0);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter,
                  GetKindText(gMessageTextMgr, TEXT_KIND_MAP_NAME, GetDeliveryMissionPlaceId(gGameData, deliveryId)));
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG0CharSub(mTextPrinter.mPixels, 0x5e0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 15, 2, mTextBuffer);
        SetTextColors(&mTextPrinter, 2, 4, 0);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_CLIENT));
        mTextPrinter.mPenX = 40;
        PrintText(&mTextPrinter, GetDeliveryMissionClient(gGameData, deliveryId));
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG0CharSub(mTextPrinter.mPixels, 0x9a0, mTextPrinter.mPixelsSize);
        SetTextBuffer(&mTextPrinter, 26, 10, mTextBuffer);
        SetTextColors(&mTextPrinter, 1, 5, 0);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, GetDeliveryMissionText(gGameData, deliveryId));
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        LoadBG0CharSub(mTextPrinter.mPixels, 0xd60, mTextPrinter.mPixelsSize);
    }
}

void ModeCommu::PrintTitleAndBody(s32 pairIndex, s32 number) {
    SetTextBuffer(&mTextPrinter, 26, 3, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 4);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, gTitleBodyIds[pairIndex].mTitleId));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG0CharSub(mTextPrinter.mPixels, 32, mTextPrinter.mPixelsSize);
    gMessageTextMgr->mNumber1 = number;
    SetTextBuffer(&mTextPrinter, 26, 16, mTextBuffer);
    SetTextColors(&mTextPrinter, 3, 4, 0);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, gTitleBodyIds[pairIndex].mBodyId));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG0CharSub(mTextPrinter.mPixels, 0x9e0, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintPeerSendText(s32 peer) {
    SetTextBuffer(&mTextPrinter, 26, 3, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 4);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_EGG_TRANSFER));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG0CharSub(mTextPrinter.mPixels, 32, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 28, 6, mTextBuffer);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    SetTextColors(&mTextPrinter, 3, 4, 0);
    ClearTextBuffer(&mTextPrinter);
    gMessageTextMgr->mText1 = mReceiveBuffer->mIdText;
    gMessageTextMgr->mText2 = BuildPeerIdText(GetReadyPeerId(peer));
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_SINNOH_TRAINER_ID));
    mTextPrinter.mPenX = 100;
    PrintText(&mTextPrinter, mReceiveBuffer->mIdText);
    PrintTextNewline(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_APPLICATION_NO_LABEL));
    mTextPrinter.mPenX = 100;
    PrintText(&mTextPrinter, BuildPeerIdText(GetReadyPeerId(peer)));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG0CharSub(mTextPrinter.mPixels, 0x9e0, mTextPrinter.mPixelsSize);
    SetTextBuffer(&mTextPrinter, 28, 4, mTextBuffer);
    SetTextStart(&mTextPrinter, 0, 0);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_FIORE_RANGER));
    mTextPrinter.mPenX = 100;
    PlayerRecord *playerRecord = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]];
    PrintText(&mTextPrinter, playerRecord->mName);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG0CharSub(mTextPrinter.mPixels, 0x1ee0, mTextPrinter.mPixelsSize);
}

void ModeCommu::PrintPasswordTitle() {
    SetTextBuffer(&mTextPrinter, 26, 3, mTextBuffer);
    SetTextFont(&mTextPrinter, LoadFont(0)->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 4);
    SetTextSpacing(&mTextPrinter, 0, 0);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_PASSWORD_ENTRY));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    LoadBG0CharSub(mTextPrinter.mPixels, 32, mTextPrinter.mPixelsSize);
}

s32 ModeCommu::GetTouchedMenuButton(s32 touchX, s32 touchY) {
    s32 button = -1;
    s32 i;
    if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
        for (i = 0; i < 3; i++) {
            if (mMenuButtons[i] != 0 && IsPointInTouchArea(&mMenuButtons[i]->mCursorObj, touchX, touchY)) {
                button = i;
            }
        }
    }
    return button;
}

s32 ModeCommu::GetTouchedListButton(s32 touchX, s32 touchY) {
    s32 row = -1;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
            if (IsPointInTouchArea(&mListButtons[(mScroll + i) % 5]->mCursorObj, touchX, touchY)) {
                row = i;
            }
        }
    }
    return row;
}

BOOL ModeCommu::IsBackPressed(s32 touchX, s32 touchY) {
    if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
        if (IsPointInTouchArea(&mBackButton->mCursorObj, touchX, touchY)) {
            return TRUE;
        }
    }
    if (GetPressedKeys(&gInputMgr->mInput) & KEY_B) {
        return TRUE;
    }
    return FALSE;
}

void ModeCommu::UpdateMainScroll() {
    switch (mMainScrollState) {
        case SCROLL_STATE_OUT:
            mMainScrollY -= 10;
            if (mMainScrollY < 0) {
                mMainScrollY += 0x200;
            }
            if (mMainScrollY <= 0x100) {
                mMainScrollY = 0x100;
                mMainScrollState = 0;
            }
            mMainScrollY &= 0x1ff;
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_MAIN_BG1_SCROLL, 0, mMainScrollY);
            break;
        case SCROLL_STATE_IN:
            mMainScrollY -= 10;
            if (mMainScrollY <= 0) {
                mMainScrollY = 0;
                mMainScrollState = 0;
            }
            mMainScrollY &= 0x1ff;
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_MAIN_BG1_SCROLL, 0, mMainScrollY);
            break;
    }
}

void ModeCommu::UpdateSubScroll() {
    switch (mSubScrollState) {
        case SCROLL_STATE_OUT:
            mSubScrollX = (mSubScrollX - 32) & 0x1ff;
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_SUB_BG0_SCROLL, mSubScrollX, 0);
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_SUB_BG1_SCROLL, mSubScrollX, 0);
            if (mSubScrollX == 0x100) {
                mSubScrollState = 0;
            }
            break;
        case SCROLL_STATE_IN:
            mSubScrollX = (mSubScrollX - 32) & 0x1ff;
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_SUB_BG0_SCROLL, mSubScrollX, 0);
            gCallQueue->QueueCallTwoArgs(QUEUED_CALL_SET_SUB_BG1_SCROLL, mSubScrollX, 0);
            if (mSubScrollX == 0) {
                mSubScrollState = 0;
            }
            break;
    }
    PlaceCharacterObj();
}

// steps the sub screen blend weight toward its end value
void ModeCommu::UpdateSubBlend() {
    s32 end = mSubBlendEnd;
    s32 blend = mSubBlend;
    if (blend > end) {
        mSubBlend = blend - 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mSubBlend, 16 - mSubBlend);
    } else if (blend < end) {
        mSubBlend = blend + 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mSubBlend, 16 - mSubBlend);
    }
}

// Runs the connection top menu: shows the buttons, acts on the choice, handles the unlock.
FactoryBase *ModeCommu::UpdateTopMenuState(s32 touchX, s32 touchY) {
    s32 i;
    switch (mStep) {
        case 0:
            // Once faded in, set up the buttons; they differ when there is a day count.
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    gModeMgr->mSleepEnabled = 0;
                    gModeMgr->mResetEnabled = 0;
                    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
                    mSubBlendEnd = 0;
                    if (mDayCount != 0) {
                        s32 z = 0;
                        s32 y = 0;
                        InitEggMenuButtons();
                        for (i = 0; i < 2; i++) {
                            s32 k = i * 56;
                            SetCursorObjPosition(&mMenuButtons[i]->mCursorObj, 0x80, (s16) (k - 52));
                            StartCursorObjMove(&mMenuButtons[i]->mCursorObj, 0x80, k + 60, z, 8);
                            SetCursorObjParked(&mMenuButtons[i]->mCursorObj, y);
                        }
                    } else {
                        s32 z = 0;
                        s32 y = 0;
                        InitMenuButtons();
                        for (i = 0; i < 2; i++) {
                            if (mMenuButtons[i] != 0) {
                                s32 k = i * 56;
                                SetCursorObjPosition(&mMenuButtons[i]->mCursorObj, 0x80, (s16) (k - 52));
                                StartCursorObjMove(&mMenuButtons[i]->mCursorObj, 0x80, k + 60, z, 8);
                                SetCursorObjParked(&mMenuButtons[i]->mCursorObj, y);
                            }
                        }
                    }
                    if (mHasAnyDelivery == 0) {
                        SetCursorObjPaletteOffset(&mMenuButtons[0]->mCursorObj, 1);
                    }
                    PrintBackButtonText(TEXT_ID_COMMU_BACK);
                    PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_TO_SELECT));
                    mStep = 1;
                }
            }
            break;
        // Wait until the buttons stop moving.
        case 1:
            for (i = 0; i < 3; i++) {
                WhitePaletteCursorObj *button = mMenuButtons[i];
                if (button != NULL) {
                    if (button->mCursorObj.mDelayed != 0 || button->mCursorObj.mMoving != FALSE) {
                        break;
                    }
                }
            }
            if (i == 3) {
                mStep = 4;
                mTimer = 0;
            }
            break;
        case 4:
            if (mTimer != 0) {
                mTimer -= 1;
            }
            if (mPasswordUnlocked == 0) {
                // A held special key combination unlocks password entry, once and only while the stamp is unused.
                if (IsStampUndated(gGameData)) {
                    if (IsStampStateSet(gGameData) == FALSE) {
                        if ((GetHeldKeys(&gInputMgr->mInput) & (KEY_LEFT | KEY_R | KEY_X)) ==
                            (KEY_LEFT | KEY_R | KEY_X)) {
                            SetPasswordUnlocked(gGameData, TRUE);
                            mPasswordUnlocked = 1;
                            mStateFgmHandle.Play(SE_CON_FIND);
                            PrintGuideText(
                                GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_SCREEN_GUIDE));
                            LoadMainBg1(gMenuRnet1DatName, 0, 7);
                            PrintMessageText(
                                GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_ENTER_PASSWORD_ADDED));
                            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
                            mStep = 5;
                        }
                    }
                }
            }
            mEntryIndex = GetTouchedMenuButton(touchX, touchY);
            if (mEntryIndex != -1) {
                // Delivery cannot be opened with nothing to deliver: say so, but not on every touch.
                if (mEntryIndex == 0 && mHasAnyDelivery == 0) {
                    if (mTimer == 0) {
                        PrintGuideText(
                            GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_NO_DELIVERY_MISSIONS));
                        mFgmHandle.Play(SE_CLOSE_B);
                        mTimer = 90;
                    }
                } else {
                    PressCursorObj(&mMenuButtons[mEntryIndex]->mCursorObj, 0, 2, 2, 0, 0);
                    mStep = 8;
                    mFgmHandle.Play(SE_OPEN_A);
                    if (mEntryIndex == 1) {
                        mCommuChars.SetAllStates(CHAR_STATE_LEAVE);
                        mSubBlendEnd = 16;
                    } else if (mEntryIndex == 2) {
                        mCommuChars.SetAllStates(CHAR_STATE_LEAVE);
                        mSubBlendEnd = 16;
                    }
                }
            } else if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            }
            break;
        case 8:
            if (mMenuButtons[mEntryIndex]->mCursorObj.mPressTimer == 0) {
                s32 z = 0;
                if (mDayCount != 0) {
                    for (i = 0; i < 2; i++) {
                        if (mMenuButtons[i] != 0) {
                            StartCursorObjMove(&mMenuButtons[i]->mCursorObj, 0x80, i * 56 + 172, z, 8);
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (mMenuButtons[i] != 0) {
                            StartCursorObjMove(&mMenuButtons[i]->mCursorObj, 0x80, i * 56 + 172, z, 8);
                        }
                    }
                }
                mStep = 9;
            }
            break;
        // Once the buttons are gone, open the chosen screen.
        case 9: {
            s32 parked = 1;
            for (i = 0; i < 3; i++) {
                WhitePaletteCursorObj *button = mMenuButtons[i];
                if (button != NULL) {
                    if (button->mCursorObj.mDelayed != 0 || button->mCursorObj.mMoving != FALSE) {
                        break;
                    }
                    SetCursorObjParked(&button->mCursorObj, parked);
                }
            }
            if (i == 3) {
                ReleaseMenuButtons();
                if (mDayCount != 0) {
                    switch (mEntryIndex) {
                        case 0:
                            SetState(COMMU_STATE_DELIVERY_LIST);
                            break;
                        case 1:
                            SetState(COMMU_STATE_EGG_REPORT);
                            break;
                    }
                } else {
                    switch (mEntryIndex) {
                        case 0:
                            SetState(COMMU_STATE_DELIVERY_LIST);
                            break;
                        case 1:
                            SetState(COMMU_STATE_PASSWORD_ENTRY);
                            break;
                    }
                }
            }
            break;
        }
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                StartMainFadeToBlack(60);
                StartSubFadeToBlack(60);
                StopCurrentSoundSeq(60);
                mStep = 11;
            }
            break;
        case 11:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    return gFactoryModeTitle;
                }
            }
            break;
        case 5:
            if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                mStep = 12;
            }
            break;
        // Write the unlock to the save before going on.
        case 12:
            gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
            mMessageWindow = SetupMessageWindow(7);
            SetupMessageWindowBg(mMessageWindow, 2);
            StartMessageTextById(mMessageWindow, TEXT_ID_SYSTEM_SAVING_DATA);
            mStep = 13;
            mSaveEntryIndex = 0;
            mSaveRunning = 0;
            break;
        case 13: {
            s32 saveResult;
            if (mSaveRunning != 0) {
                saveResult = AdvanceSaveRequests(gSaveFileMgr);
                if (saveResult == SAVE_FILE_RESULT_OK) {
                    mSaveRunning = 0;
                }
            }
            if (mSaveRunning == 0) {
                mSaveCopy = new CommonData;
                BuildCommonData(gGameData, mSaveCopy);
                saveResult = WriteSaveFile(gSaveFileMgr, mSaveCopy, sizeof(CommonData), SAVE_FILE_NUMBER_COMMON, 0);
                mStep = 14;
            }
            switch (saveResult) {
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    SetSaveErrorState();
                    break;
            }
            break;
        }
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case SAVE_FILE_RESULT_OK:
                    mMessageWindow->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow)) {
                        delete mMessageWindow;
                    }
                    if (mSaveCopy != NULL) {
                        delete mSaveCopy;
                        mSaveCopy = NULL;
                    }
                    mStep = 15;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    SetSaveErrorState();
                    break;
            }
            break;
        case 15:
            LoadMainBg2(TEXT_ID_COMMU_DATA_SAVED);
            mStep = 16;
            break;
        case 16:
            if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                mFgmHandle.Play(SE_CLOSE_B);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                for (i = 0; i < 2; i++) {
                    if (mMenuButtons[i] != 0) {
                        StartCursorObjMove(&mMenuButtons[i]->mCursorObj, 0x80, i * 56 + 172, 0, 8);
                    }
                }
                mStep = 17;
            }
            break;
        case 17: {
            s32 parked = 1;
            for (i = 0; i < 3; i++) {
                WhitePaletteCursorObj *button = mMenuButtons[i];
                if (button != NULL) {
                    if (button->mCursorObj.mDelayed != 0 || button->mCursorObj.mMoving != FALSE) {
                        break;
                    }
                    SetCursorObjParked(&button->mCursorObj, parked);
                }
            }
            if (i == 3) {
                ReleaseMenuButtons();
                SetState(COMMU_STATE_TOP_MENU);
            }
            break;
        }
    }
    UpdateMessageWindows(&mWindowMgr);
    return NULL;
}

// Runs the list of unlocked delivery missions: shows a picked one and starts it if confirmed.
FactoryBase *ModeCommu::UpdateDeliveryListState(s32 touchX, s32 touchY) {
    s32 rowsStill = 1;
    if (mHaishinIcon != NULL) {
        UpdateMenuTitleIcon(mHaishinIcon);
    }
    switch (mStep) {
        case 0: {
            s32 i;
            s32 parked = 0;
            s32 offsetX = -0x56;
            s32 offsetY = 0;
            if (mHaishinIcon == NULL) {
                mHaishinIcon = new MenuTitleIcon;
                LoadMenuTitleIcon(mHaishinIcon, "mainmenu/icon_haishin.dat");
                SetObjPosition(&mHaishinIcon->mObj, 24, -0x20);
                SetObjParked(&mHaishinIcon->mObj, FALSE);
                SetMenuTitleIconTarget(mHaishinIcon, 22, 21);
            }
            LoadSubBg0And1(1);
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_TO_SELECT_MISSION));
            if (mListNames == NULL) {
                mListNames = (u16 **) AllocBlock(0x1c);
            }
            mListCount = 0;
            for (i = 0; i < DELIVERY_MISSION_COUNT; i++) {
                s32 missionId = i + DELIVERY_MISSION_FIRST_ID;
                if (IsDeliveryMissionUnlocked(gGameData, missionId)) {
                    mListNames[mListCount] = GetDeliveryMissionTitle(gGameData, missionId);
                    mDeliveryIndices[mListCount] = i;
                    mListCount += 1;
                }
            }
            SetupList(mListCount, mListNames);
            // Mark the missions that are new.
            for (i = 0; i < 5; i++) {
                if (IsDeliveryMissionNew(gGameData, mDeliveryIndices[i] + DELIVERY_MISSION_FIRST_ID)) {
                    SetObjParked(mNewMarks[i], parked);
                } else {
                    SetObjParked(mNewMarks[i], TRUE);
                }
                SetCursorObjFollowObj(&mListButtons[i]->mCursorObj, mNewMarks[i], offsetX, offsetY);
                if (!GetStatMatchedVariable(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]])) {
                    SetCursorObjPaletteOffset(&mListButtons[i]->mCursorObj, 1);
                }
            }
            mStep = 1;
            break;
        }
        case 1: {
            s32 i;
            for (i = 0; i < 4; i++) {
                WhitePaletteCursorObj *button = mListButtons[i];
                if (button->mCursorObj.mDelayed != 0 || button->mCursorObj.mMoving != 0) {
                    rowsStill = 0;
                }
            }
            if (rowsStill == 1) {
                mStep = 4;
            }
            break;
        }
        case 3: {
            MenuTitleIcon *icon;
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                HideTextWindow();
                mStep = 4;
                mTimer = 0;
                mHaishinIcon->mState = MENU_TITLE_ICON_STATE_MOVE_OUT;
                icon = mHaishinIcon;
                icon->mMoveTimer = 8;
                icon->mDelayTimer = 0;
                mSubScrollState = SCROLL_STATE_OUT;
            }
            break;
        }
        case 4:
            if (mTimer != 0) {
                mTimer -= 1;
            }
            UpdateList(touchX, touchY, mListNames);
            if (mEntryIndex != -1) {
                // A pick opens the mission only if the player's record allows it; otherwise it shows a notice.
                if (GetStatMatchedVariable(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]])) {
                    MenuTitleIcon *icon;
                    s32 buttonIndex = (mScroll + mEntryIndex) % 5;
                    PressCursorObj(&mListButtons[buttonIndex]->mCursorObj, 0, 2, 2, 0, 0);
                    mFgmHandle.Play(SE_ENTER_D);
                    PrintDeliveryDetail(mDeliveryIndices[mScroll + mEntryIndex]);
                    ShowCharacterObj(mDeliveryIndices[mScroll + mEntryIndex]);
                    mHaishinIcon->mState = MENU_TITLE_ICON_STATE_MOVE_IN;
                    icon = mHaishinIcon;
                    icon->mMoveTimer = 8;
                    icon->mDelayTimer = 0;
                    mSubScrollState = SCROLL_STATE_IN;
                    mStep = 8;
                } else if (mTimer == 0) {
                    PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_MISSIONS_AFTER_ENDING));
                    mFgmHandle.Play(SE_CLOSE_B);
                    mTimer = 90;
                }
            } else if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            }
            break;
        case 8: {
            s32 buttonIndex = (mScroll + mEntryIndex) % 5;
            if (mListButtons[buttonIndex]->mCursorObj.mPressTimer == 0) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                PrintMessageText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_ASK_START_MISSION));
                ShowTextWindow(TRUE, 24, 49, 232, 134);
                mStep = 9;
            }
            break;
        }
        case 9:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_YES) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    StopCurrentSoundSeq(60);
                    mStep = 21;
                } else {
                    mStep = 3;
                }
            }
            break;
        // Going back: slide the rows out, then free everything the list made.
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                s32 i;
                s32 visibleCount = 4;
                s32 z = 0;
                if (mListCount < 5) {
                    visibleCount = mListCount;
                }
                for (i = 0; i < visibleCount; i++) {
                    s32 buttonX = GetObjX(&mListButtons[i]->mCursorObj);
                    StartCursorObjMove(&mListButtons[(mScroll + i) % 5]->mCursorObj, buttonX, i * 28 + 156, z, 8);
                }
                SetCursorObjParked(&mListButtons[(mScroll + 4) % 5]->mCursorObj, 1);
                mScrollBar.SetParked(TRUE);
                mStep = 11;
            }
            break;
        case 11: {
            s32 i = 0;
            s32 firstRow = mScroll;
            s32 z = 0;
            for (; i < 4; i++) {
                WhitePaletteCursorObj *button = mListButtons[(firstRow + i) % 5];
                if (button->mCursorObj.mDelayed != 0 || button->mCursorObj.mMoving != 0) {
                    rowsStill = z;
                }
            }
            if (rowsStill == 1) {
                for (i = 0; i < 5; i++) {
                    SetCursorObjFollowObj(&mListButtons[i]->mCursorObj, 0, 0, 0);
                    SetCursorObjParked(&mListButtons[i]->mCursorObj, 1);
                    SetObjParked(mNewMarks[i], TRUE);
                }
                ReleaseListButtons();
                ShowCharacterObj(-1);
                if (mListNames != NULL) {
                    FreeBlock(mListNames);
                    mListNames = NULL;
                }
                if (mHaishinIcon != NULL) {
                    delete mHaishinIcon;
                    mHaishinIcon = NULL;
                }
                SetState(COMMU_STATE_TOP_MENU);
            }
            break;
        }
        case 21:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    gModeMgr->SetupGameForMission(mDeliveryIndices[mScroll + mEntryIndex] + DELIVERY_MISSION_FIRST_ID);
                    return gFactoryModeField;
                }
            }
            break;
    }
    return NULL;
}

// Waits for a delivery being broadcast until it is found, it fails or the player backs out.
FactoryBase *ModeCommu::UpdateBeaconSearchState(s32 touchX, s32 touchY) {
    switch (mStep) {
        case 0:
            mStep = 1;
            break;
        case 1:
            if (StartBeaconDownload(mDataBuffer, ReceiveBeaconEvent, (u32) mBeaconWork) == FALSE) {
                SetErrorState(0);
                StopBeaconDownload();
            } else {
                mStateFgmHandle.Play(SE_CON_SEARCH);
                PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_SCANNING_FOR_MISSION));
                PrintBackButtonText(TEXT_ID_COMMU_CANCEL);
                SetObjPosition(mAntennaIcon, 0xf0, 0xb4);
                mAntennaIcon->mKind = COMMU_ANTENNA_BEACON;
                mAntennaIcon->SetVisible(TRUE);
                mCommuChars.SetAllStates(CHAR_STATE_KYOROKYORO);
                mStep = 4;
            }
            break;
        case 3:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                HideTextWindow();
                mStep = 4;
            }
            break;
        case 4:
            if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            } else if (mTimer == 0) {
                if (mBeaconStatus == BEACON_STATUS_FOUND || mBeaconStatus == BEACON_STATUS_DONE) {
                    if (GetBeaconInfoChunk()) {
                        PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_MISSION_FOUND));
                        mCommuChars.SetAllStates(CHAR_STATE_MITSUKETA);
                        mMachines.Lower(FALSE);
                        mTimer = 60;
                        mStateFgmHandle.Play(SE_CON_FIND);
                    }
                } else if (mBeaconStatus == BEACON_STATUS_FAILED) {
                    SetErrorState(0);
                    mAntennaIcon->SetVisible(FALSE);
                    mStateFgmHandle.Stop(0);
                    StopBeaconDownload();
                }
            } else if ((s8) mCommuChars.mCommuChars[0]->mDescIndex == CHAR_DESC_JUNBI &&
                       (s8) mCommuChars.mCommuChars[1]->mDescIndex == CHAR_DESC_JUNBI) {
                mTimer--;
                if (mTimer == 0) {
                    SetState(COMMU_STATE_BEACON_INFO);
                }
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                PrintMessageText(
                    GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_WILL_BE_CANCELED));
                ShowTextWindow(TRUE, 24, 49, 232, 134);
                mStep = 11;
            }
            break;
        case 11:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_YES) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    StopCurrentSoundSeq(60);
                    mStateFgmHandle.Stop(0);
                    mStep = 21;
                    mAntennaIcon->SetVisible(FALSE);
                    StopBeaconDownload();
                } else {
                    mStep = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return NULL;
}

// Runs the screen showing a found delivery's text and asks whether to download it.
FactoryBase *ModeCommu::UpdateBeaconInfoState(s32 touchX, s32 touchY) {
    BeaconInfoChunk *info = GetBeaconInfoChunk();
    switch (mStep) {
        case 0:
            mStep = 4;
            LoadMainBg1(gMenuRnet1DatName, 0, 7);
            PrintMessageText(info->mDeliveryText);
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_MISSION_CAN_BE_UNLOCKED));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            InitConfirmButton(TEXT_ID_COMMU_DOWNLOAD, 0x80, 0x68, 0);
            break;
        case 3:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                if (info != NULL) {
                    PrintMessageText(info->mDeliveryText);
                }
                SetCursorObjParked(&mConfirmButton->mCursorObj, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mStep = 4;
            }
            break;
        case 4:
            if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                if (IsPointInTouchArea(&mConfirmButton->mCursorObj, touchX, touchY)) {
                    PressCursorObj(&mConfirmButton->mCursorObj, 0, 2, 1, 0, 0);
                    mFgmHandle.Play(SE_OPEN_A);
                    mStep = 5;
                }
            }
            break;
        case 5:
            if (mConfirmButton->mCursorObj.mPressTimer == 0) {
                SetCursorObjParked(&mConfirmButton->mCursorObj, 1);
                // A delivery already unlocked is asked about once more first.
                if (IsDeliveryMissionUnlocked(gGameData, ParseDeliveryIndex(info->mDeliveryNumberText) +
                                                             DELIVERY_MISSION_FIRST_ID)) {
                    LoadMainBg1(gMenuRnet1DatName, 0, 7);
                    PrintMessageText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_ASK_DOWNLOAD_AGAIN));
                    ShowTextWindow(TRUE, 24, 49, 232, 134);
                    mStep = 6;
                } else {
                    mStep = 9;
                }
            }
            break;
        case 6:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_NO) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    StopCurrentSoundSeq(60);
                    mStep = 21;
                    mAntennaIcon->SetVisible(FALSE);
                    StopBeaconDownload();
                } else {
                    mStep = 9;
                }
            }
            break;
        case 9:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                HideTextWindow();
                mStep = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                SetCursorObjParked(&mConfirmButton->mCursorObj, 1);
                SetState(COMMU_STATE_DOWNLOAD);
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                PrintMessageText(
                    GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_WILL_BE_CANCELED));
                ShowTextWindow(TRUE, 24, 49, 232, 134);
                SetCursorObjParked(&mConfirmButton->mCursorObj, 1);
                mStep = 11;
            }
            break;
        case 11:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_YES) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    StopCurrentSoundSeq(60);
                    mStep = 21;
                    mAntennaIcon->SetVisible(FALSE);
                    StopBeaconDownload();
                } else {
                    mStep = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return NULL;
}

// Runs the download: fills the gauge as parts arrive, then checks the data or shows an error.
FactoryBase *ModeCommu::UpdateDownloadState(s32 touchX, s32 touchY) {
    if (mDownloadTimer != 0) {
        mDownloadTimer -= 1;
    }
    switch (mStep) {
        case 0:
            // The download gives up after two minutes.
            mDownloadTimer = 0x1c20;
            mStep = 4;
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_DATA));
            mMachines.SetMachineDesc(1);
            mCommuChars.SetAllStates(CHAR_STATE_BIRIBIRI);
            mGaugeLevel = 0;
            mTimer = 15;
            mStateFgmHandle.Play(SE_CON_DOWNLOAD);
            break;
        case 3:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                HideTextWindow();
                mStep = 4;
            }
            break;
        case 4:
            if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            } else {
                // The gauge climbs one step at a time towards the share of parts received.
                s32 level = GetReceivedChunkCount() * 7 / GetDownloadChunkCount();
                if (mTimer != 0) {
                    mTimer -= 1;
                } else if (mGaugeLevel < level) {
                    mGaugeLevel += 1;
                    mTimer = 15;
                    mMachines.mHyouji.SetDescAndLevel(0, mGaugeLevel);
                }
                if (mGaugeLevel == 7 && mBeaconStatus == BEACON_STATUS_DONE) {
                    SignedArchive archive;
                    mDataSize = GetDownloadSize();
                    mAntennaIcon->SetVisible(FALSE);
                    SetSignedArchive(&archive, mDataBuffer, mDataSize);
                    if (VerifySignedArchive(&archive) && IsDownloadChecksumOk()) {
                        CopyDeliveryText((DeliveryMissionFile *) GetArchiveEntryData(&archive, 0));
                        StopBeaconDownload();
                        SetState(COMMU_STATE_DELIVERY_SAVE);
                    } else {
                        mStateFgmHandle.Stop(0);
                        StopBeaconDownload();
                        SetErrorState(1);
                    }
                } else if (mBeaconStatus == BEACON_STATUS_FAILED || mDownloadTimer == 0) {
                    SetErrorState(0);
                    mAntennaIcon->SetVisible(FALSE);
                    mStateFgmHandle.Stop(0);
                    StopBeaconDownload();
                } else if (level < 7 && GetBeaconLinkLevel() <= 1) {
                    SetState(COMMU_STATE_WEAK_LINK);
                }
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                PrintMessageText(
                    GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_WILL_BE_CANCELED));
                ShowTextWindow(TRUE, 24, 49, 232, 134);
                mStep = 11;
            }
            break;
        case 11:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_YES) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    mStateFgmHandle.Stop(0);
                    StopCurrentSoundSeq(60);
                    mStep = 21;
                    mAntennaIcon->SetVisible(FALSE);
                    StopBeaconDownload();
                } else {
                    mStep = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return NULL;
}

// Reads a delivery from an inserted cartridge, checks it and asks before taking it.
FactoryBase *ModeCommu::UpdateCartridgeReadState(s32 touchX, s32 touchY) {
    switch (mStep) {
        case 0: {
            SignedArchive archive;
            DataFile dataFile;
            mCartridgeReadOk = ReadCartridgeData(mDataBuffer, 0);
            if (mCartridgeReadOk == 0) {
                SetErrorState(0);
                break;
            }
            SetSignedArchive(&archive, mDataBuffer, mDataSize);
            if (VerifySignedArchive(&archive)) {
                ArchiveEntry *entry = (ArchiveEntry *) GetArchiveEntryData(&archive, 0);
                u8 *dataFileData = GetArchiveEntryData(&archive, 0) + entry->mDataFileOffset;
                s32 dataFileSize = entry->mDataFileSize;
                u16 *text;
                s32 i;
                ClearDataFile(&dataFile);
                LoadDataFileData(&dataFile, dataFileData, dataFileSize);
                mHasCartridgeDelivery = IsDeliveryMissionUnlocked(
                    gGameData,
                    ParseDeliveryIndex(FindDataFileEntry(&dataFile, "scenariolist")) + DELIVERY_MISSION_FIRST_ID);
                text = GetArchiveText(&archive);
                for (i = 0;; i++) {
                    mDeliveryText[i] = text[i];
                    if (mDeliveryText[i] == 0) {
                        break;
                    }
                }
            } else {
                SetErrorState(0);
                break;
            }
            mCommuChars.SetAllStates(CHAR_STATE_MITSUKETA);
            mMachines.Lower(FALSE);
            LoadMainBg1(gMenuRnet1DatName, 0, 7);
            PrintMessageText(mDeliveryText);
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_MISSION_CAN_BE_UNLOCKED));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            InitConfirmButton(TEXT_ID_COMMU_DOWNLOAD, 0x80, 0x68, 0);
            mStep = 1;
            break;
        }
        case 1:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    gModeMgr->mSleepEnabled = 0;
                    gModeMgr->mResetEnabled = 0;
                    mStep = 4;
                }
            }
            break;
        case 3:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                PrintMessageText(mDeliveryText);
                SetCursorObjParked(&mConfirmButton->mCursorObj, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mStep = 4;
            }
            break;
        case 4:
            if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                if (IsPointInTouchArea(&mConfirmButton->mCursorObj, touchX, touchY)) {
                    PressCursorObj(&mConfirmButton->mCursorObj, 0, 2, 1, 0, 0);
                    mFgmHandle.Play(SE_OPEN_A);
                    mStep = 5;
                }
            }
            break;
        case 5:
            if (mConfirmButton->mCursorObj.mPressTimer == 0) {
                SetCursorObjParked(&mConfirmButton->mCursorObj, 1);
                // A delivery already unlocked is asked about once more first.
                if (mHasCartridgeDelivery != 0) {
                    PrintMessageText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_ASK_DOWNLOAD_AGAIN));
                    ShowTextWindow(TRUE, 24, 49, 232, 134);
                    mStep = 6;
                } else {
                    mStep = 9;
                }
            }
            break;
        case 6:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_NO) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    StopCurrentSoundSeq(60);
                    mStep = 21;
                } else {
                    mStep = 9;
                }
            }
            break;
        case 9:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                HideTextWindow();
                mStep = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                SetCursorObjParked(&mConfirmButton->mCursorObj, 1);
                if (ReadCartridgeData(mDataBuffer, 0)) {
                    SetState(COMMU_STATE_CARTRIDGE_GAUGE);
                } else {
                    SetErrorState(0);
                }
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                PrintMessageText(
                    GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_WILL_BE_CANCELED));
                ShowTextWindow(TRUE, 24, 49, 232, 134);
                SetCursorObjParked(&mConfirmButton->mCursorObj, 1);
                mStep = 11;
            }
            break;
        case 11:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_YES) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    StopCurrentSoundSeq(60);
                    mStep = 21;
                } else {
                    mStep = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return NULL;
}

// After a good cartridge read, fills the gauge and goes on to save the delivery; a bad read is an error.
FactoryBase *ModeCommu::UpdateCartridgeGaugeState(s32 touchX, s32 touchY) {
    switch (mStep) {
        case 0:
            mStep = 4;
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_DATA));
            mMachines.SetMachineDesc(1);
            mCommuChars.SetAllStates(CHAR_STATE_BIRIBIRI);
            mGaugeLevel = 0;
            mTimer = 15;
            mStateFgmHandle.Play(SE_CON_DOWNLOAD);
            break;
        case 3:
            if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                HideTextWindow();
                mStep = 4;
            }
            break;
        case 4:
            if (IsBackPressed(touchX, touchY) == FALSE) {
                if (mTimer != 0) {
                    mTimer -= 1;
                    if (mTimer == 0) {
                        mTimer = 15;
                        mGaugeLevel += 1;
                        mMachines.mHyouji.SetDescAndLevel(0, mGaugeLevel);
                    }
                }
                if (mCartridgeReadOk == 0) {
                    SetErrorState(0);
                } else if (mGaugeLevel == 7) {
                    SetState(COMMU_STATE_DELIVERY_SAVE);
                }
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                LoadMainBg1(gMenuRnet1DatName, 0, 7);
                PrintMessageText(
                    GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_WILL_BE_CANCELED));
                ShowTextWindow(TRUE, 24, 49, 232, 134);
                mStep = 11;
            }
            break;
        case 11:
            if (UpdatePrompt()) {
                if (mAnswer == PROMPT_ANSWER_YES) {
                    StartMainFadeToBlack(60);
                    StartSubFadeToBlack(60);
                    StopCurrentSoundSeq(60);
                    mStep = 21;
                } else {
                    mStep = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return NULL;
}

static inline void SetWindow0Planes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WININ & ~0x3f) | planes;
    if (useEffect) {
        value |= 0x20;
    }
    reg_G2_WININ = value;
}

// Saves a downloaded delivery: each mission file, then the common data, then shows the result.
FactoryBase *ModeCommu::UpdateDeliverySaveState(s32 touchX, s32 touchY) {
    switch (mStep) {
        case 0:
            mFgmHandle.Play(SE_CON_COMPLETE);
            mCommuChars.SetAllStates(CHAR_STATE_YATTA);
            mMachines.SetMachineDesc(0);
            mMachines.mHyouji.SetDescAndLevel(1, 0);
            PrintBackButtonText(TEXT_ID_COMMU_EXIT);
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_COMPLETE));
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            SetWindow0Planes(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mTimer = 120;
            mStep = 12;
            break;
        case 12:
            if (mTimer != 0) {
                mTimer -= 1;
            } else {
                gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
                mMessageWindow = SetupMessageWindow(7);
                SetupMessageWindowBg(mMessageWindow, 2);
                StartMessageTextById(mMessageWindow, TEXT_ID_SYSTEM_SAVING_DATA);
                mStep = 13;
                mSaveEntryIndex = 0;
                mSaveRunning = 0;
            }
            break;
        case 13: {
            // One file per pass, waiting for the card between writes.
            s32 saveResult;
            if (mSaveRunning != 0) {
                saveResult = AdvanceSaveRequests(gSaveFileMgr);
                if (saveResult == SAVE_FILE_RESULT_OK) {
                    mSaveRunning = 0;
                }
            }
            if (mSaveRunning == 0) {
                SignedArchive archive;
                SetSignedArchive(&archive, mDataBuffer, mDataSize);
                if (mSaveEntryIndex != CountArchiveEntries(&archive)) {
                    GameData *gameData = gGameData;
                    SaveFileMgr *saveFileMgr;
                    RegisterDeliveryMission(gameData,
                                            (DeliveryMissionFile *) GetArchiveEntryData(&archive, mSaveEntryIndex));
                    saveFileMgr = gSaveFileMgr;
                    saveResult = WriteSaveFileByName(saveFileMgr, GetArchiveEntryData(&archive, mSaveEntryIndex),
                                                     GetArchiveEntrySize(&archive, mSaveEntryIndex),
                                                     GetArchiveEntryName(&archive, mSaveEntryIndex));
                    mSaveEntryIndex += 1;
                } else {
                    mSaveCopy = new CommonData;
                    BuildCommonData(gGameData, mSaveCopy);
                    saveResult = WriteSaveFile(gSaveFileMgr, mSaveCopy, sizeof(CommonData), SAVE_FILE_NUMBER_COMMON, 0);
                    mStep = 14;
                }
            }
            switch (saveResult) {
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    SetSaveErrorState();
                    break;
            }
            break;
        }
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case SAVE_FILE_RESULT_OK:
                    mMessageWindow->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow)) {
                        delete mMessageWindow;
                    }
                    if (mSaveCopy != NULL) {
                        delete mSaveCopy;
                        mSaveCopy = NULL;
                    }
                    LoadMainBg1(gMenuRnet1DatName, 0, 7);
                    gMessageTextMgr->mText1 = mDeliveryText;
                    PrintMessageText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_EGG_MISSION_ASSIGNED));
                    ShowTextWindow(FALSE, 24, 49, 232, 134);
                    mStep = 10;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    SetSaveErrorState();
                    break;
            }
            break;
        case 10:
            gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
            mMessageWindow = SetupMessageWindow(7);
            SetupMessageWindowBg(mMessageWindow, 2);
            StartMessageTextById(mMessageWindow, TEXT_ID_SYSTEM_DATA_SAVED);
            mStep = 21;
            break;
        case 21:
            break;
    }
    UpdateMessageWindows(&mWindowMgr);
    return NULL;
}

// Warns of a weak link and waits for it to improve, giving up after two minutes.
FactoryBase *ModeCommu::UpdateWeakLinkState(s32 touchX, s32 touchY) {
    switch (mStep) {
        case 0:
            mWeakLinkTimer = 0x1c20;
            mStep = 4;
            LoadMainBg1(gMenuRnet1DatName, 0, 7);
            PrintMessageText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_SIGNAL_WEAK));
            ShowTextWindow(FALSE, 24, 49, 232, 134);
            SetObjPosition(mWeakLinkIcon, 200, 104);
            mWeakLinkIcon->SetVisible(TRUE);
            break;
        case 4:
            if (GetReceivedChunkCount() * 7 / GetDownloadChunkCount() == 7 || GetBeaconLinkLevel() > 1) {
                PrintMessageText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_SCREEN_MESSAGE));
                mTimer = 60;
                mStep = 10;
            } else {
                mWeakLinkTimer -= 1;
                if (mWeakLinkTimer == 0) {
                    mWeakLinkIcon->SetVisible(FALSE);
                    HideTextWindow();
                    mAntennaIcon->SetVisible(FALSE);
                    mStateFgmHandle.Stop(0);
                    StopBeaconDownload();
                    SetErrorState(0);
                }
            }
            break;
        case 10:
            if (mTimer != 0) {
                mTimer -= 1;
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                mStep = 11;
            }
            break;
        case 11:
            mWeakLinkIcon->SetVisible(FALSE);
            HideTextWindow();
            SetState(mPrevState);
            mStep = 4;
            break;
    }
    return NULL;
}

// Shows the error that occurred and returns to the title when the player goes on.
FactoryBase *ModeCommu::UpdateErrorState(s32 touchX, s32 touchY) {
    switch (mStep) {
        case 0:
            mStep = 4;
            mMachines.SetMachineDesc(0);
            mCommuChars.SetAllStates(CHAR_STATE_ZANNEN);
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, gErrorTextIds[mErrorIndex]));
            PrintBackButtonText(TEXT_ID_COMMU_CANCEL);
            mTimer = 60;
            break;
        case 4:
            if (mTimer != 0) {
                mTimer -= 1;
                break;
            }
            if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mFgmHandle.Play(SE_CLOSE_B);
                mStep = 10;
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                mFgmHandle.Play(SE_CLOSE_B);
                mStep = 10;
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                StartMainFadeToBlack(60);
                StartSubFadeToBlack(60);
                StopCurrentSoundSeq(60);
                mStep = 21;
            }
            break;
        case 21:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return NULL;
}

FactoryBase *ModeCommu::UpdateSaveErrorState(s32 touchX, s32 touchY) {
    switch (mStep) {
        case 0:
            if (IsMainScreenFadeDone()) {
                if (IsSubScreenFadeDone()) {
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow)) {
                        delete mMessageWindow;
                        mMessageWindow = NULL;
                    }
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x0a00;
                    LoadMainBg1("mainmenu/menu_saveblack.dat", 0, 0);
                    LoadMainBg3("mainmenu/menu_saveblack.dat");
                    mStep = 1;
                    FadeInMainScreen(1);
                }
            }
            break;
        case 1:
            if (IsMainScreenFadeDone()) {
                gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
                mMessageWindow = SetupMessageWindow(6);
                SetupMessageWindowBg(mMessageWindow, 1);
                StartMessageTextById(mMessageWindow, TEXT_ID_SYSTEM_DATA_WRITE_FAILED);
                mStep = 4;
            }
            break;
        case 4:
            break;
    }
    UpdateMessageWindows(&mWindowMgr);
    return NULL;
}

// Shows the eggs of the kind chosen for today until the player backs out or goes on to find a friend.
FactoryBase *ModeCommu::UpdateEggReportState(s32 touchX, s32 touchY) {
    PlaceDayCountObj();
    switch (mStep) {
        case 0:
            RequestSeq(SOUND_SEQ_ID(GROUP_COMMU, SEQ_EGG), 20);
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 30, 16, 16);
            mEggs.SetAllStates(COMMU_EGG_STATE_MOVE_IN);
            LoadMainBg1("mainmenu/menu_rnet5.dat", 128, 0);
            mMainScrollState = SCROLL_STATE_IN;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            InitDayCountObj();
            LoadSubBg0And1(3);
            mSubScrollState = SCROLL_STATE_IN;
            mTimer = 30;
            mStep = 1;
            break;
        case 1:
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_SCREEN_GUIDE));
            PrintTitleAndBody(mEggKind, 0);
            mStep = 2;
            break;
        case 2:
            if (mMainScrollState == 0) {
                if (--mTimer == 0) {
                    mStep = 4;
                    switch (mEggKind) {
                        case 0:
                        case 1:
                            mEggs.SetAllStates(2);
                            break;
                        case 2:
                        case 3:
                            mEggs.SetAllStates(3);
                            break;
                        case 4:
                        case 5:
                            mEggs.SetAllStates(4);
                            break;
                        case 6:
                        case 7:
                            mEggs.SetAllStates(5);
                            break;
                        case 8:
                            mEggs.SetAllStates(6);
                            break;
                    }
                }
            }
            break;
        case 4:
            if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mEggs.SetAllStates(COMMU_EGG_STATE_MOVE_OUT);
                mMainScrollState = SCROLL_STATE_OUT;
                mSubScrollState = SCROLL_STATE_OUT;
                mStep = 11;
                mFgmHandle.Play(SE_CLOSE_B);
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                mEggs.SetAllStates(COMMU_EGG_STATE_MOVE_OUT);
                mMainScrollState = SCROLL_STATE_OUT;
                mSubScrollState = SCROLL_STATE_OUT;
                mStep = 9;
                mFgmHandle.Play(SE_OPEN_A);
            }
            break;
        case 9:
            if (mMainScrollState == 0 && mSubScrollState == 0) {
                ReleaseDayCountObj();
                SetState(COMMU_STATE_PEER_SEARCH);
            }
            break;
        case 11:
            if (mBackButton->mCursorObj.mPressTimer == 0 && mSubScrollState == 0) {
                ReleaseDayCountObj();
                ReturnToTopMenu();
            }
            break;
    }
    return NULL;
}

// Waits, as the hosting side, for another player to connect and be ready.
FactoryBase *ModeCommu::UpdatePeerSearchState(s32 touchX, s32 touchY) {
    PlaceStartButton();
    PlaceAntennaIcon();
    switch (mStep) {
        case 0:
            LoadMainBg1("mainmenu/menu_rnet6.dat", 0x80, 0);
            mMainScrollState = SCROLL_STATE_IN;
            PrintBackButtonText(TEXT_ID_COMMU_CANCEL);
            mSubScrollState = SCROLL_STATE_IN;
            QueueSubBgPalettes(1);
            PrintTitleAndBody(9, 0);
            // Coming back from the confirm screen, wait for the old link to close first.
            if (mPrevState == COMMU_STATE_PEER_CONFIRM) {
                PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_FOLLOW_DIAMOND_OR_PEARL));
                mStep = 1;
            } else {
                PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_SEND_MESSAGE));
                InitStartButton();
                mTimer = 30;
                mStep = 4;
            }
            break;
        case 1:
            if (mWirelessRunning == 0) {
                mTimer = 10;
                mStep = 6;
            }
            break;
        case 4:
            if (mMainScrollState == 0) {
                if (mTimer != 0) {
                    mTimer -= 1;
                    break;
                }
                if (IsBackPressed(touchX, touchY)) {
                    PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                    mMainScrollState = SCROLL_STATE_OUT;
                    mSubScrollState = SCROLL_STATE_OUT;
                    mStep = 10;
                    mFgmHandle.Play(SE_CLOSE_B);
                } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                    if (IsPointInTouchArea(&mStartButton->mCursorObj, touchX, touchY)) {
                        PressCursorObj(&mStartButton->mCursorObj, 0, 2, 1, 0, 0);
                        mSubScrollState = SCROLL_STATE_OUT;
                        mStep = 5;
                        mFgmHandle.Play(SE_OPEN_A);
                    }
                }
            }
            break;
        case 5:
            if (mStartButton->mCursorObj.mPressTimer == 0) {
                if (mSubScrollState == 0) {
                    ReleaseStartButton();
                    SetObjParked(mWirelessOnIcon, TRUE);
                    mTimer = 10;
                    mStep = 6;
                }
            }
            break;
        case 6:
            mTimer -= 1;
            if (mTimer == 0) {
                PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_FOLLOW_DIAMOND_OR_PEARL));
                PrintStatusText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_SENDING_RECRUITMENT));
                QueueSubBgPalettes(2);
                PrintTitleAndBody(10, 0);
                mSubScrollState = SCROLL_STATE_IN;
                mStep = 7;
                mStateFgmHandle.Play(SE_CON_SEARCH);
                mTimer = 0xe10;
                mPeerStep = COMMU_PEER_STEP_CONNECT_WAIT;
                SetupWireless();
                StartWirelessParent();
                SetObjPosition(mAntennaIcon, 0, 0xe0);
                mAntennaIcon->mKind = COMMU_ANTENNA_PEER;
                mAntennaIcon->SetVisible(TRUE);
                mWirelessRunning = 1;
            }
            break;
        case 7:
            if (IsBackPressed(touchX, touchY)) {
                if (mSubScrollState == 0) {
                    PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                    mMainScrollState = SCROLL_STATE_OUT;
                    mSubScrollState = SCROLL_STATE_OUT;
                    mStep = 10;
                    mFgmHandle.Play(SE_CLOSE_B);
                    if (mWirelessRunning != 0) {
                        RequestWirelessEnd();
                    }
                }
            } else {
                switch (mPeerStep) {
                    case COMMU_PEER_STEP_CONNECT_WAIT:
                        if (CountPeers()) {
                            mPeerStep = COMMU_PEER_STEP_CONNECTED;
                            StartReadyReceive();
                            PrintStatusText(
                                GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TRAINER_RESPONDED));
                            PrintTitleAndBody(11, 0);
                            // A peer connected: give it a couple of minutes to say it is ready.
                            mFgmHandle.Play(SE_CON_FIND);
                            mTimer = 0x1c20;
                            mPeerStep = COMMU_PEER_STEP_READY_WAIT;
                        } else {
                            mTimer -= 1;
                            if (mTimer == 0) {
                                PrintGuideText(
                                    GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_SCREEN_GUIDE));
                                PrintStatusText(
                                    GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_NO_RESPONSE));
                                mPeerStep = COMMU_PEER_STEP_NONE_FOUND;
                                mTimer = 60;
                                mStateFgmHandle.Stop(0);
                                if (mWirelessRunning != 0) {
                                    RequestWirelessEnd();
                                }
                            }
                        }
                        break;
                    case COMMU_PEER_STEP_READY_WAIT:
                        mTimer -= 1;
                        if (mTimer == 0 || HasConnectedPeer() == FALSE) {
                            PrintGuideText(
                                GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_SCREEN_GUIDE));
                            PrintStatusText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_LINK_FAILED));
                            mPeerStep = COMMU_PEER_STEP_READY_FAILED;
                            mTimer = 60;
                            mStateFgmHandle.Stop(0);
                            if (mWirelessRunning != 0) {
                                RequestWirelessEnd();
                            }
                        } else if (CountReadyPeers()) {
                            mFgmHandle.Play(SE_HEAL03);
                            PrintStatusText(
                                GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_LINK_ESTABLISHED));
                            mTimer = 30;
                            mPeerStep = COMMU_PEER_STEP_READY_PRESS_WAIT;
                        }
                        break;
                    case COMMU_PEER_STEP_READY_PRESS_WAIT:
                        if (HasReadyPeer()) {
                            if (mTimer != 0) {
                                mTimer -= 1;
                            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                                // With one ready peer that peer is taken; with several, the player picks from a list.
                                s32 readyPeerCount;
                                mFgmHandle.Play(SE_OPEN_A);
                                readyPeerCount = CountReadyPeers();
                                if (readyPeerCount == 1) {
                                    mPeerCount = 0;
                                    DisconnectOtherPeers(GetReadyPeerId(0));
                                    mStep = 8;
                                } else {
                                    mPeerCount = readyPeerCount;
                                    mStep = 9;
                                }
                                mMainScrollState = SCROLL_STATE_OUT;
                                mSubScrollState = SCROLL_STATE_OUT;
                            }
                        } else {
                            PrintGuideText(
                                GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_SCREEN_GUIDE));
                            PrintStatusText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_LINK_FAILED));
                            mPeerStep = COMMU_PEER_STEP_READY_FAILED;
                            mTimer = 60;
                            mStateFgmHandle.Stop(0);
                            if (mWirelessRunning != 0) {
                                RequestWirelessEnd();
                            }
                        }
                        break;
                    // Failed: the message stays a moment before a press leaves.
                    case COMMU_PEER_STEP_NONE_FOUND:
                    case COMMU_PEER_STEP_READY_FAILED:
                        if (mTimer != 0) {
                            mTimer -= 1;
                        } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                            mMainScrollState = SCROLL_STATE_OUT;
                            mSubScrollState = SCROLL_STATE_OUT;
                            mStep = 10;
                            mFgmHandle.Play(SE_CLOSE_B);
                        }
                        break;
                }
            }
            break;
        case 8: {
            vu16 fillValue = 0;
            MIi_CpuClear16(fillValue, mReceiveBuffer, 4);
            StartTransferReceive(mReceiveBuffer);
            mStep = 9;
            break;
        }
        case 9:
            if (mMainScrollState == 0) {
                if (mSubScrollState == 0) {
                    if (mPeerCount != 0) {
                        SetState(COMMU_STATE_PEER_LIST);
                    } else {
                        SetState(COMMU_STATE_PEER_CONFIRM);
                    }
                }
            }
            break;
        case 10:
            mStateFgmHandle.Stop(0);
            mStep = 11;
            break;
        case 11:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                if (mSubScrollState == 0) {
                    ReleaseStartButton();
                    SetObjParked(mWirelessOnIcon, TRUE);
                    ReturnToTopMenu();
                }
            }
            break;
    }
    return NULL;
}

// Runs the list of ready peers, from which the player picks one.
FactoryBase *ModeCommu::UpdatePeerListState(s32 touchX, s32 touchY) {
    s32 rowsStill = 1;
    s32 i;
    s32 j;
    s32 visibleCount;
    s32 firstRow;
    vu16 fillValue;
    u8 delayTimer;
    u16 *idText;
    WhitePaletteCursorObj *button;
    PlaceAntennaIcon();
    switch (mStep) {
        case 0:
            mListCount = CountReadyPeers();
            if (mListCount != 0) {
                PrintTitleText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_APPLICATION_NO_TITLE));
                PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_SELECT_APPLICATION_NO));
                QueueSubBgPalettes(2);
                PrintTitleAndBody(12, mListCount);
                mSubScrollState = SCROLL_STATE_IN;
                if (mListNames == NULL) {
                    mListNames = (u16 **) AllocBlock(mListCount * 4);
                }
                if (mPeerIds == NULL) {
                    mPeerIds = (u32 *) AllocBlock(mListCount * sizeof(u32));
                }
                // Show each peer by its ID written as text.
                for (i = 0; i < mListCount; i++) {
                    mPeerIds[i] = GetReadyPeerId(i);
                    idText = BuildPeerIdText(mPeerIds[i]);
                    for (j = 0;; j++) {
                        mPeerIdTexts[i][j] = idText[j];
                        if (mPeerIdTexts[i][j] == 0) {
                            break;
                        }
                    }
                    mListNames[i] = mPeerIdTexts[i];
                }
                SetupList(mListCount, mListNames);
                mTimer = 30;
                mStep = 1;
            } else {
                // Every peer has gone, so end the link and say so.
                if (mWirelessRunning != 0) {
                    RequestWirelessEnd();
                }
                LoadMainBg1("mainmenu/menu_rnet6.dat", 0x80, 0);
                mMainScrollState = SCROLL_STATE_IN;
                mTimer = 30;
                mStep = 18;
            }
            break;
        case 1:
            if (--mTimer == 0) {
                mStep = 4;
            }
            break;
        case 4:
            UpdateList(touchX, touchY, mListNames);
            if (mEntryIndex != -1) {
                mPeerCount = mScroll + mEntryIndex;
                DisconnectOtherPeers(mPeerIds[mPeerCount]);
                PressCursorObj(&mListButtons[(mScroll + mEntryIndex) % 5]->mCursorObj, 0, 2, 2, 0, 0);
                mStep = 5;
                mFgmHandle.Play(SE_ENTER_D);
            } else if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, rowsStill, 0, 0);
                mSubScrollState = rowsStill;
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            }
            break;
        case 5:
            fillValue = 0;
            MIi_CpuClear16(fillValue, mReceiveBuffer, 4);
            StartTransferReceive(mReceiveBuffer);
            mStep = 8;
            break;
        // After the press animation, slide the rows away.
        case 8:
            if (mListButtons[(mScroll + mEntryIndex) % 5]->mCursorObj.mPressTimer == 0) {
                visibleCount = 4;
                if (mListCount < 5) {
                    visibleCount = mListCount;
                }
                delayTimer = 0;
                for (i = 0; i < visibleCount; i++) {
                    j = GetObjX(&mListButtons[i]->mCursorObj);
                    StartCursorObjMove(&mListButtons[(mScroll + i) % 5]->mCursorObj, j, i * 28 + 156, delayTimer, 8);
                }
                SetCursorObjParked(&mListButtons[(mScroll + 4) % 5]->mCursorObj, 1);
                mScrollBar.SetParked(TRUE);
                mStep = 9;
            }
            break;
        case 9:
            i = 0;
            firstRow = mScroll;
            for (; i < 4; i++) {
                button = mListButtons[(firstRow + i) % 5];
                if (button->mCursorObj.mDelayed != 0 || button->mCursorObj.mMoving != 0) {
                    rowsStill = 0;
                }
            }
            if (rowsStill == 1) {
                if (mSubScrollState == 0) {
                    ReleaseListButtons();
                    if (mListNames != NULL) {
                        FreeBlock(mListNames);
                        mListNames = NULL;
                    }
                    if (mPeerIds != NULL) {
                        FreeBlock(mPeerIds);
                        mPeerIds = NULL;
                    }
                    PrintTitleText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_RANGER_NET));
                    SetState(COMMU_STATE_PEER_CONFIRM);
                }
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                if (mWirelessRunning != 0) {
                    RequestWirelessEnd();
                }
                visibleCount = 4;
                if (mListCount < 5) {
                    visibleCount = mListCount;
                }
                delayTimer = 0;
                for (i = 0; i < visibleCount; i++) {
                    j = GetObjX(&mListButtons[i]->mCursorObj);
                    StartCursorObjMove(&mListButtons[(mScroll + i) % 5]->mCursorObj, j, i * 28 + 156, delayTimer, 8);
                }
                SetCursorObjParked(&mListButtons[(mScroll + 4) % 5]->mCursorObj, 1);
                mScrollBar.SetParked(TRUE);
                mStep = 11;
            }
            break;
        case 11:
            firstRow = 0;
            for (i = 0; i < 4; i++) {
                if (mListButtons != NULL) {
                    button = mListButtons[(mScroll + i) % 5];
                    if (button != NULL) {
                        if (button->mCursorObj.mDelayed != 0 || button->mCursorObj.mMoving != FALSE) {
                            rowsStill = firstRow;
                        }
                    } else {
                        rowsStill = 1;
                    }
                }
            }
            if (rowsStill == 1) {
                if (mSubScrollState == 0) {
                    ReleaseListButtons();
                    if (mListNames != NULL) {
                        FreeBlock(mListNames);
                        mListNames = NULL;
                    }
                    if (mPeerIds != NULL) {
                        FreeBlock(mPeerIds);
                        mPeerIds = NULL;
                    }
                    PrintTitleText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_RANGER_NET));
                    ReturnToTopMenu();
                }
            }
            break;
        case 18:
            PrintStatusText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_LINK_BROKEN));
            mStep = 20;
            break;
        case 20:
            if (mMainScrollState == 0) {
                if (mTimer != 0) {
                    mTimer--;
                } else if (IsBackPressed(touchX, touchY)) {
                    PressCursorObj(&mBackButton->mCursorObj, 0, 2, rowsStill, 0, 0);
                    mFgmHandle.Play(SE_CLOSE_B);
                    mMainScrollState = rowsStill;
                    if (mSubScrollX != 0x100) {
                        mSubScrollState = rowsStill;
                    }
                    mStep = 11;
                } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                    mFgmHandle.Play(SE_CLOSE_B);
                    mMainScrollState = rowsStill;
                    if (mSubScrollX != 0x100) {
                        mSubScrollState = rowsStill;
                    }
                    mStep = 11;
                }
            }
            break;
    }
    return NULL;
}

static inline void SetPeerConfirmWindow1Planes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WININ & 0xffffc0ff) | (planes << 8);
    if (useEffect) {
        value |= 0x2000;
    }
    reg_G2_WININ = value;
}

static inline void SetPeerConfirmOutsidePlanes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WINOUT & ~0x3f) | planes;
    if (useEffect) {
        value |= 0x20;
    }
    reg_G2_WINOUT = value;
}

// Runs the screen that confirms the chosen peer before anything is sent.
FactoryBase *ModeCommu::UpdatePeerConfirmState(s32 touchX, s32 touchY) {
    s32 windowTop;
    PlaceConfirmButton(0x80, 0x6e);
    PlaceAntennaIcon();
    switch (mStep) {
        case 0:
            if (HasReadyPeer()) {
                if (IsTransferReceiveDone()) {
                    LoadMainBg1("mainmenu/menu_rnet7.dat", 0x80, 0);
                    mMainScrollState = SCROLL_STATE_IN;
                    PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TOUCH_TRANSFER));
                    QueueSubBgPalettes(2);
                    PrintTitleAndBody(13, 0);
                    mSubScrollState = SCROLL_STATE_IN;
                    reg_G2_WIN1H = 0x10f0;
                    reg_G2_WIN1V = 0x50c0;
                    SetPeerConfirmWindow1Planes(0x1d, TRUE);
                    SetPeerConfirmOutsidePlanes(0x1f, TRUE);
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    InitConfirmButton(TEXT_ID_COMMU_TRANSFER, 0x80, 0x6e - mMainScrollY, 3);
                    mTimer = 30;
                    mStep = 1;
                }
            } else {
                mStep = 18;
            }
            break;
        case 1:
            if (mTimer == 30) {
                PrintPeerInfoText(0);
            }
            // The text window follows the screen as it scrolls.
            windowTop = 0x50 - mMainScrollY;
            if (windowTop < 0) {
                windowTop = 0;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((windowTop << 8) & 0xff00) | 0xc0;
            if (--mTimer == 0) {
                mStep = 4;
            }
            break;
        // The peer can leave while the player is deciding.
        case 4:
            if (HasReadyPeer() == FALSE) {
                mMainScrollState = SCROLL_STATE_OUT;
                mStep = 18;
            } else if (IsBackPressed(touchX, touchY)) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mStep = 10;
                mFgmHandle.Play(SE_CLOSE_B);
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                if (IsPointInTouchArea(&mConfirmButton->mCursorObj, touchX, touchY)) {
                    PressCursorObj(&mConfirmButton->mCursorObj, 0, 2, 1, 0, 0);
                    mStep = 5;
                    mFgmHandle.Play(SE_OPEN_A);
                }
            }
            break;
        case 5:
            if (mConfirmButton->mCursorObj.mPressTimer == 0) {
                // Ask yes or no over a dimmed screen.
                mStep = 8;
                PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_SELECT_YES_TO_TRANSFER));
                reg_G2_WIN0H = 0x18e8;
                reg_G2_WIN0V = 0x548f;
                reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
                SetPeerConfirmOutsidePlanes(0x1f, TRUE);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, -8);
                OpenMenuIcons(&mPromptButtons, MENU_ICON_SET_RNET_YES_NO, 0x80, 0x7d, 30, 0);
                if (mPromptButtons.mIcons[0] != 0) {
                    SetMenuIconTarget(mPromptButtons.mIcons[0], 90, 0x7d);
                }
                if (mPromptButtons.mIcons[1] != 0) {
                    SetMenuIconTarget(mPromptButtons.mIcons[1], 160, 0x7d);
                }
                PrintYesNoText();
                mAnswer = PROMPT_ANSWER_NONE;
            }
            break;
        case 18:
            windowTop = 0x50 - mMainScrollY;
            if (windowTop < 0) {
                windowTop += 0x200;
            }
            if (windowTop > 192) {
                windowTop = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((windowTop << 8) & 0xff00) | 0xc0;
            if (mMainScrollState == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                ReleaseConfirmButton();
                LoadMainBg1("mainmenu/menu_rnet6.dat", 0x80, 0);
                mMainScrollState = SCROLL_STATE_IN;
                mTimer = 30;
                if (mWirelessRunning != 0) {
                    RequestWirelessEnd();
                }
                mStep = 19;
            }
            break;
        case 19:
            PrintStatusText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_LINK_BROKEN));
            mStep = 20;
            break;
        case 20:
            if (mMainScrollState == 0) {
                if (mTimer != 0) {
                    mTimer--;
                } else if (IsBackPressed(touchX, touchY)) {
                    PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                    mFgmHandle.Play(SE_CLOSE_B);
                    mMainScrollState = SCROLL_STATE_OUT;
                    if (mSubScrollX != 0x100) {
                        mSubScrollState = SCROLL_STATE_OUT;
                    }
                    mStep = 21;
                } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                    mFgmHandle.Play(SE_CLOSE_B);
                    mMainScrollState = SCROLL_STATE_OUT;
                    if (mSubScrollX != 0x100) {
                        mSubScrollState = SCROLL_STATE_OUT;
                    }
                    mStep = 21;
                }
            }
            break;
        case 8:
            if (mAnswer == PROMPT_ANSWER_NONE) {
                if (HasReadyPeer() == FALSE) {
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                    CloseMenuIcons(&mPromptButtons, 0, MENU_ICON_STATE_RETURN_RELEASE, MENU_ICON_STATE_RETURN_RELEASE,
                                   2, 10, 5);
                    mMainScrollState = SCROLL_STATE_OUT;
                    mStep = 18;
                } else {
                    UpdatePrompt();
                }
            } else if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                if (mAnswer == PROMPT_ANSWER_YES) {
                    mStep = 9;
                    mMainScrollState = SCROLL_STATE_OUT;
                    mSubScrollState = SCROLL_STATE_OUT;
                } else {
                    mStep = 10;
                }
            }
            break;
        case 9:
            windowTop = 0x50 - mMainScrollY;
            if (windowTop < 0) {
                windowTop += 0x200;
            }
            if (windowTop > 192) {
                windowTop = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((windowTop << 8) & 0xff00) | 0xc0;
            if (mMainScrollState == 0 && mSubScrollState == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                ReleaseConfirmButton();
                SetState(COMMU_STATE_PEER_SEND);
            }
            break;
        case 10:
            if (mBackButton->mCursorObj.mPressTimer == 0 && IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
                if (mWirelessRunning != 0) {
                    RequestWirelessEnd();
                }
                mMainScrollState = SCROLL_STATE_OUT;
                mSubScrollState = SCROLL_STATE_OUT;
                mStep = 11;
            }
            break;
        case 11:
        case 21:
            windowTop = 0x50 - mMainScrollY;
            if (windowTop < 0) {
                windowTop += 0x200;
            }
            if (windowTop > 192) {
                windowTop = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((windowTop << 8) & 0xff00) | 0xc0;
            if (mMainScrollState == 0 && mSubScrollState == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                ReleaseConfirmButton();
                ReturnToTopMenu();
            }
            break;
    }
    return NULL;
}

// Sends the player's name and ID to the peer, and saves the stamp once it is marked as sent.
FactoryBase *ModeCommu::UpdatePeerSendState(s32 touchX, s32 touchY) {
    vu16 zero;
    s32 i;
    u16 *name;
    PlayerRecord *record;
    GameData *savedData;
    u32 idNumber;
    PlaceDayCountObj();
    PlaceRnet9UpObj();
    PlaceAntennaIcon();
    switch (mStep) {
        case 0:
            // Set up both screens and dim everything outside the text window.
            mEggs.SetAllStates(COMMU_EGG_STATE_MOVE_IN);
            LoadMainBg1("mainmenu/menu_rnet5.dat", 0x80, 0);
            mMainScrollState = SCROLL_STATE_IN;
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_TRANSFERRING_EGG));
            LoadSubBg0And1(4);
            PrintPeerSendText(0);
            mSubScrollState = SCROLL_STATE_IN;
            InitRnet9UpObj();
            InitDayCountObj();
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            SetWindow0Planes(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mTimer = 30;
            mStep = 1;
            break;
        case 1:
            if (mMainScrollState == 0) {
                if (--mTimer == 0) {
                    // Build the packet: the name, and the random player ID written as decimal digits.
                    mStateFgmHandle.Play(SE_CON_SEARCH);
                    zero = 0;
                    MIi_CpuClear16(zero, mSendBuffer, 4);
                    idNumber = gGameData->mRandomPlayerId;
                    record = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]];
                    name = record->mName;
                    for (i = 0; name[i] != 0; i++) {
                        mSendBuffer->mName[i] = name[i];
                    }
                    for (i = 0; i < 8; i++) {
                        mSendBuffer->mIdText[7 - i] = idNumber % 10 + 48;
                        idNumber = idNumber / 10;
                    }
                    StartTransferSend(mSendBuffer, 4, 1);
                    mTimer = 0xe10;
                    mStep = 4;
                }
            }
            break;
        case 4:
            if (IsTransferSendDone()) {
                mStateFgmHandle.Stop(0);
                mEggs.SetAllStates(7);
                PrintBackButtonText(TEXT_ID_COMMU_BACK);
                SetStampSent(gGameData);
                mStep = 12;
            } else {
                // Give up after a minute or when the other side is gone.
                if (--mTimer == 0 || !HasReadyPeer()) {
                    if (mWirelessRunning != 0) {
                        RequestWirelessEnd();
                    }
                    mStateFgmHandle.Stop(0);
                    mStep = 18;
                    mMainScrollState = SCROLL_STATE_OUT;
                    mEggs.SetAllStates(COMMU_EGG_STATE_MOVE_OUT);
                }
            }
            break;
        // The first send finished and the stamp is marked as sent: start the save.
        case 12:
            mSaveCopy = new CommonData;
            BuildCommonData(gGameData, mSaveCopy);
            i = WriteSaveFile(gSaveFileMgr, mSaveCopy, sizeof(CommonData), SAVE_FILE_NUMBER_COMMON, 1);
            switch (i) {
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    if (mWirelessRunning != 0) {
                        RequestWirelessEnd();
                    }
                    SetSaveErrorState();
                    break;
                default:
                    mStep = 14;
                    break;
            }
            break;
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case SAVE_FILE_RESULT_OK:
                    // Once saved, a second send confirms it; the end of the save is written after that.
                    StartTransferSend(mSendBuffer, 4, 2);
                    mStep = 15;
                    mTimer = 0xe10;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    if (mWirelessRunning != 0) {
                        RequestWirelessEnd();
                    }
                    SetSaveErrorState();
                    break;
            }
            break;
        case 15:
            if (IsTransferSendDone()) {
                if (mWirelessRunning != 0) {
                    RequestWirelessEnd();
                }
                i = WriteSaveFileTail(gSaveFileMgr, mSaveCopy, SAVE_FILE_NUMBER_COMMON);
                switch (i) {
                    case SAVE_FILE_RESULT_FAILED:
                    case SAVE_FILE_RESULT_UNREADABLE:
                    case SAVE_FILE_RESULT_BAD_DATA:
                        mStateFgmHandle.Stop(0);
                        SetSaveErrorState();
                        break;
                    default:
                        if (mSaveCopy != NULL) {
                            delete mSaveCopy;
                            mSaveCopy = NULL;
                        }
                        mTimer = 30;
                        mStep = 10;
                        break;
                }
            } else {
                // No confirmation in time: load the common data back from the save.
                if (--mTimer == 0) {
                    mStateFgmHandle.Stop(0);
                    if (mWirelessRunning != 0) {
                        RequestWirelessEnd();
                    }
                    savedData = (GameData *) ::operator new(0x56e0);
                    if (ReadSaveFile(gSaveFileMgr, savedData, sizeof(CommonData), SAVE_FILE_NUMBER_COMMON) ==
                        SAVE_FILE_RESULT_OK) {
                        SetCommonData(gGameData, savedData);
                    }
                    ::operator delete(savedData);
                    mStep = 18;
                    mMainScrollState = SCROLL_STATE_OUT;
                }
            }
            break;
        case 18:
            if (mMainScrollState == 0) {
                ReleaseDayCountObj();
                LoadMainBg1("mainmenu/menu_rnet6.dat", 0x80, 0);
                mMainScrollState = SCROLL_STATE_IN;
                mTimer = 30;
                mStep = 19;
            }
            break;
        case 19:
            PrintStatusText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_EGG_TRANSFER_FAILED));
            PrintGuideText(gBlankText);
            mStep = 20;
            break;
        case 20:
            if (mMainScrollState == 0) {
                if (mTimer != 0) {
                    if (--mTimer == 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (IsBackPressed(touchX, touchY)) {
                        mFgmHandle.Play(SE_CLOSE_B);
                        PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                        mMainScrollState = SCROLL_STATE_OUT;
                        mSubScrollState = SCROLL_STATE_OUT;
                        mStep = 11;
                    } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                        mFgmHandle.Play(SE_CLOSE_B);
                        mMainScrollState = SCROLL_STATE_OUT;
                        mSubScrollState = SCROLL_STATE_OUT;
                        mStep = 11;
                    }
                }
            }
            break;
        case 10:
            if (mMainScrollState == 0) {
                // Done: show the closing text before a press is accepted.
                if (mTimer != 0) {
                    if (mTimer == 30) {
                        PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_EGG_TRANSFERRED));
                    }
                    if (--mTimer != 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (IsBackPressed(touchX, touchY)) {
                        mFgmHandle.Play(SE_CLOSE_B);
                        PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                        StartMainFadeToBlack(60);
                        StartSubFadeToBlack(60);
                        StopCurrentSoundSeq(60);
                        mStep = 21;
                    } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                        mFgmHandle.Play(SE_CLOSE_B);
                        StartMainFadeToBlack(60);
                        StartSubFadeToBlack(60);
                        StopCurrentSoundSeq(60);
                        mStep = 21;
                    }
                }
            }
            break;
        case 11:
            if (mBackButton->mCursorObj.mPressTimer == 0 && mMainScrollState == 0 && mSubScrollState == 0) {
                ReleaseDayCountObj();
                ReleaseRnet9UpObj();
                ReturnToTopMenu();
            }
            break;
        case 21:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                if (IsMainScreenFadeDone()) {
                    if (IsSubScreenFadeDone()) {
                        return gFactoryModeTitle;
                    }
                }
            }
            break;
    }
    return NULL;
}

// Runs password entry: type on the keys, check the text, then accept it or ask again.
FactoryBase *ModeCommu::UpdatePasswordEntryState(s32 touchX, s32 touchY) {
    BOOL done = FALSE;
    vu16 z;
    vu16 y;
    if (mPasswordKeys != NULL) {
        done = mPasswordKeys->Update(mPassword, mMainScrollY, mSubScrollX);
    }
    switch (mStep) {
        case 0:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 16, 16);
            LoadMainBg1("mainmenu/password.dat", 128, 0);
            mMainScrollState = SCROLL_STATE_IN;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            LoadSubBg0And1(5);
            mSubScrollState = SCROLL_STATE_IN;
            mTimer = 30;
            mStep = 1;
            mPasswordKeys = new CommuSetString(12);
            mPassword = (u16 *) AllocBlock(26);
            z = 0;
            MIi_CpuClear16(z, mPassword, 26);
            PrintPasswordText(mPassword);
            break;
        case 1:
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_PLEASE_ENTER_PASSWORD));
            PrintPasswordTitle();
            mStep = 2;
            break;
        case 2:
            if (mMainScrollState == 0) {
                if (--mTimer == 0) {
                    mStep = 4;
                    mPasswordKeys->mEnabled = 1;
                }
            }
            break;
        case 4:
            if (IsBackPressed(touchX, touchY)) {
                mPasswordKeys->mEnabled = 0;
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mMainScrollState = SCROLL_STATE_OUT;
                mSubScrollState = SCROLL_STATE_OUT;
                mStep = 11;
                mFgmHandle.Play(SE_CLOSE_B);
            } else {
                if (done != 0) {
                    // The text is checked against a stored digest, not the password itself.
                    mPasswordKeys->mEnabled = 0;
                    if (DoesTextMatchDigest(mPassword, 12)) {
                        PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_PASSWORD_CONFIRMED));
                        mStep = 6;
                        mTimer = 10;
                    } else {
                        PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_INCORRECT_PASSWORD));
                        mStep = 5;
                    }
                }
                if (mPasswordKeys->mTextChanged != 0) {
                    PrintPasswordText(mPassword);
                }
            }
            break;
        case 5:
            if (IsBackPressed(touchX, touchY)) {
                mPasswordKeys->mEnabled = 0;
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mMainScrollState = SCROLL_STATE_OUT;
                mSubScrollState = SCROLL_STATE_OUT;
                mStep = 11;
                mFgmHandle.Play(SE_CLOSE_B);
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
                y = 0;
                MIi_CpuClear16(y, mPassword, 26);
                mPasswordKeys->Reset();
                mPasswordKeys->mEnabled = 1;
                PrintPasswordText(mPassword);
                PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_PLEASE_ENTER_PASSWORD));
                mStep = 4;
            }
            break;
        case 6:
            if (--mTimer == 0) {
                mMainScrollState = SCROLL_STATE_OUT;
                mStep = 9;
            }
            break;
        case 9:
            if (mMainScrollState == 0 && mSubScrollState == 0) {
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                SetState(COMMU_STATE_PASSWORD_ACCEPT);
            }
            break;
        case 11:
            if (mBackButton->mCursorObj.mPressTimer == 0 && mSubScrollState == 0) {
                delete mPasswordKeys;
                mPasswordKeys = NULL;
                FreeBlock(mPassword);
                mCommuChars.SetAllStates(CHAR_STATE_ENTER);
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                SetState(COMMU_STATE_TOP_MENU);
            }
            break;
    }
    return NULL;
}

// Plays the scene for an accepted password, filling the gauge before the save.
FactoryBase *ModeCommu::UpdatePasswordAcceptState(s32 touchX, s32 touchY) {
    if (mPasswordKeys != NULL) {
        mPasswordKeys->Update(mPassword, mMainScrollY, mSubScrollX);
    }
    switch (mStep) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            SetWindow0Planes(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mMachines.Lower(FALSE);
            mCommuChars.SetAllStates(CHAR_STATE_BIRIBIRI);
            mTimer = 30;
            mStep = 1;
            break;
        case 1:
            if (mCommuChars.mCommuChars[0]->mMoving == 0 && mCommuChars.mCommuChars[1]->mMoving == 0) {
                if (--mTimer == 0) {
                    mMachines.SetMachineDesc(1);
                    PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_DATA));
                    mStateFgmHandle.Play(SE_CON_DOWNLOAD);
                    mTimer = 0;
                    mStep = 4;
                }
            }
            break;
        case 4:
            if (++mTimer >= 15) {
                if (++mGaugeLevel == 8) {
                    mStep = 9;
                } else {
                    mTimer = 0;
                    mMachines.mHyouji.SetDescAndLevel(0, mGaugeLevel);
                }
            }
            break;
        case 9:
            if (mMainScrollState == 0 && mSubScrollState == 0) {
                SetState(COMMU_STATE_PASSWORD_SAVE);
            }
            break;
    }
    return NULL;
}

// Records what the password earned and writes the save file.
FactoryBase *ModeCommu::UpdatePasswordSaveState(s32 touchX, s32 touchY) {
    s32 saveResult;
    if (mPasswordKeys != NULL) {
        mPasswordKeys->Update(mPassword, mMainScrollY, mSubScrollX);
    }
    switch (mStep) {
        case 0:
            mStateFgmHandle.Stop(0);
            mFgmHandle.Play(SE_CON_COMPLETE);
            mCommuChars.SetAllStates(CHAR_STATE_YATTA);
            mMachines.SetMachineDesc(0);
            mMachines.mHyouji.SetDescAndLevel(1, 0);
            PrintGuideText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_UNLOCKING_COMPLETE));
            SetStampStateByPassword(gGameData);
            mTimer = 120;
            mStep = 12;
            break;
        case 12:
            if (mTimer != 0) {
                mTimer--;
            } else {
                gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
                mMessageWindow = SetupMessageWindow(7);
                SetupMessageWindowBg(mMessageWindow, 2);
                StartMessageTextById(mMessageWindow, TEXT_ID_SYSTEM_SAVING_DATA);
                mStep = 13;
                mSaveEntryIndex = 0;
                mSaveRunning = 0;
            }
            break;
        case 13:
            if (mSaveRunning != 0) {
                saveResult = AdvanceSaveRequests(gSaveFileMgr);
                if (saveResult == SAVE_FILE_RESULT_OK) {
                    mSaveRunning = 0;
                }
            }
            if (mSaveRunning == 0) {
                mSaveCopy = new CommonData;
                BuildCommonData(gGameData, mSaveCopy);
                saveResult = WriteSaveFile(gSaveFileMgr, mSaveCopy, sizeof(CommonData), SAVE_FILE_NUMBER_COMMON, 0);
                mStep = 14;
            }
            switch (saveResult) {
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    SetSaveErrorState();
                    break;
            }
            break;
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case SAVE_FILE_RESULT_OK:
                    mMessageWindow->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow)) {
                        delete mMessageWindow;
                    }
                    if (mSaveCopy != NULL) {
                        delete mSaveCopy;
                        mSaveCopy = NULL;
                    }
                    LoadMainBg1(gMenuRnet1DatName, 0, 7);
                    gMessageTextMgr->mText1 = gRecoverEggText;
                    PrintMessageText(GetKindText(gMessageTextMgr, TEXT_KIND_COMMU, TEXT_ID_COMMU_EGG_MISSION_ASSIGNED));
                    ShowTextWindow(FALSE, 24, 49, 232, 134);
                    mStep = 10;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    SetSaveErrorState();
                    break;
            }
            break;
        case 10:
            gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
            mMessageWindow = SetupMessageWindow(7);
            SetupMessageWindowBg(mMessageWindow, 2);
            StartMessageTextById(mMessageWindow, TEXT_ID_SYSTEM_DATA_SAVED);
            mStep = 21;
            break;
        case 21:
            break;
    }
    UpdateMessageWindows(&mWindowMgr);
    return NULL;
}

void ModeCommu::SetState(u8 state) {
    mPrevState = mState;
    mState = state;
    mStep = 0;
    mEntryIndex = -1;
    mTimer = 0;
    mWeakLinkTimer = 0;
}

void ModeCommu::SetErrorState(u8 errorIndex) {
    SetState(COMMU_STATE_ERROR);
    mErrorIndex = errorIndex;
}

void ModeCommu::SetSaveErrorState() {
    if (mSaveCopy != NULL) {
        delete mSaveCopy;
        mSaveCopy = NULL;
    }
    StartMainFadeToBlack(60);
    StartSubFadeToBlack(60);
    StopCurrentSoundSeq(60);
    SetState(COMMU_STATE_SAVE_ERROR);
}

void ModeCommu::ReturnToTopMenu() {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    SetState(COMMU_STATE_TOP_MENU);
    RequestSeq(SOUND_SEQ_ID(GROUP_COLOSSEUM, SEQ_COLOSSEUM), 20);
    mCommuChars.SetAllStates(CHAR_STATE_ENTER);
}

void ModeCommu::HideTextWindow() {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff);
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
}

void ModeCommu::ShowTextWindow(BOOL showButtons, s32 left, s32 top, s32 right, s32 bottom) {
    reg_G2_WIN0H = ((left << 8) & 0xff00) | (right & 0xff);
    reg_G2_WIN0V = ((top << 8) & 0xff00) | (bottom & 0xff);
    reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
    u32 winOut = (reg_G2_WINOUT & ~0x3f) | 0x1d;
    winOut |= 0x20;
    reg_G2_WINOUT = winOut;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, -8);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (showButtons != 0) {
        OpenMenuIcons(&mPromptButtons, MENU_ICON_SET_YES_NO_LOW, 128, 104, 30, 0);
        mAnswer = PROMPT_ANSWER_NONE;
    }
}

BOOL ModeCommu::UpdatePrompt() {
    s32 pressedButton;
    if (IsAnyMenuIconOpen(&mPromptButtons) && (mAnswer == PROMPT_ANSWER_NONE)) {
        pressedButton = -1;
        if (GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) {
            pressedButton = GetTouchedMenuIcon(&mPromptButtons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        } else if (gMenuKeysEnabled == 1 && mPromptButtons.mOpenTimer == 0) {
            if (GetPressedKeys(&gInputMgr->mInput) & KEY_A) {
                if (FindMenuIcon(&mPromptButtons, MENU_ICON_KIND_YES) != -1) {
                    pressedButton = MENU_ICON_KIND_YES;
                } else {
                    pressedButton = MENU_ICON_KIND_RNET_YES;
                }
            } else if (GetPressedKeys(&gInputMgr->mInput) & KEY_B) {
                if (FindMenuIcon(&mPromptButtons, MENU_ICON_KIND_NO) != -1) {
                    pressedButton = MENU_ICON_KIND_NO;
                } else {
                    pressedButton = MENU_ICON_KIND_RNET_NO;
                }
            }
        }
        switch (pressedButton) {
            case MENU_ICON_KIND_YES:
            case MENU_ICON_KIND_RNET_YES:
                mFgmHandle.Play(SE_ENTER_A);
                CloseMenuIcons(&mPromptButtons, (u8) pressedButton, MENU_ICON_STATE_RETURN_RELEASE,
                               MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                mAnswer = PROMPT_ANSWER_YES;
                return TRUE;
            case MENU_ICON_KIND_NO:
            case MENU_ICON_KIND_RNET_NO:
                mFgmHandle.Play(SE_CLOSE_B);
                CloseMenuIcons(&mPromptButtons, (u8) pressedButton, MENU_ICON_STATE_RETURN_RELEASE,
                               MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
                mAnswer = PROMPT_ANSWER_NO;
                return TRUE;
        }
    }
    return FALSE;
}

void ModeCommu::SetupList(u32 count, u16 **names) {
    s32 i;
    s32 shown = 4;
    s32 z;
    s32 y;
    InitListButtons();
    if (count < 5) {
        shown = count;
        SetupScrollBar(&mScrollBar, 0, 0);
        mScrollBar.SetParked(TRUE);
    } else {
        SetupScrollBar(&mScrollBar, count - 4, 0);
    }
    z = 0;
    y = 0;
    for (i = 0; i < shown; i++) {
        PrintListButtonText(i, names[i]);
        SetCursorObjPosition(&mListButtons[i]->mCursorObj, 116, (s16) (i * 28 - 68));
        StartCursorObjMove(&mListButtons[i]->mCursorObj, 116, i * 28 + 44, z, 8);
        SetCursorObjParked(&mListButtons[i]->mCursorObj, y);
    }
    for (; i < 5; i++) {
        SetCursorObjPosition(&mListButtons[i]->mCursorObj, 116, -68);
        SetCursorObjParked(&mListButtons[i]->mCursorObj, 0);
    }
    mScroll = 0;
    mListMoving = 0;
}

// Scrolls a list of five buttons after the scroll bar, or notes which button is touched.
void ModeCommu::UpdateList(s32 touchX, s32 touchY, u16 **names) {
    s32 pos = 1;
    s32 i;
    s32 oldScroll;
    s32 buttonX;
    s32 edgeRow;
    s32 z;
    s32 y;
    UpdateScrollBar(&mScrollBar, touchX, touchY);
    if (mListMoving == 1) {
        for (i = 0; i < 5; i++) {
            if (mListButtons[i]->mCursorObj.mDelayed != 0 || mListButtons[i]->mCursorObj.mMoving != 0) {
                pos = 0;
            }
        }
        if (pos == 1) {
            mListMoving = 0;
        }
    }
    if (mListMoving != 0) {
        return;
    }
    pos = (u8) mScrollBar.mScroll;
    oldScroll = mScroll;
    // A jump of several rows redraws all five buttons; a single step reuses the one that leaves.
    if (pos != oldScroll) {
        edgeRow = (oldScroll + 4) % 5;
        if (oldScroll < (u32) pos) {
            if (pos - oldScroll > 1) {
                mScroll = pos - 1;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    PrintListButtonText((mScroll + i) % 5, names[mScroll + i]);
                    SetCursorObjParked(&mListButtons[(mScroll + i) % 5]->mCursorObj, z);
                    buttonX = GetObjX(&mListButtons[0]->mCursorObj);
                    SetCursorObjPosition(&mListButtons[(mScroll + i) % 5]->mCursorObj, buttonX, i * 28 + 44);
                    buttonX = GetObjX(&mListButtons[i]->mCursorObj);
                    StartCursorObjMove(&mListButtons[(mScroll + i) % 5]->mCursorObj, buttonX, (i - 1) * 28 + 44, y, 8);
                }
            } else {
                buttonX = GetObjX(&mListButtons[0]->mCursorObj);
                SetCursorObjPosition(&mListButtons[edgeRow]->mCursorObj, (s16) buttonX, 156);
                PrintListButtonText(edgeRow, names[mScroll + 4]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    buttonX = GetObjX(&mListButtons[i]->mCursorObj);
                    StartCursorObjMove(&mListButtons[(mScroll + i) % 5]->mCursorObj, buttonX, (i - 1) * 28 + 44, z, 8);
                    SetCursorObjParked(&mListButtons[(mScroll + i) % 5]->mCursorObj, y);
                }
            }
            mScroll++;
        } else {
            if (oldScroll - pos > 1) {
                mScroll = pos;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    PrintListButtonText((mScroll + i) % 5, names[mScroll + i]);
                    SetCursorObjParked(&mListButtons[(mScroll + i) % 5]->mCursorObj, z);
                    buttonX = GetObjX(&mListButtons[0]->mCursorObj);
                    SetCursorObjPosition(&mListButtons[(mScroll + i) % 5]->mCursorObj, buttonX, (i - 1) * 28 + 44);
                    buttonX = GetObjX(&mListButtons[i]->mCursorObj);
                    StartCursorObjMove(&mListButtons[(mScroll + i) % 5]->mCursorObj, buttonX, i * 28 + 44, y, 8);
                }
            } else {
                buttonX = GetObjX(&mListButtons[0]->mCursorObj);
                SetCursorObjPosition(&mListButtons[edgeRow]->mCursorObj, (s16) buttonX, 16);
                PrintListButtonText(edgeRow, names[mScroll - 1]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    buttonX = GetObjX(&mListButtons[i]->mCursorObj);
                    StartCursorObjMove(&mListButtons[(mScroll + i) % 5]->mCursorObj, buttonX, ((i + 1) % 5) * 28 + 44,
                                       z, 8);
                    SetCursorObjParked(&mListButtons[(mScroll + i) % 5]->mCursorObj, y);
                }
                mScroll--;
            }
        }
        mListMoving = 1;
        if (mScrollBar.mKnobGrabbed != 0) {
            mFgmHandle.Play(SE_TAPCANCEL);
        }
    } else {
        mEntryIndex = GetTouchedListButton(touchX, touchY);
    }
}

void ModeCommu::ShowCharacterObj(s32 deliveryIndex) {
    if (mCharacterObj == NULL) {
        mCharacterObj = new SubTextureObj();
    }
    if (mCharacterObj->mLoaded != 0) {
        ReleaseSubTextureObj(mCharacterObj);
    }
    if (deliveryIndex < 0 || deliveryIndex >= 7) {
        SetObjParked(mCharacterObj, TRUE);
        return;
    }
    LoadSubTextureObjEntry(
        mCharacterObj,
        gPlayerData->mCharacterTable[gGameData->mDeliveryMissions.mEntries[deliveryIndex].mClientCharacterIndex].mPath,
        gCommuStandObjDescName, 1);
    RewindObjAnim(mCharacterObj);
    SetObjParked(mCharacterObj, FALSE);
    SetObjPriority(mCharacterObj, 1);
}

void ModeCommu::PlaceCharacterObj() {
    if (mCharacterObj != NULL) {
        SetObjPosition(mCharacterObj, (0xcb - mSubScrollX) & 0x1ff, 0x4f);
    }
}

// stores the status of a beacon download event
void ModeCommu::SetBeaconStatus(s32 event) {
    switch (event) {
        case BEACON_EVENT_SEARCHING:
            mBeaconStatus = BEACON_STATUS_SEARCHING;
            break;
        case BEACON_EVENT_PARENT_FOUND:
            mBeaconStatus = BEACON_STATUS_FOUND;
            break;
        case BEACON_EVENT_COMPLETE:
            mBeaconStatus = BEACON_STATUS_RECEIVED;
            break;
        case BEACON_EVENT_STOPPED:
            if (mBeaconStatus == BEACON_STATUS_RECEIVED) {
                mBeaconStatus = BEACON_STATUS_DONE;
            } else {
                mBeaconStatus = BEACON_STATUS_ENDED;
            }
            break;
        case BEACON_EVENT_ERROR:
            mBeaconStatus = BEACON_STATUS_FAILED;
            break;
    }
}

inline SubTextureObj::SubTextureObj() : Obj(0x60) {
    mLoaded = 0;
    mFileBufferSize = 0x6400;
    mFileBuffer = AllocBlock(0x6400);
}

// today's day number counted from the stored date: 1 on that day or before it, at most 999
s32 ModeCommu::CountDaysSinceStoredDate() {
    s32 dayCount = 1;
    u32 year;
    s32 month;
    u32 day;
    s32 weekday;
    u32 today[4];
    s64 days;
    s64 todayDays;
    GetStampDate(gGameData, &year, &month, &day, &weekday);
    if (GetDate(today) == 0) {
        days = day;
        todayDays = today[2];
        if (year > today[0]) {
            return 1;
        }
        if (year != today[0]) {
            u32 stampLeapYearCount = year + 3 >> 2;
            u32 currentLeapYearCount = today[0] + 3 >> 2;
            days += stampLeapYearCount * 366 + (year - stampLeapYearCount) * 365;
            todayDays += currentLeapYearCount * 366 + (today[0] - currentLeapYearCount) * 365;
        }
        days += CountDaysInMonths(year, 1, month);
        todayDays += CountDaysInMonths(today[0], 1, today[1]);
        todayDays -= days;
        if (todayDays > 998) {
            dayCount = 999;
        } else if (todayDays > 0) {
            dayCount += todayDays;
        }
    }
    return dayCount;
}

s32 ModeCommu::CountDaysInMonths(s32 year, s32 month, s32 endMonth) {
    s32 days = 0;
    for (; month < endMonth; month++) {
        if (month == 2) {
            if (IsLeapYear(year)) {
                days += 29;
            } else {
                days += 28;
            }
        } else if (month == 4 || month == 6 || month == 9 || month == 11) {
            days += 30;
        } else {
            days += 31;
        }
    }
    return days;
}

BOOL ModeCommu::IsLeapYear(s32 year) {
    if ((year & 3) == 0) {
        if (year % 100 == 0) {
            if (year % 400 == 0) {
                return TRUE;
            }
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

// reads the digits from the first 0 in a string and gives the number less one
s32 ModeCommu::ParseDeliveryIndex(u8 *text) {
    char digits[16];
    s32 number;
    u32 i;
    strcpy(digits, strchr((char *) text, 48));
    i = number = 0;
    for (; i < 10; i++) {
        s32 digit = digits[i];
        if (digit < 48 || digit > 57) {
            break;
        }
        number = number * 10 + (digit - 48);
    }
    return number - 1;
}

// Copies the title text of the entry's first scenariolist mission into mDeliveryText.
void ModeCommu::CopyDeliveryText(DeliveryMissionFile *entry) {
    DataFile data;
    u8 *dataPtr = (u8 *) entry + entry->mDataOffset;
    u32 dataSize = entry->mDataSize;
    TextFile *textFile = (TextFile *) ((u8 *) entry + entry->mTextsOffset);
    s32 i;
    u16 *text;
    ClearDataFile(&data);
    LoadDataFileData(&data, dataPtr, dataSize);
    text = GetTextFileEntry(gMessageTextMgr, textFile,
                            ((DeliveryMission *) FindDataFileEntry(&data, "scenariolist"))->mTitleId);
    for (i = 0;; i++) {
        mDeliveryText[i] = text[i];
        if (mDeliveryText[i] == 0) {
            break;
        }
    }
}

// builds the player's ID text and sets up wireless with it and the player's name
void ModeCommu::SetupWireless() {
    u16 idText[10];
    u32 highGroup;
    u32 lowGroup;
    s32 i;
    s32 j;
    PlayerRecord *playerRecord = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]];
    u16 *name = playerRecord->mName;
    __clear(idText, sizeof(idText));
    SplitIntoFourDigitGroups(gGameData->mRandomPlayerId, &highGroup, &lowGroup);
    for (i = 3; i >= 0; i--) {
        idText[i] = highGroup % 10 + 48;
        highGroup = highGroup / 10;
    }
    idText[4] = 44;
    for (j = 3; j >= 0; j--) {
        idText[j + 5] = lowGroup % 10 + 48;
        lowGroup = lowGroup / 10;
    }
    WirelessGameParameter parameter = gWirelessGameParameter;
    parameter.mSecondWords = idText;
    parameter.mFirstWords = name;
    InitWireless(&parameter, (u32) mWirelessWork);
}

void ModeCommu::RequestSeq(s32 seqId, s32 fadeFrames) {
    if (mSeqId != seqId) {
        mNextSeqId = seqId;
        mSeqFadeFrameCount = fadeFrames;
    }
}
