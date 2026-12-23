#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020b20e8.h"

// One billboard taken from the shared pool, or none.
class BillboardRef {
public:
    BillboardRef();
    ~BillboardRef();
    void SetRefScale(s32 a, s32 b, s32 c);
    void SetRefAngle(s16 a);
    s32 func_020291c0();
    void func_020291e0(s32 a);
    void SetRefData(Unk02007048B *a);
    void SetRefPosition(Vec3 *a);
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
    void StartTimeBonusNumber(Vec3 *a, s32 b);
    void SetTimeBonusData(Unk02007048B *a);
    void DrawTimeBonusNumber();
    void AdvanceTimeBonusNumber();

    /* 00 */ BillboardRef mBillboards[3];
    /* 0c */ Unk02007048B *mData;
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
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    TimeBonusMgr();
    ~TimeBonusMgr();
    void SpawnTimeBonus(Vec3 *a, s32 b);

    /* 00 */ TimeBonusNumber mNumbers[4];
    /* c0 */ void *mFile;
    /* c4 */ Unk02007048B *mData;
    /* c8 */ s32 mNextIndex;
};
