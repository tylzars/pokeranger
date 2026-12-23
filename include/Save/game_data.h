#pragma once

#include "types.h"
#include "Character/script_controls.h"
#include "Map/stored_map_special.h"
#include "Pokemon/pokemon_spawn_params.h"

class Pokemon;
class Character;
struct PlayerMemberRecord;
struct Party;
struct PokemonDataEntry;

class Map;

void MoveMemberToIndex(Party *party, Character *character, s32 targetIndex);
void RemoveMemberCharacter(Party *party, Character *character);
void RemoveMemberAt(Party *party, u32 index);
s32 AddNpcMember(Party *party, Character *character, s32 index);
s32 InsertPokemonMember(Party *party, PokemonSpawnParams *source, u16 tag, s32 index);
s32 CountRemovableMembers(Party *party);
void SetCharacterRemovable(Party *party, Character *character, BOOL enabled);
void SetMemberRemovable(Party *party, s32 index, BOOL removable);
BOOL IsRemovableCharacter(Party *party, Character *character);
BOOL IsRemovableMember(Party *party, u32 index);
s32 CountPokemonTowardLimit(Party *party);
s32 CountPokemonMembers(Party *party);
s32 GetPokemonMemberLimit(Party *party);

struct PokemonRecord;

// The six status values of a member as the save data keeps them, in the order of StatusValues.
struct StoredStatusValues {
    /* 0x00 */ u16 mValues[6];
};

typedef struct PokemonDataTable {
    PokemonDataTable();
    ~PokemonDataTable();
    PokemonRecord *GetPokemonRecord(s32 species);
    BOOL IsExcludedSpecies(s32 species);
    /* 00 */ PokemonDataEntry *mEntries;
    /* 04 */ void *mPokemonCsv;
    /* 08 */ u8 *mTypeLines;
    /* 0c */ u8 *mExperienceData;
} PokemonDataTable;

extern PokemonDataTable *gPokemonDataTable;

// mKind values of a party member
// Spawn character ids that mark the partner and the Pokemon over the party limit
#define SPAWN_CHARACTER_ID_PARTNER 0xff00
#define SPAWN_CHARACTER_ID_EXTRA_POKEMON 0xff02
#define PARTY_MEMBER_POKEMON 1
#define ZUKAN_STATE_NONE 0
#define ZUKAN_STATE_SEEN 1
#define ZUKAN_STATE_CAPTURED 2
#define STAMP_STATE_NONE 0
#define STAMP_STATE_DATED 1
#define STAMP_STATE_SENT 2
#define STAMP_STATE_PASSWORD 3
#define PARTY_MEMBER_PLAYER 2
struct StoredSpawnIds {
    /* 0x00 */ s16 mSpawnMapId;
    /* 0x02 */ s16 mSpawnId;
};

struct StoredPlayerIndex {
    /* 0x00 */ s16 mPlayerIndex;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 pad_03;
};

// TrailPoint.mFlags bits
#define TRAIL_POINT_JUMP 2
#define TRAIL_POINT_LADDER 4
#define TRAIL_POINT_CUT 0x10
// points in the party trail ring
#define TRAIL_LENGTH 64
// widest gap between party members along the trail
#define FOLLOW_SPACING_MAX 0x3000
struct TrailPoint {
    /* 0x00 */ TrailPoint *mOlder;
    /* 0x04 */ TrailPoint *mNewer;
    /* 0x08 */ u32 mSerial;
    /* 0x0c */ Vec3 mPosition;
    /* 0x18 */ s32 mStepLength;
    /* 0x1c */ s32 mHeadDistance;
    /* 0x20 */ u8 mFlags;
    /* 0x21 */ u8 pad_21[0x3];
};

struct PlayerMemberIds {
    union {
// the player id (1 or 2); an NPC keeps its data index and character index in these four bytes
        /* 0x00 */ s32 mPlayerId;
        struct {
            /* 0x00 */ s16 mPlayerIdOrDataIndex;
            /* 0x02 */ s16 mCharacterIndex;
        };
    };
    /* 0x04 */ s32 mSpawnId;
};

struct PlayerMemberRecord {
    /* 0x00 */ s16 mPlayerIndex;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ s32 mPlayerKind;
    /* 0x08 */ s32 mRideKind;
    /* 0x0c */ StoredStatusValues mStatusValues;
    /* 0x18 */ MemberPosition mPosition;
    /* 0x24 */ s32 mHeading;
    /* 0x28 */ PlayerMemberIds mIds;
};

union MemberRecord {
    /* 0x00 */ PokemonSpawnParams mPokemon;
    /* 0x00 */ PlayerMemberRecord mPlayer;
};

struct TrailTarget {
    /* 0x00 */ TrailPoint *mPoint;
    /* 0x04 */ u32 mSerial;
    /* 0x08 */ u8 mHasPosition;
    /* 0x09 */ u8 pad_09[0x3];
    /* 0x0c */ s32 mHeadDistance;
    /* 0x10 */ Vec3 mPosition;
};

struct MemberData {
    /* 0x00 */ MemberRecord mRecord;
    /* 0x30 */ u8 mRidden;
    /* 0x31 */ u8 mNotRemovable;
    /* 0x32 */ u8 pad_32[0x2];
};

struct PartyMember {
    /* 0x00 */ s32 mKind;
    /* 0x04 */ CharacterHandle mCharacter;
    /* 0x0c */ s16 mTalkScriptId;
    /* 0x0e */ u16 mSpawnCharacterId;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ TrailTarget mTrailTarget;
    /* 0x30 */ u8 mGroundBound;
    /* 0x31 */ u8 mRecalled;
    /* 0x32 */ u8 mSnapToHead;
    /* 0x34 */ MemberData mData;
};

struct Party {
    void SkipMemberAhead(s32 member);
    Vec3 GetMemberSkipPosition(s32 member);
    BOOL CanMemberSkipAhead(s32 member);
    BOOL IsMemberTrailClear(s32 member);
    BOOL GetFlyingTrailPosition(s32 member, Vec3 *output);
    BOOL GetGroundTrailPosition(s32 member, Vec3 *output);
    void CutTrailLoops();
    s32 InsertPlayerMember(PlayerMemberRecord *source, u16 tag, s32 index);
    void AssignMemberIndices();
    /* 0x00 */ u32 mPlayerIndex;
    /* 0x04 */ Vec3 mPosition;
    /* 0x10 */ Vec3 mCameraGoal;
    /* 0x1c */ s32 mSpacing;
    /* 0x20 */ u32 mMemberCount;
    /* 0x24 */ PartyMember mMembers[24];
    /* 0x9e4 */ s32 mUpdateFrames;
    /* 0x9e8 */ s32 mStillFrames;
    /* 0x9ec */ Vec3 mPrevPixel;
    /* 0x9f8 */ s16 mTrailHeadIndex;
    /* 0x9fa */ s16 mTrailTailIndex;
    /* 0x9fc */ s32 mTrailSerial;
    /* 0xa00 */ TrailPoint mTrail[TRAIL_LENGTH];
    /* 0x1300 */ s8 mTrailLinks[TRAIL_LENGTH];
};

BOOL IsExtraPokemonMember(Party *party, u32 index);
BOOL IsPartnerMember(Party *party, u32 index);

void UpdateFollowSpacing(Party *party);
void UpdateTrailTargets(Party *party);
BOOL GetFlyingSidePosition(Party *party, s32 member, Vec3 *output);
BOOL GetGroundSidePosition(Party *party, s32 member, Vec3 *output);
// member index of the place behind the last member
#define FOLLOW_MEMBER_REAR 255
BOOL GetFollowPosition(Party *party, s32 member, Vec3 *output, u8 unused, u8 groundBound, u8 sideStep);
void ResetTrail(Party *party);
s32 GetTrailLength(Party *party);
void AddTrailPoint(Party *party, Vec3 *position, BOOL jumping, BOOL onLadder, u8 hasFlag8);
void ClearPartyRide(Party *party);
s32 GetPartyRideKind(Party *party);
void SetPartyRideKind(Party *party, s32 rideKind);

s32 FindExtraPokemonIndex(Party *party);
s32 FindPartnerIndex(Party *party);

void ClampStillFrames(Party *party);

s32 FindMemberIndex(Party *party, Character *character);

Player *GetPlayerCharacter(Party *party);
Player *GetMemberCharacter(Party *party, u32 index);

#include "Character/spawns_from_character.h"

void ReleasePartyCharacter(Party *party, u32 index);
Character *SpawnPartyCharacter(Party *party, s32 index, Map *map);
void SetPartyPosition(Party *party, Vec3 *position, s32 angle);
void ReturnRecalledMember(PartyMember *member, Vec3 *position);
void RecallMember(PartyMember *member);
void ReleaseMemberCharacter(PartyMember *member);
void SaveMemberState(PartyMember *member);
void NopPartyMember(PartyMember *member);
Character *SpawnMemberCharacter(PartyMember *member, Map *map);

#include "Character/character_mgr.h"

void ResetPartyMember(PartyMember *member);

struct SaveData;
struct GameData;

struct TuningValues {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ u8 mSteerPokemonByKeys;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mDefaultSpecies;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ s32 mSpeedRate;
};

struct MissionRequest {
    /* 0x00 */ s32 mMissionId;
    /* 0x04 */ s32 mMissionInfoIndex;
    /* 0x08 */ s32 mMapId;
    /* 0x0c */ u8 mIsFreeMode;
    /* 0x0d */ u8 mUnk_0d;
};

struct NewMissionRequest : MissionRequest {
    NewMissionRequest() {}
    ~NewMissionRequest() {}
};

void SetLocalRecordIndex(GameData *game);
void InitTuningValues(TuningValues *values);
void SetupStartAtMission1012(GameData *game);
void SetupStartAtMission1011(GameData *game);
void SetupStartAtMission1010(GameData *game);
void UpdatePartyAndPlayFrames(Party *party);
void DetachPartyFromSpawns(Party *party);
void CopyPartyFromSaveData(Party *party, SaveData *view);

void SaveParty(Party *party, SaveData *save);
void SetupStartMembers(Party *party, BOOL withPartner);
void ResetParty(Party *party, s32 playerIndex);

#include "Item/item_table.h"

struct PlayerRecord;
struct ItemDesc;

void SetZukanEntryCaptured(PlayerRecord *record, s32 speciesNo);
void SetZukanEntrySeen(PlayerRecord *record, s32 speciesNo);
void ClearZukanEntry(PlayerRecord *record, s32 speciesNo);
s32 CountObtainedItemsOfKind(PlayerRecord *record, s32 kind);
BOOL IsItemObtained(PlayerRecord *record, s32 itemId);
BOOL IsItemUnobtained(PlayerRecord *record, s32 itemId);
void SetItemObtained(PlayerRecord *record, s32 itemId);
void ClearItemObtained(PlayerRecord *record, s32 itemId);

typedef struct ItemParam {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mKind;
    /* 08 */ s32 mNameNo;
    /* 0c */ ItemDesc *mDesc;
    /* 10 */ u8 pad_10[0x2];
    /* 12 */ u8 mUseTint;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u32 mSecondaryVariableId;
    /* 18 */ s32 mTalkMessageId;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ u16 mPickUpKind;
    /* 22 */ u16 mRestoresHp;
    /* 24 */ s32 mHealAmount;
    /* 28 */ u8 pad_28[0x4];
} ItemParam;

typedef struct ItemTable {
    ItemTable();
    ~ItemTable();
    /* 00 */ s32 mIdLimit;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mFile;
    /* 0c */ ItemFlagEntry *mFlagData;
    /* 10 */ ItemParam *mParams;
} ItemTable;

struct MissionRecord {
    /* 0x0 */ u8 mStatus;
    /* 0x1 */ u8 mIsCompleted;
    /* 0x2 */ u8 pad_2[0x2];
    /* 0x4 */ u32 mUnk_04;
};

struct PlayerRecord {
    PlayerRecord() {
        s32 i;
        s32 j;
        s32 k;
        mPlayerKind = 0;
        mExperience = 0;
        mRank = 1;
        mLevel = 1;
        mReviveCount = 1;
        mHp = 1;
        mShownLineLength = 100;
        mLineLengthLimit = 100;
        mReviveMax = 1;
        mHpMax = 1;
        mPokemonMax = 2;
        mName[0] = 0;
        for (i = 0; i < 0x100; i++) {
            mVariables[i] = 0;
        }
        for (j = 0; j < 0x7b; j++) {
            mSecondaryVariables[j] = 0;
        }
        for (k = 0; k < 0x25; k++) {
            mTrialClearFlags[k] = 0;
        }
        for (j = 0; j < 0xd6; j++) {
            mZukanStates[j] = ZUKAN_STATE_NONE;
        }
        for (k = 0; k < 0x31; k++) {
            mUnk_70b[k] = 0;
        }
    }
    void UpdateZukanAllCapturedFlag();
    u32 GetItemFlag(u32 item);
    void SetItemFlag(u32 item, u32 flag);
    /* 0x000 */ u8 mPlayerKind;
    /* 0x001 */ u8 pad_001[0x1];
    /* 0x002 */ u16 mName[16];
    /* 0x022 */ u8 pad_022[0x2];
    /* 0x024 */ u32 mVariables[0x100];
    /* 0x424 */ u32 mSecondaryVariables[0x7b];
    /* 0x610 */ u8 mTrialClearFlags[0x25];
    /* 0x635 */ u8 mZukanStates[0xd6];
    /* 0x70b */ u8 mUnk_70b[0x31];
    /* 0x73c */ u8 mDictionaryStates[0x90];
    /* 0x7cc */ MissionRecord mMissionRecords[0x41];
    /* 0x9d4 */ u32 mExperience;
    /* 0x9d8 */ u16 mRank;
    /* 0x9da */ u16 mLevel;
    /* 0x9dc */ u8 mPartnerGauge;
    /* 0x9dd */ u8 mPartnerGaugeFraction;
    /* 0x9de */ u8 mReviveMaxBonus;
    /* 0x9df */ u8 mHpMaxBonus;
    /* 0x9e0 */ u8 mPokemonMaxBonus;
    /* 0x9e1 */ u8 mPartnerGaugeMax;
    /* 0x9e2 */ u16 mReviveCount;
    /* 0x9e4 */ u16 mHp;
    /* 0x9e6 */ u16 mShownLineLength;
    /* 0x9e8 */ u16 mLineLengthLimit;
    /* 0x9ea */ u16 mReviveMax;
    /* 0x9ec */ u16 mHpMax;
    /* 0x9ee */ u16 mPokemonMax;
};

u32 GetPartnerSpecies(PlayerRecord *record);

#include "Yakumono/map_object_records.h"

#define MISSION_STATUS_STARTED 2
#define MISSION_STATUS_COMPLETED 5
// No mission: what FindFlaggedMissionByStatus gives and the menus hold without one.
#define MISSION_ID_NONE 0x1000
// A mission by its title, or by the name of its record when it has none.
#define MISSION_ID_DONT_FEAR_FAILURE 0x1001
#define MISSION_ID_ESCORT_THE_PROFESSOR 0x1002
#define MISSION_ID_FALL_CITY_CASE_LOG 0x1003
#define MISSION_ID_GRIMER_OUTBREAK 0x1004
#define MISSION_ID_WHERES_POLITOED 0x1005
#define MISSION_ID_CLEAR_THE_ROCKFALLS 0x1006
#define MISSION_ID_THE_WAYWARD_WANDERER 0x1007
#define MISSION_ID_THREE_CHALLENGES 0x1008
#define MISSION_ID_SAVE_THE_JUNGLE_RELIC 0x1009
#define MISSION_ID_INVESTIGATE_THE_FACTORY 0x100a
#define MISSION_ID_FIND_THE_AQUAMOLE_PARTS 0x100b
#define MISSION_ID_AQUAMOLE_TO_THE_NORTH 0x100c
#define MISSION_ID_HIDEOUT_INFILTRATION 0x100d
#define MISSION_ID_THE_FIORE_TEMPLE 0x100e
#define MISSION_ID_PROLOGUE 0x1010
#define MISSION_ID_PROLOGUE2 0x1011
#define MISSION_ID_PROLOGUE3 0x1012
#define MISSION_ID_AFTER_MISSION_001 0x1013
#define MISSION_ID_AFTER_MISSION_003 0x1014
#define MISSION_ID_AFTER_MISSION_004 0x1015
#define MISSION_ID_AFTER_MISSION_005 0x1016
#define MISSION_ID_AFTER_MISSION_006 0x1017
#define MISSION_ID_AFTER_MISSION_007 0x1018
#define MISSION_ID_AFTER_MISSION_008 0x1019
#define MISSION_ID_AFTER_MISSION_EX1 0x101a
#define MISSION_ID_AFTER_MISSION_009 0x101b
#define MISSION_ID_AFTER_MISSION_010 0x101c
#define MISSION_ID_AFTER_MISSION_011 0x101d
#define MISSION_ID_AFTER_MISSION_012 0x101e
#define MISSION_ID_AFTER_ENDING 0x101f
#define MISSION_ID_RETIRE_M_001 0x1027
#define MISSION_ID_RETIRE_M_003 0x1028
#define MISSION_ID_RETIRE_M_004 0x1029
#define MISSION_ID_RETIRE_M_005 0x102a
#define MISSION_ID_RETIRE_M_006 0x102b
#define MISSION_ID_RETIRE_M_007 0x102c
#define MISSION_ID_RETIRE_M_008 0x102d
#define MISSION_ID_RETIRE_M_EX1A 0x102e
#define MISSION_ID_RETIRE_M_EX1B 0x102f
#define MISSION_ID_RETIRE_M_009 0x1030
#define MISSION_ID_RETIRE_M_010 0x1031
#define MISSION_ID_RETIRE_M_011 0x1032
#define MISSION_ID_RETIRE_M_012 0x1033
#define MISSION_ID_RETIRE_M_013 0x1034
#define MISSION_ID_GAIN_DEOXYS_TRUST 0x103a
#define MISSION_ID_RESCUE_CELEBI 0x103b
#define MISSION_ID_FIND_MEW_THE_MIRAGE 0x103c
#define MISSION_ID_SHOPTRIAL 0x1040
// The same missions by the number their maps have.
#define MAP_MISSION_ID_DONT_FEAR_FAILURE 0x1
#define MAP_MISSION_ID_ESCORT_THE_PROFESSOR 0x3
#define MAP_MISSION_ID_FALL_CITY_CASE_LOG 0x4
#define MAP_MISSION_ID_GRIMER_OUTBREAK 0x5
#define MAP_MISSION_ID_WHERES_POLITOED 0x6
#define MAP_MISSION_ID_CLEAR_THE_ROCKFALLS 0x7
#define MAP_MISSION_ID_THE_WAYWARD_WANDERER 0x8
#define MAP_MISSION_ID_INVESTIGATE_THE_FACTORY 0x9
#define MAP_MISSION_ID_FIND_THE_AQUAMOLE_PARTS 0xa
#define MAP_MISSION_ID_AQUAMOLE_TO_THE_NORTH 0xb
#define MAP_MISSION_ID_HIDEOUT_INFILTRATION 0xc
#define MAP_MISSION_ID_THE_FIORE_TEMPLE 0xd
// mission ids of the delivery missions
#define DELIVERY_MISSION_FIRST_ID 0x1039
#define DELIVERY_MISSION_LAST_ID 0x103f
// GameData::mDeliveryFlags holds one bit per slot, and the unlocked bits start here
#define DELIVERY_UNLOCKED_SHIFT 8
extern const u32 gExcludedVariableIds[];

struct StoredName {
    /* 0x00 */ u16 mChars[16];
};

struct StoredVariables {
    /* 0x000 */ u32 mValues[0x100];
};

struct StoredSecondaryVariables {
    /* 0x000 */ u32 mValues[0x7b];
};

struct StoredTrialClearFlags {
    /* 0x00 */ u8 mFlags[0x25];
};

struct StoredZukanStates {
    /* 0x00 */ u8 mStates[0xd6];
};

struct StoredDictionaryStates {
    /* 0x00 */ u8 mStates[0x90];
};

struct StoredStatValues {
    /* 0x00 */ u32 mWords[0x2b];
};

struct StoredAssistStats {
    /* 0x00 */ u32 mValues[0x13];
};

struct StoredZukanStats {
    /* 0x00 */ u32 mValues[0xd6];
};

struct StoredMapStats {
    /* 0x00 */ u32 mValues[0x1d];
};

struct PlayStatBytes {
    /* 0x00 */ u8 mUnk_00[0x31];
};

struct StoredPlayStats {
    union {
        u32 mWords[0x13f];
        struct {
            /* 0x000 */ u8 mIsWritten;
            /* 0x001 */ u8 pad_001[0x3];
            /* 0x004 */ StoredStatValues mStatValues;
            /* 0x0b0 */ StoredAssistStats mAssistStats;
            /* 0x0fc */ StoredZukanStats mZukanStats;
            /* 0x454 */ StoredMapStats mMapStats;
            /* 0x4c8 */ PlayStatBytes mUnk_4c8;
            /* 0x4f9 */ u8 pad_4f9[0x3];
        };
    };
};

struct StoredMissionRecord {
    /* 0x0 */ u8 mStatus;
    /* 0x1 */ u8 mIsCompleted;
    /* 0x2 */ u8 pad_2[0x2];
    /* 0x4 */ u32 mUnk_04;
};

struct StoredMissionRecords {
    /* 0x000 */ StoredMissionRecord mRecords[65];
};

struct StoredPartyMember {
    /* 0x00 */ u8 mIsPlayer;
    /* 0x01 */ u8 mRecalled;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ union {
        s16 mPlayerIndex;
        s32 mSpecies;
    };
    /* 0x08 */ u32 mKind;
    /* 0x0c */ union {
        u32 mRideKind;
        u32 mPokemonFlags;
    };
    /* 0x10 */ union {
        StoredStatusValues mStatusValues;
        MemberPosition mPokemonPosition;
    };
    /* 0x1c */ union {
        MemberPosition mPlayerPosition;
        struct {
            s32 mPokemonHeading;
            s32 mUnk_20;
            s32 mUnk_24;
        };
    };
    /* 0x28 */ union {
        u32 mPlayerHeading;
        StoredSpawnIds mSpawnIds;
    };
    /* 0x2c */ union {
        u32 mPlayerId;
        StoredPlayerIndex mPokemonPlayerIndex;
    };
    /* 0x30 */ union {
        u32 mPlayerSpawnId;
        Pokemon *mSourcePokemon;
    };
    /* 0x34 */ u8 mRidden;
    /* 0x35 */ u8 mNotRemovable;
    /* 0x36 */ u8 pad_36[0x2];
    /* 0x38 */ s16 mTalkScriptId;
    /* 0x3a */ u16 mSpawnCharacterId;
    /* 0x3c */ u32 mUnk_3c;
};

struct StoredParty {
    union {
        u32 mWords[0x187];
        struct {
            /* 0x000 */ u8 mIsWritten;
            /* 0x001 */ u8 pad_001[0x1];
            /* 0x002 */ u16 mMemberCount;
            /* 0x004 */ u32 mPositionAndCameraGoal[6];
            /* 0x01c */ StoredPartyMember mMembers[24];
        };
    };
};

struct StoredScriptFields {
    union {
        u32 mWords[0xb];
        struct {
            /* 0x00 */ u8 mIsWritten;
            /* 0x01 */ u8 pad_01[0x3];
            /* 0x04 */ s32 mIdleScriptTimer;
            /* 0x08 */ s32 mIdleScriptDelay;
            /* 0x0c */ s32 mIdleScriptId;
            /* 0x10 */ u8 mCancelsIdleScript;
            /* 0x11 */ u8 pad_11[0x3];
            /* 0x14 */ s32 mDelayedScriptTimer;
            /* 0x18 */ s32 mDelayedScriptId;
            /* 0x1c */ u8 mKeepsCaptureEndScript;
            /* 0x1d */ u8 pad_1d[0x3];
            /* 0x20 */ s32 mCaptureEndScriptId;
            /* 0x24 */ s32 mCaptureBlockScriptId;
            /* 0x28 */ s32 mHelpDoneScriptId;
        };
    };
};

struct StoredSoundSeqs {
    union {
        u32 mWords[4];
        struct {
            /* 0x00 */ u8 mIsWritten;
            /* 0x01 */ u8 mMenuSaveEnabled;
            /* 0x02 */ u8 pad_02[0x2];
            /* 0x04 */ s32 mSoundSeqId;
            /* 0x08 */ s32 mBaseSoundSeqId;
            /* 0x0c */ s32 mOverrideSoundSeqId;
        };
    };
};

struct StoredMissionState {
    union {
        u32 mWords[0x4a];
        struct {
            /* 0x00 */ u8 mIsWritten;
            /* 0x01 */ u8 pad_01[0x3];
            /* 0x04 */ u32 mMissionId;
            /* 0x08 */ u32 mMissionInfoIndex;
            /* 0x0c */ u32 mMapId;
            /* 0x10 */ u8 mIsFreeMode;
            /* 0x11 */ u8 mUnk_11;
            /* 0x12 */ u8 pad_12[0x2];
            /* 0x14 */ u32 mUnk_14;
            /* 0x18 */ u32 mUnk_18;
            /* 0x1c */ u32 mUnk_1c;
            /* 0x20 */ u32 mRestartScriptId;
            /* 0x24 */ u32 mRestartMessageId;
            /* 0x28 */ u32 mVariables[32];
            /* 0xa8 */ u32 mPlayerVariables[32];
        };
    };
};

struct StoredMapObjectRecords {
    union {
        u32 mWords[0x201];
        struct {
            /* 0x000 */ u8 mHasRecords;
            /* 0x001 */ u8 pad_001[0x3];
            /* 0x004 */ CopiedMapObjectRecord mRecords[128];
        };
    };
};

struct StoredMapCharacter {
    /* 00 */ s32 mSpawnId;
    /* 04 */ s32 mCharacterId;
    /* 08 */ Vec3 mPosition;
    /* 14 */ s32 mHeading;
    /* 18 */ u16 mKind;
    /* 1a */ u16 mSpawnCharacterId;
    /* 1c */ u32 mCharacterFlags;
    /* 20 */ s32 mTalkMessageId;
    /* 24 */ s32 mTalkScriptId;
    /* 28 */ s32 mScriptId;
    /* 2c */ ScriptControlState mScriptControlState;
    /* 3c */ StatusValues mKindValue;
};

struct StoredMapState {
    union {
        u32 mWords[0x4a3];
        struct {
            /* 0x0000 */ u8 mIsWritten;
            /* 0x0001 */ u8 mGrayTintOn;
            /* 0x0002 */ u8 pad_0002[0x2];
            /* 0x0004 */ s32 mMapId;
            /* 0x0008 */ s32 mShakePatternId;
            /* 0x000c */ u16 mGrayTintColor;
            /* 0x000e */ u8 pad_000e[0x2];
            /* 0x0010 */ s32 mGeneListSeed;
            /* 0x0014 */ u32 mCharacterCount;
            /* 0x0018 */ StoredMapCharacter mCharacters[64];
            /* 0x1218 */ StoredMapSpecial mSpecialState;
        };
    };
};

struct SaveData {
    /* 0x0000 */ u8 mUnk_0000;
    /* 0x0001 */ u8 mUnk_0001;
    /* 0x0002 */ u8 mUnk_0002;
    /* 0x0003 */ u8 mUnk_0003;
    /* 0x0004 */ u32 mScenarioNameId;
    /* 0x0008 */ u32 mMapNameId;
    /* 0x000c */ u8 mPlayerKind;
    /* 0x000d */ u8 pad_000d[0x1];
    /* 0x000e */ StoredName mName;
    /* 0x002e */ u8 pad_002e[0x2];
    /* 0x0030 */ StoredVariables mVariables;
    /* 0x0430 */ StoredSecondaryVariables mSecondaryVariables;
    /* 0x061c */ StoredTrialClearFlags mTrialClearFlags;
    /* 0x0641 */ u8 mRank;
    /* 0x0642 */ u8 mLevel;
    /* 0x0643 */ u8 pad_0643[0x1];
    /* 0x0644 */ u16 mReviveCount;
    /* 0x0646 */ u16 mHp;
    /* 0x0648 */ u8 mPartnerGauge;
    /* 0x0649 */ u8 mPartnerGaugeFraction;
    /* 0x064a */ u8 mReviveMaxBonus;
    /* 0x064b */ u8 mHpMaxBonus;
    /* 0x064c */ u8 mPokemonMaxBonus;
    /* 0x064d */ u8 pad_064d[0x3];
    /* 0x0650 */ u32 mExperience;
    /* 0x0654 */ StoredZukanStates mZukanStates;
    /* 0x072a */ StoredDictionaryStates mDictionaryStates;
    /* 0x07ba */ u8 pad_07ba[0x2];
    /* 0x07bc */ StoredPlayStats mPlayStats;
    /* 0x0cb8 */ u32 mMapRandomValue;
    /* 0x0cbc */ StoredMissionRecords mMissionRecords;
    /* 0x0ec4 */ StoredParty mParty;
    /* 0x14e0 */ StoredScriptFields mScriptFields;
    /* 0x150c */ StoredSoundSeqs mSoundSeqs;
    /* 0x151c */ StoredMissionState mMissionState;
    /* 0x1644 */ StoredMapObjectRecords mMapObjectRecords;
    /* 0x1e48 */ StoredMapState mMapState;
};

struct BlankMemberState {
    /* 0x00 */ Vec3 mPosition;
    /* 0x0c */ u16 mStatusValues[6];
};

struct DeliveryMissionFile {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 mDataOffset;
    /* 0x14 */ u32 mDataSize;
    /* 0x18 */ s32 mTextsOffset;
};

typedef struct RankRow {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u8 mReviveMax;
    /* 3 */ u8 mPokemonMax;
    /* 4 */ u8 mPartnerGaugeMax;
    /* 5 */ u8 mLevelCap;
    /* 6 */ u8 pad_06[0x6];
} RankRow;

typedef struct LevelRow {
    /* 00 */ u16 mLevel;
    /* 02 */ u16 mHpMax;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mLineLength;
    /* 08 */ u16 mShownLineLength;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u32 mExperience;
} LevelRow;

typedef struct DeliveryMission {
    /* 000 */ char mName[0x50];
    /* 050 */ u32 mTitleId;
    /* 054 */ u32 mTextId;
    /* 058 */ u32 mPlaceId;
    /* 05c */ u16 mClientCharacterIndex;
    /* 05e */ u8 pad_05e[0x2];
    /* 060 */ u32 mClientId;
    /* 064 */ u16 mTitleOffset;
    /* 066 */ u16 mTextOffset;
    /* 068 */ u16 mClientOffset;
    /* 06a */ u8 pad_06a[0x2];
    /* 06c */ u16 mTextBuffer[0x280];
} DeliveryMission;

typedef struct DeliveryMissions {
    /* 0000 */ DeliveryMission mEntries[7];
} DeliveryMissions;

struct CommonData {
    /* 0000 */ u8 mTextSpeed;
    /* 0001 */ u8 mKeyLayout;
    /* 0002 */ s8 mMessageWindowStyle;
    /* 0003 */ u8 mUnk_0003;
    /* 0004 */ s32 mUnk_0004;
    /* 0008 */ u8 mStampState;
    /* 0009 */ u8 mUnlockFlags;
    /* 000a */ u16 mDeliveryFlags;
    /* 000c */ u8 mStampYear;
    /* 000d */ u8 mStampMonth;
    /* 000e */ u8 mStampDay;
    /* 000f */ u8 mStampWeekday;
    /* 0010 */ u32 mRandomPlayerId;
    /* 0014 */ s32 mUnk_0014;
    /* 0018 */ DeliveryMissions mDeliveryMissions;
};

typedef struct GameData : CommonData {
    BOOL IsSaveLoadedWithStatZero();
    GameData();
    ~GameData();
    void AddPendingCountToStat();
    void SetupForMission(s32 missionId);
    void ClearDeliveryMission(s32 missionId);
    void SetupNewGame();
    /* 260c */ SaveData mSaveData;
    /* 56e0 */ u8 mUnk_56e0;
    /* 56e1 */ u8 mUnk_56e1;
    /* 56e2 */ u16 mPlayerCount;
    /* 56e4 */ u16 mLocalPlayerIndex;
    /* 56e6 */ u16 mPlayerRecordIndices[1];
    /* 56e8 */ u16 mPlayerInputIndices[2];
    /* 56ec */ PlayerRecord mPlayerRecords[1];
    /* 60dc */ Party mParties[1];
    /* 741c */ s32 mNextMissionId;
    /* 7420 */ s32 mNextMissionInfoIndex;
    /* 7424 */ s32 mNextMapId;
    /* 7428 */ u8 mNextIsFreeMode;
    /* 7429 */ u8 mUnk_7429;
    /* 742a */ u8 pad_742a[0x2];
    /* 742c */ void *mGlobalFile;
    /* 7430 */ RankRow *mRankTable;
    /* 7434 */ s32 mRankMax;
    /* 7438 */ LevelRow *mLevelTable;
    /* 743c */ s32 mLevelMax;
    /* 7440 */ u8 mSaveDataLoaded;
    /* 7441 */ u8 pad_7441[0x3];
    /* 7444 */ u32 mPendingCount;
    /* 7448 */ s32 mUnk_7448;
    /* 744c */ s32 pad_744c;
    /* 7450 */ TuningValues mTuningValues;
} GameData;

BOOL AreFollowerControlsDone(Party *party);
void RecallFollowers(Party *party, BOOL plainOnly);
void StartFollowerRunsToPosition(Party *party, BOOL paceByDistance);
void ReturnRecalledFollowers(Party *party);
void UpdateParty(Party *party);
void SetMenuStatus(Party *party);
void BuildSaveData(GameData *game, SaveData *save);
void BuildCommonData(GameData *game, CommonData *destination);
void SetCommonData(GameData *game, CommonData *source);
s32 RegisterDeliveryMission(GameData *game, DeliveryMissionFile *file);
BOOL IsDeliveryMissionUnlocked(GameData *game, s32 missionId);
BOOL IsDeliveryMissionNew(GameData *game, s32 missionId);
void SetDeliveryMissionNew(GameData *game, s32 missionId, BOOL isNew);
BOOL HasDeliveryUnlockBit(GameData *game, s32 missionId);
void UnlockDeliveryMission(GameData *game, s32 missionId);
u16 *GetDeliveryMissionTitle(GameData *game, s32 missionId);
u16 *GetDeliveryMissionText(GameData *game, s32 missionId);
u16 *GetDeliveryMissionClient(GameData *game, s32 missionId);
u32 GetDeliveryMissionPlaceId(GameData *game, s32 missionId);
BOOL IsRengerNetUnlocked(GameData *gameData);
void SetRengerNetUnlocked(GameData *gameData, BOOL isUnlocked);
BOOL IsPasswordUnlocked(GameData *gameData);
void SetPasswordUnlocked(GameData *gameData, BOOL isUnlocked);
void GetStampDate(GameData *gameData, u32 *year, s32 *month, u32 *day, s32 *weekday);
void ClearStampState(GameData *gameData);
void SetStampDate(GameData *gameData);
void SetStampSent(GameData *gameData);
BOOL IsStampUndated(GameData *gameData);
BOOL IsStampDated(GameData *gameData);
BOOL IsStampSent(GameData *gameData);
void SetStampStateByPassword(GameData *gameData);
BOOL IsStampStateSet(GameData *gameData);
BOOL IsExcludedVariable(u32 variableId);
void CopyProgressToSaveData(GameData *game, SaveData *save);
void ResetPendingCount(GameData *gameData);
void IncrementPendingCount(GameData *gameData);
void NopTrailPointConstructor(void *point);
Party *ConstructParty(Party *party);
void NopTrailPointDestructor(void *point);
Party *DestructParty(Party *party);
s32 ComputeLineLengthLimit(LevelRow *levelRow);

void CompleteEarlierMissions(PlayerRecord *record, s32 missionId);

s32 FindFlaggedMissionByStatus(PlayerRecord *record);
s32 GetLeadingClearedTrialCount(PlayerRecord *record);
s32 GetFirstUnclearedTrial(PlayerRecord *record);
BOOL IsDictionaryEntryRead(PlayerRecord *record, s32 entry);
BOOL IsDictionaryEntryUnread(PlayerRecord *record, s32 entry);
void SetDictionaryEntryRead(PlayerRecord *record, s32 entry);
void AddDictionaryEntry(PlayerRecord *record, s32 entry);
BOOL IsZukanComplete(PlayerRecord *record);

void NopRecordYakumonoReaction(PlayerRecord *record, s32 yakumonoId);
void NopRecordYakumonoSeen(PlayerRecord *record, s32 yakumonoId);

#include "Save/play_stats.h"

extern PlayStats *gPlayStats;

BOOL IsZukanEntryCaptured(PlayerRecord *record, u32 pokemonNumber);
BOOL IsZukanEntrySeenOnly(PlayerRecord *record, u32 pokemonNumber);

BOOL IsYakumonoReactionSeen(PlayerRecord *record, u32 yakumonoId);
BOOL IsYakumonoEntrySeen(PlayerRecord *record, u32 yakumonoId);

struct MissionProgressRow {
    /* 0x0 */ u32 mProgress;
    /* 0x4 */ s32 mMissionId;
};

struct MissionRequestWords {
    /* 00 */ s32 mWords[4];
};

static inline void CopyNextMission(MissionRequest *request, GameData *gameData) {
    *(MissionRequestWords *) request = *(MissionRequestWords *) &gameData->mNextMissionId;
}

struct DeliveryMissionPaths {
    /* 0x00 */ const char *mPaths[8];
};

extern const DeliveryMissionPaths gDeliveryMissionPaths;

void SetProgressVariable(PlayerRecord *record);
void SyncStatusVariables(PlayerRecord *record);
void RefreshLevelStats(PlayerRecord *record);
LevelRow *GetLevelRowForExperience(PlayerRecord *record);
void AddExperience(PlayerRecord *record, u32 points);
u32 GetLevelExperience(PlayerRecord *record);
u32 GetNextLevelExperience(PlayerRecord *record);
u8 GetLevelCap(PlayerRecord *record);
u32 GetStatMatchedVariable(PlayerRecord *record);
u32 GetMissionProgress(PlayerRecord *record);
void SetPartnerGaugeFraction(PlayerRecord *record, s32 hundredths);
void SetPartnerGauge(PlayerRecord *record, s32 value);
void SetHp(PlayerRecord *record, s32 value);
void SetReviveCount(PlayerRecord *record, s32 value);
void SavePlayerRecord(PlayerRecord *record, SaveData *save);
void CopyPlayerRecordFromSaveData(PlayerRecord *record, SaveData *save);
u32 GetPlayerId(PlayerRecord *record);
void ResetSaveData(GameData *game);
SaveData *GetSaveData(GameData *game);
void ApplySaveData(GameData *game, SaveData *save);
void InitSaveData(SaveData *save);
void InitCommonData(CommonData *commonData);
void LoadDeliveryMissions();
void RefreshAllTotalStats(PlayStats *stats);

extern s32 gMenuKeysEnabled;
