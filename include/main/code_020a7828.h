#pragma once

#include "types.h"
#include "main/code_020b2bfc.h"
#include "main/code_02003260G.h"
#include "main/code_020a8bb4.h"
#include "main/code_020b7ac8.h"

struct Yakumono;

struct Unk02003260A;
struct TrialGroup;
class Pokemon;

struct TrialMapParams;

struct TrialCommand {
    /* 00 */ u16 mKind;
    /* 02 */ u16 mVariant;
    /* 04 */ s32 mArg1;
    /* 08 */ s32 mArg2;
    /* 0c */ s32 mArg3;
};

struct TrialCommandView {
    s32 mWords[4];
};

struct TrialSpawnPick {
    /* 00 */ s32 mSpecies;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct TrialSpawnEntry {
    /* 00 */ s32 mSpecies;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mPosX;
    /* 0c */ s32 mPosY;
    /* 10 */ s32 mPosZ;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
};

struct TrialSecondSpawn {
    /* 0 */ s32 mSpecies;
    /* 4 */ u8 mIsPartner;
    /* 5 */ u8 pad_5;
    /* 6 */ s16 mUnk_06;
};

struct TrialMapParams {
    /* 000 */ s32 mUnk_000;
    /* 004 */ s32 mUnk_004;
    /* 008 */ s32 mUnk_008;
    /* 00c */ u8 mUnk_00c[4];
    /* 010 */ u8 pad_010[0x4];
    /* 014 */ u16 mUnk_014;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_018;
    /* 01c */ s32 mTime;
    /* 020 */ u8 mUnk_020[14];
    /* 02e */ u16 mSpawnCount;
    /* 030 */ u16 mSecondSpawnCount;
    /* 032 */ u8 pad_032[0x2];
    /* 034 */ TrialSpawnEntry mSpawns[8];
    /* 134 */ TrialSecondSpawn mSecondSpawns[32];
};

class UnkStruct_0204774c {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual Unk02003260A **func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual void func_v19(s32 a);
    virtual void func_v20();
    virtual s32 func_v21(Pokemon *a);
    virtual s32 func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26(s32 a);
    virtual void func_v27(s32 a);
    virtual void func_v28();
    virtual s32 func_v29();
    virtual void func_v30();
    virtual void func_v31(s32 a);
    virtual void func_v32();
    virtual void func_v33();
    virtual void func_v34();
    virtual void func_v35();
    virtual void func_v36();
    virtual void func_v37();
    virtual void func_v38();
    virtual void func_v39();
    virtual s32 func_v40();
    virtual s32 func_v41();
    virtual void func_v42();
    virtual void func_v43(TrialMapParams *a);
    virtual void func_v44();
    virtual void func_v45(s32 a);
    virtual void func_v46(s32 a);
    virtual void func_v47(s32 a);
    virtual void func_v48();
    virtual void func_v49(s32 a);
    virtual void func_v50();
    virtual void func_v51();
    virtual void func_v52(s32 a);
    virtual void func_v53();
    virtual void func_v54(s32 a);
    virtual void func_v55();
    virtual void func_v56();
    virtual void func_v57();
    virtual void func_v58();
    virtual void func_v59();
    virtual void func_v60();
    virtual void func_v61();
    virtual void func_v62();
    virtual void func_v63();
    virtual void func_v64();
    virtual void func_v65();
    virtual s32 func_v66();
    virtual void func_v67(s32 a);
    virtual s32 func_v68();
    virtual u64 func_v69();
    virtual void func_v70();
    virtual void func_v71();
    virtual void func_v72(s32 a);
    virtual void func_v73();
    virtual void func_v74();
    virtual void func_v75();
    virtual void func_v76(s32 a);
    virtual s32 func_v77();
    virtual s32 func_v78();
    virtual void func_v79();
    virtual void func_v80();
    virtual void func_v81(Unk02003260A *a);

    /* 0004 */ u8 pad_0004[0x199c];
    /* 19a0 */ Yakumono *mUnk_19a0;
    /* 19a4 */ u8 pad_19a4[0x48];
    /* 19ec */ Vec3 mUnk_19ec;
    /* 19f8 */ u8 pad_19f8[0x24];
    /* 1a1c */ s32 mUnk_1a1c;
    /* 1a20 */ u16 mUnk_1a20;
    /* 1a22 */ u8 mUnk_1a22[0xf];
    /* 1a31 */ u8 mUnk_1a31;
};

struct TrialCharacter {
    /* 00 */ CharacterHandle mRef;
    /* 08 */ u8 mLeaving;
    /* 09 */ u8 mPinned;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ s32 mPinX;
    /* 10 */ s32 mPinZ;
};

struct Unk020fb90cD {
    /* 00 */ s32 mStartTime;
    /* 04 */ s32 mPlayFrames;
    /* 08 */ s32 mStartHp;
    /* 0c */ s32 mScore;
    /* 10 */ s32 mUnk_10;
};

struct TrialParams {
    /* 00 */ s32 mPlayerIndex;
    /* 04 */ s32 mTrialId;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUseEndEffect;
    /* 0a */ u8 mCarriesProgress;
    /* 0c */ Unk020fb90cD mCarriedProgress;
};

struct TrialCondition {
    /* 00 */ u8 mUsed;
    /* 01 */ u8 mMet;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ s32 mAction;
    /* 08 */ TrialCommand mCommand;
};

struct TrialRemovedRecord {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mSpeciesNo;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct Trial {
    Trial(TrialParams *a);
    ~Trial();

    /* 000 */ s32 mPlayerIndex;
    /* 004 */ RandomState mRandom;
    /* 00c */ s32 mTrialId;
    /* 010 */ s32 mNextTrialId;
    /* 014 */ TrialCommand *mCommands;
    /* 018 */ TrialCommand *mNextCommand;
    /* 01c */ DemoArrow mArrow;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mSavedMapSeed;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ u8 mKeepsStats;
    /* 2e5 */ u8 mKeepsBestResults;
    /* 2e6 */ u8 mUnk_2e6;
    /* 2e7 */ u8 mUseDemoPen;
    /* 2e8 */ u8 mUsedDemoPen;
    /* 2e9 */ u8 mUseEndEffect;
    /* 2ea */ u8 mHasMap;
    /* 2eb */ u8 mUseTimer;
    /* 2ec */ u8 mUnk_2ec;
    /* 2ed */ u8 mUseHp;
    /* 2ee */ u8 mUnk_2ee;
    /* 2ef */ u8 mSucceeded;
    /* 2f0 */ u8 mFailed;
    /* 2f1 */ u8 mEndRequested;
    /* 2f2 */ u8 mMapActionRunning;
    /* 2f3 */ u8 mStarted;
    /* 2f4 */ u8 mStartPending;
    /* 2f5 */ u8 mUnk_2f5;
    /* 2f6 */ u8 mUnk_2f6;
    /* 2f7 */ u8 mEnding;
    /* 2f8 */ u8 mEndDone;
    /* 2f9 */ u8 pad_2f9[0x3];
    /* 2fc */ s32 mStartHp;
    /* 300 */ s32 mStartTime;
    /* 304 */ s32 mPlayFrames;
    /* 308 */ s32 mUnk_308;
    /* 30c */ s16 mEndTimer;
    /* 30e */ s16 mEndEffectTimer;
    /* 310 */ s32 mEndEffect;
    /* 314 */ s32 mScore;
    /* 318 */ UnkStruct_0204774c *mMap;
    /* 31c */ u8 pad_31c[0x8];
    /* 324 */ u16 mStartEffectArg;
    /* 326 */ u16 mStartEffectRunning;
    /* 328 */ u16 mStartTimer;
    /* 32a */ u8 pad_32a[0x2];
    /* 32c */ s32 mStartEffect;
    /* 330 */ u16 mHoldTimer;
    /* 332 */ u8 mHeld;
    /* 333 */ u8 mQuitState;
    /* 334 */ u16 mQuitStateFrames;
    /* 336 */ u16 mCommandTimer;
    /* 338 */ u16 mSpawnLimit;
    /* 33a */ u8 pad_33a[0x2];
    /* 33c */ TrialGroup *mSpawnGroup;
    /* 340 */ u16 mSpawnTimer;
    /* 342 */ u16 mSpawnInterval;
    /* 344 */ u16 mUnk_344;
    /* 346 */ u16 mIntervalCut;
    /* 348 */ u16 mMinSpawnInterval;
    /* 34a */ s16 mPendingHp;
    /* 34c */ u8 mHpTimer;
    /* 34d */ u8 mHpEffectOn;
    /* 34e */ u8 pad_34e[0x2];
    /* 350 */ HSN::FgmHandle mSound;
    /* 360 */ TrialGroup *mExtraGroup;
    /* 364 */ u16 mExtraInterval;
    /* 366 */ u16 mExtraRemaining;
    /* 368 */ u32 mSpawnCount;
    /* 36c */ s32 mUnk_36c;
    /* 370 */ u32 mUnk_370;
    /* 374 */ s32 mCharacterCount;
    /* 378 */ TrialCharacter mCharacters[8];
    /* 418 */ TrialGroup *mLastPickGroup;
    /* 41c */ u8 mUsedEntries[16];
    /* 42c */ TrialCondition mConditions[16];
    /* 5ac */ s32 mRemovedIndex;
    /* 5b0 */ TrialRemovedRecord mRemovedRecords[32];
};

void SetupTrialMap(Trial *trial);
