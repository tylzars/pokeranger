#include "main/code_02063c04.h"
#include "main/code_020aee8c.h"
#include "main/code_02001afc.h"
#include "main/code_02002274.h"
#include "main/code_02006e80.h"
#include "main/code_02006f38.h"
#include "main/code_02006fb8.h"
#include "main/code_02007010.h"
#include "main/code_020021e8.h"
#include "main/code_020070c8.h"
#include "main/code_020621c0.h"
#include "main/code_020621d8.h"
#include "main/code_02064420.h"
#include "main/code_02064494.h"
#include "main/code_02064648.h"
#include "main/code_0206fd84.h"
#include "main/code_020ad118.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "types.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b62ac.h"
#include "main/code_02007574.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "main/code_01ff8000.h"
#include "code_020cbe2c.h"
#include "registers.h"
#include "main/code_020b44a0.h"
#include "main/code_020b494c.h"

static char gIconCapcountDatName[] = "menu/icon_capcount.dat";
static char gStandDescPrefix[] = "stand";

#pragma thumb on

#define TELOP_COUNT 39
// Full alpha, 30 in fx12
#define TELOP_ALPHA_MAX 0x1e000
static const TelopRow gTelopTable[TELOP_COUNT] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0},
    {gIconCapcountDatName, gStandDescPrefix, 0, 138, 2, -1, 60, 1, 0, 0, {0}, 2},
    {gIconCapcountDatName, gStandDescPrefix, 0, 138, 1, -1, 60, 1, 0, 0, {0}, 3},
    {gIconCapcountDatName, gStandDescPrefix, 0, 138, 0, -1, 60, 1, 0, 0, {0}, 4},
    {gIconCapcountDatName, gStandDescPrefix, 0, 139, 3, -1, 60, 1, 0, 0, {0}, 0},
    {gIconCapcountDatName, gStandDescPrefix, 0, 137, 4, -1, 120, 1, 0, 0, {0}, 0},
    {"telop/mission_clear.dat", gStandDescPrefix, 0, 0, 0, -1, 180, 1, 40, 0, {0}, 0},
    {"telop/classup.dat", gStandDescPrefix, 0, 0, 0, -1, 30, 0, 40, 20, {0}, 0},
    {"menu/icon_round.dat", gStandDescPrefix, 0, 0, 0, 1, 30, 1, 0, 0, {0}, 9},
    {gIconCapcountDatName, gStandDescPrefix, 0, 139, 3, -1, 30, 1, 0, 0, {0}, 0},
    {gIconCapcountDatName, gStandDescPrefix, 0, 137, 4, -1, 60, 1, 0, 0, {0}, 11},
    {"menu/icon_fail.dat", gStandDescPrefix, 0, 28, 0, -1, 60, 1, 0, 0, {0}, 0},
    {"menu/icon_pass.dat", gStandDescPrefix, 0, 16, 0, -1, 60, 1, 0, 0, {0}, 0},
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

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapExp::~HeapExp() {}

inline Billboard::Billboard() {
    ConstructTextureVram(&mUnk_3c);
    InitPaletteBlend(&mUnk_8c);
    InitAnimPlayer(&mAnim);
    InitBillboard(this);
}

inline Billboard::~Billboard() {
    DestructTextureVram(&mUnk_8c);
    DestructTextureVram(&mUnk_3c);
}

static inline BOOL IsTelopFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

u8 *GetDataFileRefEntryByIndex(CachedDataFileRef *ref, u32 index) {
    CachedDataFile *file = ref->mFile;
    GetDataFileCache();
    if (file != NULL) {
        return GetDataEntryByIndex(file, index);
    }
    return NULL;
}

Telop::Telop(s32 rowId)
    : mDataFile(NULL), mFileData(NULL), mScale(0x1000), mAlpha(0), mOffsetYPerFrame(0), mOffsetY(0), mTimer(0),
      mVariant(0), mSecondBillboardVisible(FALSE), mId(0), mFgmHandle() {
    Vec4 bounds = {0xc000, -0xc000, -0x10000, 0x10000};
    Vec3 cameraPosition;
    Vec3 lookAt;
    Vec3 billboardPosition;
    Vec3 secondPosition;
    Vec3 lookAtCopy;
    SetVec(&cameraPosition, 0, 0, 0x1000);
    SetVec(&lookAt, 0, 0, 0);
    bounds.x += 0x7d0;
    bounds.y += 0x7d0;
    lookAt.y += 0x7d0;
    cameraPosition.y += 0x7d0;
    mCamera.mUnk_40 = 2;
    mCamera.mUnk_30 = bounds.x;
    mCamera.mUnk_34 = bounds.y;
    mCamera.mUnk_38 = bounds.z;
    mCamera.mUnk_3c = bounds.wComponent;
    SetCameraPosition(&mCamera, &cameraPosition);
    lookAtCopy.x = lookAt.x;
    lookAtCopy.y = lookAt.y;
    lookAtCopy.z = lookAt.z;
    CopyVec(&mCamera.mUnk_10, &lookAtCopy);
    SetVec(&billboardPosition, 0, 0, 0x800);
    SetBillboardPosition(&mBillboard, &billboardPosition);
    SetVec(&secondPosition, 0, 0, 0x800);
    SetBillboardPosition(&mSecondBillboard, &secondPosition);
    GetBillboardTexture(&mBillboard)->mFlags |= 0x20;
    GetBillboardTexture(&mSecondBillboard)->mFlags |= TEXTURE_VRAM_LARGE_PALETTE;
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
    ReleaseTextureVram(GetBillboardTexture(&mBillboard));
    ReleaseTextureVram(GetBillboardTexture(&mSecondBillboard));
}

BOOL Telop::IsDone() {
    if (mId == 0 || mDone != 0) {
        return TRUE;
    }
    return FALSE;
}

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
            SetBillboardPosition(&mBillboard, &position);
            SetBillboardPosition(&mSecondBillboard, &position);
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
            mBillboard.mUnk_70.x = scale;
            mBillboard.mUnk_70.y = scale;
            mBillboard.mUnk_70.z = 0x1000;
            s32 secondScale = mScale << 4;
            mSecondBillboard.mUnk_70.x = secondScale;
            mSecondBillboard.mUnk_70.y = secondScale;
            mSecondBillboard.mUnk_70.z = 0x1000;
            if (mFullyShown == 0 && mAlpha == TELOP_ALPHA_MAX && mScale == 0x1000) {
                if (gTelopTable[mId].mShownFgmId != 0) {
                    mFgmHandle.func_v2(gTelopTable[mId].mShownFgmId);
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
            mCamera.func_v0();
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
    Unk02007048B *objDesc;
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
        if (mId == 0 || func_020d580c(gTelopTable[mId].mPath, gTelopTable[rowId].mPath) != 0) {
            ReleaseData();
            InitAndOpenFile(&file, gTelopTable[rowId].mPath);
            mFileDataSize = GetFileDataSize(&file);
            {
                HeapSettingsScope g;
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
            if (IsTelopFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        }
        func_020d59ac(descName, gTelopTable[rowId].mDescPrefix);
        func_020d5918(descName, "ObjDesc");
        objDesc = (Unk02007048B *) FindDataFileEntry(mDataFile, descName);
        SetBillboardDataAndRestart(&mBillboard, objDesc);
        SetVec(&position, 0, gTelopTable[rowId].mPositionY << 9, 0x800);
        mPosition.x = position.x;
        mPosition.y = position.y;
        mPosition.z = position.z;
        mPosition.y += 0x100;
        SetBillboardPosition(&mBillboard, &mPosition);
        SetAnim(&mBillboard.mAnim, mBillboard.mUnk_30, gTelopTable[rowId].mUnk_10);
        AdvanceBillboardAnim(&mBillboard);
        s32 secondIndex = gTelopTable[rowId].mUnk_11;
        if (secondIndex != -1) {
            SetBillboardDataAndRestart(&mSecondBillboard, objDesc);
            SetBillboardPosition(&mSecondBillboard, &mPosition);
            SetAnim(&mSecondBillboard.mAnim, mSecondBillboard.mUnk_30, variant + secondIndex);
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
            mFgmHandle.func_v2(gTelopTable[rowId].mStartFgmId);
        }
    } else {
        Start(0);
    }
}

void Telop::Start(s32 rowId) {
    StartEx(rowId, 0);
}

#pragma thumb off
