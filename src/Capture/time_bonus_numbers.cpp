#include "Capture/time_bonus_numbers.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_mgr.h"
#include "Sprite/billboard_pool_free.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Sprite/billboard_position_colors.h"
#include "Sprite/anim_player.h"
#include "Sprite/anim_player_set.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Menu/menu_screens.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_load.h"
#include "Math/random_below.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "registers.h"
#include "Player/player_state_update.h"
#include "File/compressible_file.h"
#include "Map/map.h"

#pragma thumb on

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
        SetBillboardPosition(*mBillboard, *pos);
    }
}

void BillboardRef::SetRefData(ObjDescEntry *data) {
    if (mBillboard != NULL) {
        SetBillboardDataAndRestart(*mBillboard, data);
    }
}

void BillboardRef::SetRefAnim(s32 animIndex) {
    if (mBillboard != NULL) {
        SetAnim(&mBillboard->mAnim, mBillboard->mData, animIndex);
    }
}

BOOL BillboardRef::IsRefAnimEnding() {
    if (mBillboard != NULL) {
        return mBillboard->mAnim.IsAnimEnding(mBillboard->mData);
    }
    return TRUE;
}

void BillboardRef::SetRefAngle(s16 angle) {
    if (mBillboard != NULL) {
        mBillboard->mAngle = angle;
    }
}

void BillboardRef::SetRefScale(s32 scaleX, s32 scaleY, s32 scaleZ) {
    Billboard *billboard = mBillboard;
    if (billboard != NULL) {
        billboard->mScale.x = scaleX;
        billboard->mScale.y = scaleY;
        billboard->mScale.z = scaleZ;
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

void TimeBonusNumber::SetTimeBonusData(ObjDescEntry *data) {
    s32 i;
    mData = data;
    for (i = 0; i < 3; i++) {
        mBillboards[i].SetRefData(mData);
    }
}

void TimeBonusNumber::StartTimeBonusNumber(Vec3 *pos, s32 value) {
    s32 i;
    RandomState *random = &gMapMgr->mRandom;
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
    mBillboards[0].SetRefAnim(value % 10);
    mBillboards[1].SetRefAnim(value / 10);
    mBillboards[2].SetRefAnim(12);
    Vec3 billboardPos = mPos;
    if (mValue > 9) {
        billboardPos.x += 0x1000;
    }
    for (i = 0; i < 3; i++) {
        if (mBillboards[i].IsRefAnimEnding() == FALSE && mBillboards[i].mBillboard != NULL) {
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
        mData = (ObjDescEntry *) GetDataFileEntry(&dataFile, 0);
    }
    if (IsFileOpen(&file)) {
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
