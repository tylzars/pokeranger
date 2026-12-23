#pragma once

#include "types.h"
#include "main/code_020b2bfc.h"
#include "main/code_02003260G.h"
#include "main/code_020a8bb4.h"
#include "main/code_020b7ac8.h"

struct Yakumono;
class Map;

class Character;
struct TrialGroup;
class Pokemon;

struct MapCreateParams;

// trial ids (rows of the trial table)
#define TRIAL_PARTNER_M 20
#define TRIAL_PARTNER_P 21
#define TRIAL_PARTNER 23
// mKind values of a trial command
#define TRIAL_COMMAND_MAP 1
#define TRIAL_COMMAND_MESSAGE 2
#define TRIAL_COMMAND_START 3
#define TRIAL_COMMAND_HOLD 4
#define TRIAL_COMMAND_WAIT 5
#define TRIAL_COMMAND_ACTION 6
#define TRIAL_COMMAND_CONDITION 7
#define TRIAL_COMMAND_CONDITION_NOT 8
#define TRIAL_COMMAND_SKIP_END 9
#define TRIAL_COMMAND_TIMER 11
#define TRIAL_COMMAND_SPAWN 12
#define TRIAL_COMMAND_HP 15
#define TRIAL_COMMAND_PEN_ICON 16
#define TRIAL_COMMAND_ESCAPE_ICON 17
#define TRIAL_COMMAND_INPUT 21
#define TRIAL_COMMAND_ARROW 22
#define TRIAL_COMMAND_FIRST_CHARACTER 23
#define TRIAL_COMMAND_SECOND_CHARACTER 24
#define TRIAL_COMMAND_LINE_AND_PARTNER 25
#define TRIAL_COMMAND_TIME_PENALTY 26
#define TRIAL_COMMAND_SCORE 27
#define TRIAL_COMMAND_SOUND 28
#define TRIAL_COMMAND_REWIND 29
#define TRIAL_COMMAND_MAP_EVENT 30
#define TRIAL_COMMAND_PICK_MESSAGE 31
#define TRIAL_COMMAND_LINE_TYPE_TIMER 32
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
    /* 04 */ s32 mScore;
    /* 08 */ s32 mTimeBonusSeconds;
};

struct TrialCharacter {
    /* 00 */ CharacterHandle mRef;
    /* 08 */ u8 mLeaving;
    /* 09 */ u8 mPinned;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ s32 mPinX;
    /* 10 */ s32 mPinZ;
};

struct TrialProgress {
    /* 00 */ s32 mStartTime;
    /* 04 */ s32 mPlayFrames;
    /* 08 */ s32 mStartHp;
    /* 0c */ s32 mScore;
    /* 10 */ s32 mCaptureCount;
};

struct TrialParams {
    /* 00 */ s32 mPlayerIndex;
    /* 04 */ s32 mTrialId;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUseEndEffect;
    /* 0a */ u8 mCarriesProgress;
    /* 0c */ TrialProgress mCarriedProgress;
};

struct TrialCondition {
    /* 00 */ u8 mUsed;
    /* 01 */ u8 mMet;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ s32 mAction;
    /* 08 */ TrialCommand mCommand;
};

struct TrialRemovedRecord {
    /* 00 */ s32 mCharacterId;
    /* 04 */ s32 mSpeciesNo;
    /* 08 */ u8 mCaptured;
    /* 09 */ u8 pad_09[0x3];
};

struct Trial {
    Trial(TrialParams *params);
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
    /* 2e0 */ s32 mSoundSeqId;
    /* 2e4 */ u8 mKeepsStats;
    /* 2e5 */ u8 mKeepsBestResults;
    /* 2e6 */ u8 mUnk_2e6;
    /* 2e7 */ u8 mUseDemoPen;
    /* 2e8 */ u8 mUsedDemoPen;
    /* 2e9 */ u8 mUseEndEffect;
    /* 2ea */ u8 mHasMap;
    /* 2eb */ u8 mUseTimer;
    /* 2ec */ u8 mTimeCountsUp;
    /* 2ed */ u8 mUseHp;
    /* 2ee */ u8 mIcon19Allowed;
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
    /* 308 */ s32 mCaptureCount;
    /* 30c */ s16 mEndTimer;
    /* 30e */ s16 mEndEffectTimer;
    /* 310 */ s32 mEndEffect;
    /* 314 */ s32 mScore;
    /* 318 */ Map *mMap;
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
    /* 344 */ u16 mRemovedPerCut;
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
    /* 36c */ s32 mTrialCaptureCount;
    /* 370 */ u32 mCapturedSinceCutCount;
    /* 374 */ s32 mCharacterCount;
    /* 378 */ TrialCharacter mCharacters[8];
    /* 418 */ TrialGroup *mLastPickGroup;
    /* 41c */ u8 mUsedEntries[16];
    /* 42c */ TrialCondition mConditions[16];
    /* 5ac */ s32 mRemovedIndex;
    /* 5b0 */ TrialRemovedRecord mRemovedRecords[32];
};

void SetupTrialMap(Trial *trial);
