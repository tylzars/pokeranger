#pragma once

#include "types.h"
#include "Sprite/billboard.h"
#include "Memory/new_and_delete.h"

// One billboard taken from the shared pool, or none.
class BillboardRef {
public:
    BillboardRef();
    ~BillboardRef();
    void SetRefScale(s32 scaleX, s32 scaleY, s32 scaleZ);
    void SetRefAngle(s16 angle);
    BOOL IsRefAnimEnding();
    void SetRefAnim(s32 animIndex);
    void SetRefDesc(ObjDescEntry *data);
    void SetRefPosition(Vec3 *pos);
    void DrawRefBillboard();
    void FreeRefBillboard();
    void AllocRefBillboard();

    /* 00 */ Billboard *mBillboard;
};

// A bouncing number drawn with the billboards of timebonus.dat.
class TimeBonusNumber {
public:
    TimeBonusNumber();
    ~TimeBonusNumber();
    void FreeTimeBonusBillboards();
    void AllocTimeBonusBillboards();
    void StartTimeBonusNumber(Vec3 *pos, s32 value);
    void SetTimeBonusDesc(ObjDescEntry *data);
    void DrawTimeBonusNumber();
    void AdvanceTimeBonusNumber();

    /* 00 */ BillboardRef mBillboards[3];
    /* 0c */ ObjDescEntry *mDesc;
    /* 10 */ Vec3 mPos;
    /* 1c */ s32 mVelocityX;
    /* 20 */ s32 mVelocityY;
    /* 24 */ s32 mVelocityZ;
    /* 28 */ u16 mShownFrames;
    /* 2a */ u8 mBounceCount;
    /* 2b */ u8 mValue;
    /* 2c */ u8 mPresent;
};

// Up to four bouncing numbers, reused in turn.
class TimeBonusMgr {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    TimeBonusMgr();
    ~TimeBonusMgr();
    void SpawnTimeBonus(Vec3 *pos, s32 value);

    /* 00 */ TimeBonusNumber mNumbers[4];
    /* c0 */ void *mFile;
    /* c4 */ ObjDescEntry *mDesc;
    /* c8 */ s32 mNextIndex;
};

void DrawTimeBonuses(TimeBonusMgr *views);
void AdvanceTimeBonuses(TimeBonusMgr *views);
