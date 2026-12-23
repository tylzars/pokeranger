#include "main/code_02028da8.h"
#include "main/code_02001afc.h"
#include "main/code_02003260.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e80.h"
#include "main/code_02007010.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_020070c8.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020b2bd4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_01ff8000.h"
#include "registers.h"
#include "main/code_0200a0d8.h"
#include "main/code_020b44a0.h"
#include "main/code_02047210.h"

#pragma thumb on

static inline s32 IsTimeBonusFileOpen(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void BillboardRef::AllocRefBillboard() {
    if (mBillboard == NULL) {
        mBillboard = AllocBillboard(gBillboardPool);
    }
}

void BillboardRef::FreeRefBillboard() {
    if (mBillboard != NULL) {
        FreeBillboard(gBillboardPool, mBillboard);
        mBillboard = NULL;
    }
}

void BillboardRef::DrawRefBillboard() {
    if (mBillboard != NULL) {
        reg_G3_POLYGON_ATTR = 0x151e00c0;
        mBillboard->Draw();
    }
}

void BillboardRef::SetRefPosition(Vec3 *pos) {
    if (mBillboard != NULL) {
        SetBillboardPosition(mBillboard, pos);
    }
}

void BillboardRef::SetRefData(Unk02007048B *data) {
    if (mBillboard != NULL) {
        SetBillboardDataAndRestart(mBillboard, data);
    }
}

void BillboardRef::func_020291e0(s32 animIndex) {
    if (mBillboard != NULL) {
        SetAnim(&mBillboard->mUnk_2a0, (u32) mBillboard->mUnk_30, animIndex);
    }
}

s32 BillboardRef::func_020291c0() {
    if (mBillboard != NULL) {
        return IsAnimEnding(&mBillboard->mUnk_2a0, mBillboard->mUnk_30);
    }
    return TRUE;
}

void BillboardRef::SetRefAngle(s16 angle) {
    if (mBillboard != NULL) {
        mBillboard->mUnk_80 = angle;
    }
}

void BillboardRef::SetRefScale(s32 scaleX, s32 scaleY, s32 scaleZ) {
    Billboard *billboard = mBillboard;
    if (billboard != NULL) {
        billboard->mUnk_70.x = scaleX;
        billboard->mUnk_70.y = scaleY;
        billboard->mUnk_70.z = scaleZ;
    }
}

BillboardRef::BillboardRef() {
    mBillboard = NULL;
}

TimeBonusNumber::TimeBonusNumber() {
    mPresent = FALSE;
}

TimeBonusNumber::~TimeBonusNumber() {}

BillboardRef::~BillboardRef() {
    FreeRefBillboard();
}

void TimeBonusNumber::AdvanceTimeBonusNumber() {
    if (mPresent != 0) {
        if (mBounceCount < 3) {
            mVelocityY -= 0x100;
            mPos.x += mVelocityX;
            mPos.y += mVelocityY;
            mPos.z += mVelocityZ;
            if (mPos.y <= 0) {
                mPos.y = 1;
                mVelocityY = -(mVelocityY >> 1);
                mBounceCount++;
            }
        }
        if (mShownFrames < 300) {
            Vec3 billboardPos = mPos;
            s32 i;
            if (mValue > 9) {
                billboardPos.x += 0x1000;
            }
            for (i = 0; i < 3; i++) {
                mBillboards[i].SetRefPosition(&billboardPos);
                if (mBillboards[i].mBillboard != NULL) {
                    AdvanceBillboardAnim(mBillboards[i].mBillboard);
                }
                if (i != 1 || mValue >= 10) {
                    billboardPos.x -= 0x2000;
                }
            }
            mShownFrames++;
        } else {
            FreeTimeBonusBillboards();
        }
    }
}

void TimeBonusNumber::DrawTimeBonusNumber() {
    if (mPresent != 0) {
        mBillboards[2].DrawRefBillboard();
        if (mValue > 9) {
            mBillboards[1].DrawRefBillboard();
        }
        mBillboards[0].DrawRefBillboard();
    }
}

void TimeBonusNumber::SetTimeBonusData(Unk02007048B *data) {
    s32 i;
    mData = data;
    for (i = 0; i < 3; i++) {
        mBillboards[i].SetRefData(mData);
    }
}

void TimeBonusNumber::StartTimeBonusNumber(Vec3 *pos, s32 value) {
    s32 i;
    RandomState *random = &data_020f44bc->mUnk_04;
    if (value > 99) {
        value = 99;
    }
    mShownFrames = 0;
    mBounceCount = 0;
    mValue = value;
    mPos.x = pos->x;
    mPos.y = pos->y;
    mPos.z = pos->z;
    mVelocityX = RandomBelow(random, 0);
    mVelocityY = RandomBelow(random, 0) + 0x1000;
    mVelocityZ = RandomBelow(random, 0);
    mBillboards[0].func_020291e0(value % 10);
    mBillboards[1].func_020291e0(value / 10);
    mBillboards[2].func_020291e0(12);
    Vec3 billboardPos = mPos;
    if (mValue > 9) {
        billboardPos.x += 0x1000;
    }
    for (i = 0; i < 3; i++) {
        if (mBillboards[i].func_020291c0() == FALSE && mBillboards[i].mBillboard != NULL) {
            AdvanceBillboardAnim(mBillboards[i].mBillboard);
        }
        mBillboards[i].SetRefAngle(-0x8000);
        mBillboards[i].SetRefScale(-0x10000, -0x10000, -0x10000);
        mBillboards[i].SetRefPosition(&billboardPos);
        if (i != 1 || mValue >= 10) {
            billboardPos.x -= 0x2000;
        }
    }
    mPresent = TRUE;
}

void TimeBonusNumber::AllocTimeBonusBillboards() {
    s32 i;
    for (i = 0; i < 3; i++) {
        mBillboards[i].AllocRefBillboard();
    }
}

void TimeBonusNumber::FreeTimeBonusBillboards() {
    s32 i;
    for (i = 0; i < 3; i++) {
        mBillboards[i].FreeRefBillboard();
    }
    mPresent = FALSE;
}

TimeBonusMgr::TimeBonusMgr() {
    DataFile dataFile;
    CompressibleFile file;
    mNextIndex = 0;
    InitFile(&file);
    if (OpenCompressibleFile(&file, "timebonus.dat")) {
        mFile = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
        ReadFileData(&file, mFile, 0);
        DC_FlushRange(mFile, GetFileDataSize(&file));
        u32 size = GetFileDataSize(&file);
        void *block = mFile;
        ClearDataFile(&dataFile);
        LoadDataFileData(&dataFile, block, size);
        mData = (Unk02007048B *) GetDataFileEntry(&dataFile, 0);
    }
    if (IsTimeBonusFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

TimeBonusMgr::~TimeBonusMgr() {
    FreeBlock(mFile);
}

void TimeBonusMgr::SpawnTimeBonus(Vec3 *pos, s32 value) {
    mNumbers[mNextIndex].AllocTimeBonusBillboards();
    mNumbers[mNextIndex].SetTimeBonusData(mData);
    mNumbers[mNextIndex].StartTimeBonusNumber(pos, value);
    mNextIndex = mNextIndex + 1;
    if (mNextIndex >= 4) {
        mNextIndex = 0;
    }
}
