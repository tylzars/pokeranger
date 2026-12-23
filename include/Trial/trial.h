#pragma once

#include "types.h"
#include "Trial/trial_data_tables.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Math/random.h"
#include "Character/character_handle_struct.h"
#include "Sound/fgm_handle.h"

class Character;
struct StreamSound;
class Map;
struct Trial;
#define ACTION_SUCCEED 9
#define ACTION_FAIL 10
#define ACTION_SKIP 11
#define ACTION_NEXT_TRIAL 13
#define ACTION_END 12
#define MET_TIME 1
#define MET_HP 2
#define MET_REMOVED 3
#define QUIT_STATE_NONE 0
#define QUIT_STATE_REQUESTED 1
#define QUIT_STATE_OPENING 2
#define QUIT_STATE_ASKING 3
#define QUIT_STATE_QUIT_WAIT 10
#define QUIT_STATE_QUIT 11
#define QUIT_STATE_RESUME_WAIT 20
#define QUIT_PROMPT_OPENING 1
#define QUIT_PROMPT_ASKED 2
class Pokemon;

void InitStreamHeap(StreamSound *stream);
void StopSharedStream(void *owner, s32 fadeFrames);
BOOL IsSharedStreamPlaying(void *owner);
void PlaySharedStream(void *owner, s32 number, BOOL isStreamNo);
Map *GetTrialMap(Trial *trial);
void UpdateHpRecovery(Trial *trial);
void AddRemovedRecord(Trial *trial, Pokemon *character, u8 flag);
void ClearRemovedRecords(Trial *trial);
void RemoveInactiveCharacters(Trial *trial);
void DrawTrialArrow(Trial *trial);
s32 UpdateTrial(Trial *trial);
u8 UpdateQuitPrompt(Trial *trial);
s32 UpdateTrialEnd(Trial *trial);
void StartTrialFailure(Trial *trial);
void StartTrialSuccess(Trial *trial);
void RequestTrialLineupToggle(Trial *trial);
s32 PickTrialPokemon(Trial *trial, Pokemon *pokemon);
s32 GetTrialTime(Trial *trial);
BOOL IsTrialTimed(Trial *trial);
BOOL UpdateTrialStart(Trial *trial);
BOOL CanOpenQuitPrompt(Trial *trial);
BOOL IsTrialQuitAllowed(Trial *trial);
s32 GetMetConditionKind(Trial *trial);
void UpdateTrialCommands(Trial *trial);
BOOL ApplyTrialConditions(Trial *trial);

struct TrialSpawnPick;
struct TrialGroupEntry;
#define PARTNER_SPECIES_ID 236
#define FIRST_SPAWN_GROUP_ID 1000

BOOL UpdateTrialConditions(Trial *trial);
void AddTrialCondition(Trial *trial, u16 kind, u16 variant, s32 arg1, s32 arg2, s32 arg3);
void UpdateTrialSpawns(Trial *trial);
s32 PickTrialSpawns(Trial *trial, u16 variant, s32 spawnId, TrialSpawnPick *picks, s32 count);

typedef struct TrialGroup {
    /* 0 */ TrialGroupEntry *mEntries;
    /* 4 */ u16 mTotalWeight;
    /* 6 */ u16 mEntryCount;
} TrialGroup;

s32 PickUnusedGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count);
s32 PickGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count);
void ResetTrial(Trial *trial);
void StartTrial(Trial *trial);

typedef struct TrialGroupEntry {
    /* 00 */ u16 mGroupId;
    /* 02 */ u16 mSpecies;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mWeight;
    /* 08 */ s16 mTimeBonusSeconds;
    /* 0a */ u16 mScore;
} TrialGroupEntry;

u32 GetSpeciesOrPartnerSpecies(Trial *trial, s32 speciesId);
void RemoveDepartedCharacters(Trial *trial);
BOOL IsNoCharacterLeaving(Trial *trial, Map *map);
void StartCharacterLeaving(Trial *trial, Map *map, s32 slot, s32 stateValue);
void UnpinCharacter(Trial *trial, Map *map, s32 slot);
void MoveTrialCharacterToPoint(Trial *trial, Map *map, s32 slot, s32 offsetX, s32 offsetY, s32 commandArg3);
void PinCharacter(Trial *trial, Map *map, s32 slot);
void UpdatePinnedCharacters(Trial *trial);
void InitTrialFields(Trial *trial);

class DemoArrow : public EffectBase {
public:
    DemoArrow();
    virtual ~DemoArrow();

    /* 2b8 */ ObjDescEntry *mStandDesc;
};

struct Yakumono;

struct TrialGroup;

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
// TrialCommand::mKind: does nothing
#define TRIAL_COMMAND_NOP 10
// TrialCommand::mVariant values; what one means depends on the command kind.
#define TRIAL_VARIANT_ON 16
#define TRIAL_VARIANT_OFF 17
// Variants of the map command (kind 1): the field, or a capture map.
#define TRIAL_MAP_FIELD 1
#define TRIAL_MAP_CAPTURE 2
#define TRIAL_START_ROUND 3
#define TRIAL_START_COUNTDOWN 4
#define TRIAL_START_COUNTDOWN_END 79
#define TRIAL_HOLD_TIMED 7
#define TRIAL_HOLD_UNTIL_RELEASED 8
#define TRIAL_SKIP_END_CLEAR_CONDITIONS 14
#define TRIAL_SKIP_END_CLEAR_MET 15
#define TRIAL_TIMER_COUNT_UP 62
#define TRIAL_HP_SET_MAX 91
#define TRIAL_HP_SET 76
#define TRIAL_MESSAGE_SHOW 22
#define TRIAL_MESSAGE_CLOSE 23
#define TRIAL_CHARACTER_PIN 66
#define TRIAL_CHARACTER_MOVE_TO_POINT 67
#define TRIAL_CHARACTER_UNPIN 68
#define TRIAL_CHARACTER_LEAVE 69
#define TRIAL_INPUT_DISABLE_KEYS 80
#define TRIAL_INPUT_DEMO_PEN_OFF 60
#define TRIAL_INPUT_DEMO_PEN_START 61
#define TRIAL_SOUND_START_SEQ 77
#define TRIAL_SOUND_STOP_SEQ 78
#define TRIAL_REWIND_TO_START 79
#define TRIAL_SPAWN_NEAR_MIDDLE 2
#define TRIAL_SPAWN_NEAR_MIDDLE_NO_REPEAT 35
#define TRIAL_SPAWN_INTERVAL_GROUP 52
#define TRIAL_SPAWN_EXTRA_GROUP 37
#define TRIAL_SPAWN_LINEUP 30
#define TRIAL_SPAWN_PLACE_LAST 31
#define TRIAL_SPAWN_NOP 32
#define TRIAL_SPAWN_SPEED_UP 33
#define TRIAL_SPAWN_DELETE_TARGETS 34
#define TRIAL_SPAWN_LIMIT 38
#define TRIAL_ARROW_UP 62
#define TRIAL_ARROW_DOWN 63
#define TRIAL_ARROW_RIGHT 64
#define TRIAL_ARROW_LEFT 65
#define TRIAL_LINE_LENGTH_LIMIT 70
#define TRIAL_PARTNER_GAUGE_VALUE 71
#define TRIAL_PARTNER_GAUGE_MAX 72
#define TRIAL_LINE_NEED_ALL_ON 74
#define TRIAL_LINE_NEED_ALL_OFF 75
#define TRIAL_TIME_PENALTY_DISABLE 53
#define TRIAL_TIME_PENALTY_ENABLE 52
#define TRIAL_MAP_EVENT_SHAKE 81
#define TRIAL_MAP_EVENT_LEVEL_UP 5
#define TRIAL_MAP_EVENT_LEVEL_MAX 82
// A condition command: mVariant is TRIAL_CONDITION_FIRST plus one of these.
#define TRIAL_CONDITION_FIRST 39
#define TRIAL_CONDITION_SPECIES_CAPTURED 0
#define TRIAL_CONDITION_SPECIES_CAPTURING 1
#define TRIAL_CONDITION_CAPTURE_COUNT 2
#define TRIAL_CONDITION_CAPTURING_COUNT 3
#define TRIAL_CONDITION_SPECIES_CAPTURE_COUNT 4
#define TRIAL_CONDITION_IN_PLAY_COUNT 8
#define TRIAL_CONDITION_SPECIES_IN_PLAY_COUNT 9
#define TRIAL_CONDITION_NONE_LEAVING 10
#define TRIAL_CONDITION_YAKUMONO_COUNT 11
#define TRIAL_CONDITION_YAKUMONO_ID_COUNT 12
#define TRIAL_CONDITION_TIME 13
#define TRIAL_CONDITION_HP 14
#define TRIAL_CONDITION_DEMO_PEN_FINISHED 19
#define TRIAL_CONDITION_MESSAGE_CLOSED 20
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

TrialCommand *ExecTrialMapCommands(Trial *trial, TrialCommand *command);

void SkipTrialMapSetup(Trial *trial);

TrialCommand *ExecTrialCommand(Trial *trial, TrialCommand *command);
