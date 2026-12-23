#include "Sprite/billboard_and_telop.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Sprite/anim_player_construct.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Sprite/billboard_init.h"
#include "Sprite/billboard_get_texture.h"
#include "Sprite/billboard_position_colors.h"
#include "Sprite/anim_player_set.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Memory/heap_setting_exchange.h"
#include "Menu/hp_gauge.h"
#include "File/data_file_cache.h"
#include "File/data_file_cache_instance.h"
#include "File/data_file_cache_class.h"
#include "Menu/menu_screens.h"
#include "Math/vector_arithmetic.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/file_init_and_open.h"
#include "types.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Graphics/texture_vram.h"
#include "Graphics/palette_blend_construct.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/string_copy.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "file_open_read_and_seek.h"
#include "registers.h"
#include "File/compressible_file.h"
#include "Camera/camera.h"
#include "Sound/sound_mgr.h"

static char gIconCapcountDatName[] = "menu/icon_capcount.dat";
static char gStandDescPrefix[] = "stand";

#pragma thumb on

#define TELOP_COUNT 39
// Full alpha, 30 in fx12
#define TELOP_ALPHA_MAX 0x1e000
static const TelopRow gTelopTable[TELOP_COUNT] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0},
    {gIconCapcountDatName, gStandDescPrefix, 0, SE_ARN_COUNT, 2, -1, 60, 1, 0, 0, {0}, 2},
    {gIconCapcountDatName, gStandDescPrefix, 0, SE_ARN_COUNT, 1, -1, 60, 1, 0, 0, {0}, 3},
    {gIconCapcountDatName, gStandDescPrefix, 0, SE_ARN_COUNT, 0, -1, 60, 1, 0, 0, {0}, 4},
    {gIconCapcountDatName, gStandDescPrefix, 0, SE_ARN_START, 3, -1, 60, 1, 0, 0, {0}, 0},
    {gIconCapcountDatName, gStandDescPrefix, 0, SE_ARN_TIMEUP, 4, -1, 120, 1, 0, 0, {0}, 0},
    {"telop/mission_clear.dat", gStandDescPrefix, 0, 0, 0, -1, 180, 1, 40, 0, {0}, 0},
    {"telop/classup.dat", gStandDescPrefix, 0, 0, 0, -1, 30, 0, 40, 20, {0}, 0},
    {"menu/icon_round.dat", gStandDescPrefix, 0, 0, 0, 1, 30, 1, 0, 0, {0}, 9},
    {gIconCapcountDatName, gStandDescPrefix, 0, SE_ARN_START, 3, -1, 30, 1, 0, 0, {0}, 0},
    {gIconCapcountDatName, gStandDescPrefix, 0, SE_ARN_TIMEUP, 4, -1, 60, 1, 0, 0, {0}, 11},
    {"menu/icon_fail.dat", gStandDescPrefix, 0, SE_COUNTDOWN_C, 0, -1, 60, 1, 0, 0, {0}, 0},
    {"menu/icon_pass.dat", gStandDescPrefix, 0, SE_DRUMROLL_ACCENT, 0, -1, 60, 1, 0, 0, {0}, 0},
    {"menu/icon_levelup.dat", gStandDescPrefix, 0, 0, 0, -1, 60, 1, 16, 0, {0}, 0},
    {"menu/icon_levelmax.dat", gStandDescPrefix, 0, 0, 0, -1, 60, 1, 16, 0, {0}, 0},
    {"telop/title10.dat", gStandDescPrefix, 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m00.dat", "m00", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m01.dat", "m01", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m02.dat", "m02", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m03.dat", "m03", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m04.dat", "m04", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m05.dat", "m05", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m06.dat", "m06", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m07.dat", "m07", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m08.dat", "m08", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m09.dat", "m09", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m10.dat", "m10", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_m11.dat", "m11", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_ex1.dat", "ex1", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_ex2.dat", "ex2", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_ex3.dat", "ex3", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp01.dat", "sp01", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp02.dat", "sp02", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp03.dat", "sp03", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp04.dat", "sp04", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp05.dat", "sp05", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp06.dat", "sp06", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp07.dat", "sp07", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
    {"telop/title_sp08.dat", "sp08", 0, 0, 0, -1, 180, 1, 0, 0, {0}, 0},
};

inline Billboard::Billboard() {
    InitBillboard(this);
}

inline Billboard::~Billboard() {}

u8 *GetDataFileRefEntryByIndex(CachedDataFileRef *ref, u32 index) {
    CachedDataFile *file = ref->mFile;
    GetDataFileCache();
    if (file != NULL) {
        return GetDataEntryByIndex(file, index);
    }
    return NULL;
}

// Sets up a telop with a flat camera of its own and two pictures, then starts the asked row.
Telop::Telop(s32 rowId)
    : mDataFile(NULL), mFileData(NULL), mScale(0x1000), mAlpha(0), mOffsetYPerFrame(0), mOffsetY(0), mTimer(0),
      mVariant(0), mSecondBillboardVisible(FALSE), mId(0), mFgmHandle() {
    Vec4 bounds = {0xc000, -0xc000, -0x10000, 0x10000};
    Vec3 cameraPosition;
    Vec3 lookAt;
    Vec3 billboardPosition;
    Vec3 secondPosition;
    SetVec(&cameraPosition, 0, 0, 0x1000);
    SetVec(&lookAt, 0, 0, 0);
    bounds.x += 0x7d0;
    bounds.y += 0x7d0;
    lookAt.y += 0x7d0;
    cameraPosition.y += 0x7d0;
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = bounds.x;
    mCamera.mBottom = bounds.y;
    mCamera.mFovSinOrLeft = bounds.z;
    mCamera.mFovCosOrRight = bounds.wComponent;
    SetCameraPosition(&mCamera, &cameraPosition);
    CopyPosition(&mCamera.mLookAt, &lookAt);
    SetVec(&billboardPosition, 0, 0, 0x800);
    SetBillboardPosition(mBillboard, billboardPosition);
    SetVec(&secondPosition, 0, 0, 0x800);
    SetBillboardPosition(mSecondBillboard, secondPosition);
    GetBillboardTexture(mBillboard)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
    GetBillboardTexture(mSecondBillboard)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
    Start(rowId);
}

Telop::~Telop() {
    ReleaseData();
}

void Telop::ReleaseData() {
    if (mFileData != NULL) {
        FreeBlock(mFileData);
        mFileData = NULL;
    }
    if (mDataFile != NULL) {
        if (mDataFile != NULL) {
            ::operator delete(mDataFile);
        }
        mDataFile = NULL;
    }
}

void Telop::ReleaseVram() {
    ReleaseTextureVram(GetBillboardTexture(mBillboard));
    ReleaseTextureVram(GetBillboardTexture(mSecondBillboard));
}

BOOL Telop::IsDone() {
    if (mId == 0 || mDone != 0) {
        return TRUE;
    }
    return FALSE;
}

// Runs each frame: times the caption, then goes on or ends; fades it in, shrinking some, and plays its sound.
void Telop::Update() {
    if (mId != 0) {
        AdvanceBillboardAnim(&mBillboard);
        AdvanceBillboardAnim(&mSecondBillboard);
        if (mDone == 0) {
            if (mTimer != 0) {
                mTimer = mTimer - 1;
            } else if (gTelopTable[mId].mNextId != 0) {
                StartEx(gTelopTable[mId].mNextId, mVariant);
            } else {
                mDone = TRUE;
            }
            if (mOffsetYPerFrame != 0) {
                mOffsetY += mOffsetYPerFrame;
            }
            Vec3 position = mPosition;
            position.y = position.y + mOffsetY;
            SetBillboardPosition(mBillboard, position);
            SetBillboardPosition(mSecondBillboard, position);
            if (mAlpha < TELOP_ALPHA_MAX) {
                mAlpha = mAlpha + 0x1e00;
            }
            if (mAlpha > TELOP_ALPHA_MAX) {
                mAlpha = TELOP_ALPHA_MAX;
            }
            if (gTelopTable[mId].mShrinksIn != 0) {
                if (mScale > 0x1000) {
                    mScale = mScale - 0x100;
                }
                if (mScale < 0x1000) {
                    mScale = 0x1000;
                }
            }
            s32 scale = mScale << 4;
            mBillboard.mScale.x = scale;
            mBillboard.mScale.y = scale;
            mBillboard.mScale.z = 0x1000;
            s32 secondScale = mScale << 4;
            mSecondBillboard.mScale.x = secondScale;
            mSecondBillboard.mScale.y = secondScale;
            mSecondBillboard.mScale.z = 0x1000;
            if (mFullyShown == 0 && mAlpha == TELOP_ALPHA_MAX && mScale == 0x1000) {
                if (gTelopTable[mId].mShownFgmId != 0) {
                    mFgmHandle.Play(gTelopTable[mId].mShownFgmId);
                }
                mFullyShown = TRUE;
            }
        }
    }
}

void Telop::Draw() {
    if (mId != 0) {
        s32 alpha = mAlpha >> 12;
        if (alpha != 0) {
            mCamera.SetupView();
            reg_G3_POLYGON_ATTR = (alpha << 16) | 0x030000c0;
            reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
            mBillboard.Draw();
            if (mSecondBillboardVisible != 0) {
                mSecondBillboard.Draw();
            }
        }
    }
}

// Row 0 clears the telop
void Telop::StartEx(s32 rowId, s32 variant) {
    CompressibleFile file;
    ObjDescEntry *objDesc;
    char descName[0x20];
    Vec3 position;
    if (rowId == 0) {
        mAlpha = 0;
        mId = rowId;
        mVariant = 0;
        mTimer = 0;
        mOffsetYPerFrame = 0;
        mOffsetY = 0;
        mSecondBillboardVisible = FALSE;
        mDone = TRUE;
        mFullyShown = FALSE;
        ReleaseData();
        ReleaseVram();
    } else if (rowId < TELOP_COUNT) {
        if (mId == 0 || strcmp(gTelopTable[mId].mPath, gTelopTable[rowId].mPath) != 0) {
            ReleaseData();
            InitAndOpenFile(&file, gTelopTable[rowId].mPath);
            mFileDataSize = GetFileDataSize(&file);
            {
                HeapSettingsScope heapScope;
                mFileData = AllocBlock(mFileDataSize);
                ReadFileData(&file, mFileData, 0);
                DC_FlushRange(mFileData, mFileDataSize);
                DataFile *dataFile = (DataFile *) ::operator new(0x3c);
                if (dataFile != NULL) {
                    void *data;
                    u32 size;
                    size = mFileDataSize;
                    data = mFileData;
                    ClearDataFile(dataFile);
                    LoadDataFileData(dataFile, data, size);
                }
                mDataFile = dataFile;
            }
            ReleaseVram();
            if (IsFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        }
        strcpy(descName, gTelopTable[rowId].mDescPrefix);
        strcat(descName, "ObjDesc");
        objDesc = (ObjDescEntry *) FindDataFileEntry(mDataFile, descName);
        SetBillboardDataAndRestart(mBillboard, objDesc);
        SetVec(&position, 0, gTelopTable[rowId].mPositionY << 9, 0x800);
        mPosition.x = position.x;
        mPosition.y = position.y;
        mPosition.z = position.z;
        mPosition.y += 0x100;
        SetBillboardPosition(mBillboard, mPosition);
        SetAnim(&mBillboard.mAnim, mBillboard.mData, gTelopTable[rowId].mAnimId);
        AdvanceBillboardAnim(&mBillboard);
        s32 secondIndex = gTelopTable[rowId].mSecondAnimId;
        if (secondIndex != -1) {
            SetBillboardDataAndRestart(mSecondBillboard, objDesc);
            SetBillboardPosition(mSecondBillboard, mPosition);
            SetAnim(&mSecondBillboard.mAnim, mSecondBillboard.mData, variant + secondIndex);
            AdvanceBillboardAnim(&mSecondBillboard);
            mSecondBillboardVisible = TRUE;
        } else {
            mSecondBillboardVisible = FALSE;
        }
        mAlpha = 0;
        if (gTelopTable[rowId].mShrinksIn != 0) {
            mScale = 0x2000;
        } else {
            mScale = 0x1000;
        }
        mId = rowId;
        mVariant = variant;
        mTimer = gTelopTable[rowId].mShowFrameCount;
        mOffsetYPerFrame = (gTelopTable[rowId].mRiseHeight << 9) / mTimer;
        mOffsetY = 0;
        mDone = FALSE;
        mFullyShown = FALSE;
        if (gTelopTable[rowId].mStartFgmId != 0) {
            mFgmHandle.Play(gTelopTable[rowId].mStartFgmId);
        }
    } else {
        Start(0);
    }
}

void Telop::Start(s32 rowId) {
    StartEx(rowId, 0);
}

#pragma thumb off
