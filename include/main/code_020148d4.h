#pragma once

#include "types.h"

struct Unk02003260A;
struct PokemonMemberRecord;
struct PlayerMemberRecord;
struct Party;
struct PokemonDataEntry;

class Map;

void MoveMemberToIndex(Party *party, Unk02003260A *character, s32 targetIndex);
void RemoveMemberCharacter(Party *party, Unk02003260A *character);
void RemoveMemberAt(Party *party, u32 index);
s32 AddPlayerCharacter(Party *party, Unk02003260A *character, s32 index);
s32 InsertPokemonMember(Party *party, PokemonMemberRecord *source, u16 tag, s32 index);
s32 CountRemovableMembers(Party *party);
void SetCharacterRemovable(Party *party, Unk02003260A *character, s32 enabled);
void SetMemberRemovable(Party *party, s32 index, s32 removable);
s32 IsRemovableCharacter(Party *party, Unk02003260A *character);
s32 IsRemovableMember(Party *party, u32 index);
s32 GetPokemonSpeciesId(Unk02003260A *pokemon);
s32 CountPokemonTowardLimit(Party *party);
s32 CountPokemonMembers(Party *party);
s32 GetPokemonMemberLimit(Party *party);

struct Unk020f398cC;

typedef struct PokemonDataTable {
    Unk020f398cC *func_ov002_0210612c(s32 b);
    /* 00 */ PokemonDataEntry *mEntries;
    /* 04 */ void *mPokemonCsv;
    /* 08 */ u8 *mTypeLines;
    /* 0c */ void *mExperienceData;
} PokemonDataTable;

extern PokemonDataTable *gPokemonDataTable;

class UnkStruct_02007bc4;

// mKind values of a party member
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

struct MemberPosition {
    /* 0x00 */ Vec3 mVec;
};

struct PokemonMemberRecord {
    /* 0x00 */ s32 mSpecies;
    /* 0x04 */ s32 mKind;
    /* 0x08 */ s32 mPokemonFlags;
    /* 0x0c */ MemberPosition mPosition;
    /* 0x18 */ s32 mHeading;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s16 mSpawnMapId;
    /* 0x26 */ s16 mSpawnId;
    /* 0x28 */ s16 mPlayerIndex;
    /* 0x2a */ u8 mUnk_2a;
    /* 0x2b */ u8 pad_2b;
    /* 0x2c */ s32 mUnk_2c;
};

struct Unk020175a8B {
    /* 0x00 */ u16 mUnk_00[6];
};

struct Unk020175a8C {
    union {
        /* 0x00 */ s32 mPlayerType;
        /* 0x00 */ s16 mUnk_00s[2];
    };
    /* 0x04 */ s32 mSpawnId;
};

struct PlayerMemberRecord {
    /* 0x00 */ s16 mPlayerIndex;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ s32 mPlayerKind;
    /* 0x08 */ s32 mRideKind;
    /* 0x0c */ Unk020175a8B mUnk_0c;
    /* 0x18 */ MemberPosition mPosition;
    /* 0x24 */ s32 mHeading;
    /* 0x28 */ Unk020175a8C mIds;
};

union MemberRecord {
    /* 0x00 */ PokemonMemberRecord mPokemon;
    /* 0x00 */ PlayerMemberRecord mUnk_00B;
};

struct PartyCharacterHandle {
    /* 0x00 */ UnkStruct_02007bc4 *mObject;
    /* 0x04 */ u32 mSerial;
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
    /* 0x04 */ PartyCharacterHandle mCharacter;
    /* 0x0c */ s16 mTalkScriptId;
    /* 0x0e */ u16 mCharacterId;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ TrailTarget mTrailTarget;
    /* 0x30 */ u8 mGroundBound;
    /* 0x31 */ u8 mRecalled;
    /* 0x32 */ u8 mSnapToHead;
    /* 0x34 */ MemberData mData;
};

struct Party {
    void SkipMemberAhead(s32 b);
    Vec3 GetMemberSkipPosition(s32 b);
    BOOL CanMemberSkipAhead(s32 b);
    BOOL IsMemberTrailClear(s32 b);
    s32 GetFlyingTrailPosition(s32 b, Vec3 *c);
    s32 GetGroundTrailPosition(s32 b, Vec3 *c);
    void CutTrailLoops();
    s32 InsertPlayerMember(PlayerMemberRecord *b, u16 c, s32 d);
    void AssignMemberIndices();
    /* 0x00 */ u32 mPlayerIndex;
    /* 0x04 */ Vec3 mPosition;
    /* 0x10 */ Vec3 mCameraGoal;
    /* 0x1c */ s32 mSpacing;
    /* 0x20 */ u32 mMemberCount;
    /* 0x24 */ PartyMember mMembers[24];
    /* 0x9e4 */ s32 mUpdateFrames;
    /* 0x9e8 */ s32 mStillFrames;
    /* 0x9ec */ s32 mPrevPixelX;
    /* 0x9f0 */ s32 mPrevPixelY;
    /* 0x9f4 */ s32 mPrevPixelZ;
    /* 0x9f8 */ s16 mTrailHeadIndex;
    /* 0x9fa */ s16 mTrailTailIndex;
    /* 0x9fc */ s32 mTrailSerial;
    /* 0xa00 */ TrailPoint mTrail[TRAIL_LENGTH];
    /* 0x1300 */ s8 mTrailLinks[TRAIL_LENGTH];
};

s32 IsExtraPokemonMember(Party *party, u32 index);
BOOL IsPartnerMember(Party *party, u32 index);

void UpdateFollowSpacing(Party *party);
void UpdateTrailTargets(Party *party);
s32 GetFlyingSidePosition(Party *party, s32 member, Vec3 *output);
s32 GetGroundSidePosition(Party *party, s32 member, Vec3 *output);
// member index of the place behind the last member
#define FOLLOW_MEMBER_REAR 255
s32 GetFollowPosition(Party *party, s32 member, Vec3 *output, u8 d, u8 groundBound, u8 sideStep);
void ResetTrail(Party *party);
s32 GetTrailLength(Party *party);
void AddTrailPoint(Party *party, Vec3 *position, s32 jumping, s32 onLadder, u8 e);
void ClearPartyRide(Party *party);
s32 GetPartyRideKind(Party *party);
void SetPartyRideKind(Party *party, s32 rideKind);

s32 FindExtraPokemonIndex(Party *party);
s32 FindPartnerIndex(Party *party);

void ClampStillFrames(Party *party);

s32 FindMemberIndex(Party *party, Unk02003260A *character);

UnkStruct_02007bc4 *GetPlayerCharacter(Party *party);
UnkStruct_02007bc4 *GetMemberCharacter(Party *party, u32 index);

#include "main/code_02040018.h"

void ReleasePartyCharacter(Party *party, u32 index);
Unk02003260A *SpawnPartyCharacter(Party *party, s32 index, Map *map);
void SetPartyPosition(Party *party, Vec3 *position, s32 angle);
void ReturnRecalledMember(PartyMember *member, Vec3 *position);
void RecallMember(PartyMember *member);
void ReleaseMemberCharacter(PartyMember *member);
void SaveMemberState(PartyMember *member);
void NopPartyMember(PartyMember *member);
UnkStruct_02007bc4 *SpawnMemberCharacter(PartyMember *member, Map *map);

#include "main/code_02003260.h"

struct Unk02017fd0 {
    /* 0x00 */ u32 mKind;
    /* 0x04 */ CharacterHandle mCharacter;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mTrailPoint;
    /* 0x18 */ u8 pad_18[4];
    /* 0x1c */ u8 mHasTrailPosition;
    /* 0x1d */ u8 pad_1d[3];
    /* 0x20 */ u32 mTrailHeadDistance;
    /* 0x24 */ u32 mTrailPosX;
    /* 0x28 */ u32 mTrailPosY;
    /* 0x2c */ u32 mTrailPosZ;
    /* 0x30 */ u8 mUnk_30;
    /* 0x31 */ u8 mRecalled;
    /* 0x32 */ u8 mSnapToHead;
};

void ResetPartyMember(Unk02017fd0 *member);

struct SaveData;
struct GameData;

struct TuningValues {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ u8 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mDefaultSpecies;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ s32 mSpeedRate;
};

struct Unk0201800cB {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ MemberPosition mUnk_10;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ s16 mUnk_28;
    /* 0x2a */ s16 mUnk_2a;
    /* 0x2c */ s16 mUnk_2c;
    /* 0x2e */ u8 mUnk_2e;
    /* 0x30 */ s32 mUnk_30;
    /* 0x34 */ u8 mUnk_34;
    /* 0x35 */ u8 mUnk_35;
    /* 0x36 */ s16 mUnk_36;
    /* 0x38 */ s16 mUnk_38;
    /* 0x3a */ u16 mUnk_3a;
    /* 0x3c */ s32 mUnk_3c;
};

struct Unk0201800cC {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ s16 mUnk_04;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ Unk020175a8B mUnk_10;
    /* 0x1c */ MemberPosition mUnk_1c;
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ Unk020175a8C mUnk_2c;
    /* 0x34 */ u8 pad_34[0xc];
};

struct Unk0201800cE {
    /* 0x000 */ u8 pad_000[0xec4];
    /* 0xec4 */ u8 mUnk_ec4;
    /* 0xec5 */ u8 pad_ec5;
    /* 0xec6 */ u16 mUnk_ec6;
    /* 0xec8 */ Vec3 mUnk_ec8;
    /* 0xed4 */ Vec3 mUnk_ed4;
    union {
        /* 0xee0 */ Unk0201800cB mUnk_ee0[24];
        /* 0xee0 */ Unk0201800cC mUnk_ee0B[24];
    };
};

struct Unk0201800cD {
    Unk0201800cD() {}
    ~Unk0201800cD() {}
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
};

void SetLocalRecordIndex(GameData *game);
void InitTuningValues(u8 *values);
void SetupStartAtMission1012(GameData *game);
void SetupStartAtMission1011(GameData *game);
void SetupStartAtMission1010(GameData *game);
void UpdatePartyAndPlayFrames(Party *party);
void DetachPartyFromSpawns(Party *party);
void CopyPartyFromSaveData(Party *party, SaveData *view);

void SaveParty(Party *party, SaveData *save);
void SetupStartMembers(Party *party, s32 withPartner);
void InitParty(Party *party, s32 playerIndex);

#include "main/code_020b0820.h"

struct PlayerRecord;
struct Unk020f4fc8C;
struct Unk020f4fc8D;

void SetZukanEntryCaptured(PlayerRecord *record, s32 entry);
void SetZukanEntrySeen(PlayerRecord *record, s32 entry);
void ClearZukanEntry(PlayerRecord *record, s32 entry);
s32 CountObtainedItemsOfKind(PlayerRecord *record, s32 kind);
BOOL IsItemObtained(PlayerRecord *record, s32 itemId);
BOOL IsItemUnobtained(PlayerRecord *record, s32 itemId);
void SetItemObtained(PlayerRecord *record, s32 itemId);
void ClearItemObtained(PlayerRecord *record, s32 itemId);

typedef struct ItemParam {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mKind;
    /* 08 */ s32 mUnk_08;
    /* 0c */ Unk020f4fc8D *mUnk_0c;
    /* 10 */ u8 pad_10[0x2];
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u32 mSecondaryVariableId;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x4];
} ItemParam;

typedef struct ItemTable {
    /* 00 */ s32 mIdLimit;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mFile;
    /* 0c */ Unk020f4fc8C *mFlagData;
    /* 10 */ ItemParam *mParams;
} ItemTable;

struct Unk020194b0B {
    /* 0x0 */ u8 mUnk_00;
    /* 0x1 */ u8 mIsCompleted;
    /* 0x2 */ u8 pad_2[0x2];
    /* 0x4 */ u32 mUnk_04;
};

struct PlayerRecord {
    void UpdateZukanAllCapturedFlag();
    u32 GetItemFlag(u32 b);
    void SetItemFlag(u32 b, u32 c);
    /* 0x000 */ u8 mPlayerKind;
    /* 0x001 */ u8 pad_001[0x1];
    /* 0x002 */ u16 mName;
    /* 0x004 */ u16 mUnk_004[0xf];
    /* 0x022 */ u8 pad_022[0x2];
    /* 0x024 */ u32 mVariables[0x100];
    /* 0x424 */ u32 mUnk_424[0x7b];
    /* 0x610 */ u8 mTrialClearFlags[0x25];
    /* 0x635 */ u8 mUnk_635[0xd6];
    /* 0x70b */ u8 mUnk_70b[0x31];
    /* 0x73c */ u8 mUnk_73c[0x90];
    /* 0x7cc */ Unk020194b0B mMissionRecords[0x41];
    /* 0x9d4 */ s32 mExperience;
    /* 0x9d8 */ u16 mRank;
    /* 0x9da */ u16 mLevel;
    /* 0x9dc */ u8 mPartnerGauge;
    /* 0x9dd */ u8 mPartnerGaugeFraction;
    /* 0x9de */ u8 mReviveMaxBonus;
    /* 0x9df */ u8 mUnk_9df;
    /* 0x9e0 */ u8 mUnk_9e0;
    /* 0x9e1 */ u8 mPartnerGaugeMax;
    /* 0x9e2 */ u16 mReviveCount;
    /* 0x9e4 */ u16 mHp;
    /* 0x9e6 */ u16 mUnk_9e6;
    /* 0x9e8 */ u16 mLineLengthLimit;
    /* 0x9ea */ u16 mReviveMax;
    /* 0x9ec */ u16 mHpMax;
    /* 0x9ee */ u16 mUnk_9ee;
};

u32 func_020194f4(PlayerRecord *a);

#include "main/code_02095958.h"

struct MenuMgr;

// mission ids of the delivery missions
#define DELIVERY_MISSION_FIRST_ID 0x1039
#define DELIVERY_MISSION_LAST_ID 0x103f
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

struct Unk02014c24H {
    /* 0x00 */ u32 mUnk_00[0x2b];
};

struct Unk02014c24I {
    /* 0x00 */ u32 mUnk_00[0x13];
};

struct StoredZukanStats {
    /* 0x00 */ u32 mUnk_00[0xd6];
};

struct Unk02014c24K {
    /* 0x00 */ u32 mUnk_00[0x1d];
};

struct Unk02014c24L {
    /* 0x00 */ u8 mUnk_00[0x31];
};

struct StoredPlayStats {
    union {
        u32 mUnk_raw[0x13f];
        struct {
            /* 0x000 */ u8 mIsWritten;
            /* 0x001 */ u8 pad_001[0x3];
            /* 0x004 */ Unk02014c24H mUnk_004;
            /* 0x0b0 */ Unk02014c24I mUnk_0b0;
            /* 0x0fc */ StoredZukanStats mZukanStats;
            /* 0x454 */ Unk02014c24K mUnk_454;
            /* 0x4c8 */ Unk02014c24L mUnk_4c8;
            /* 0x4f9 */ u8 pad_4f9[0x3];
        };
    };
};

struct Unk02014c24N {
    /* 0x0 */ u8 mUnk_00;
    /* 0x1 */ u8 mUnk_01;
    /* 0x2 */ u8 pad_2[0x2];
    /* 0x4 */ u32 mUnk_04;
};

struct StoredMissionRecords {
    /* 0x000 */ Unk02014c24N mRecords[65];
};

struct Unk02014c24W {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ union {
        s16 mUnk_04;
        s32 mUnk_04w;
    };
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ union {
        Unk020175a8B mUnk_10;
        MemberPosition mUnk_10D;
    };
    /* 0x1c */ MemberPosition mUnk_1c;
    /* 0x28 */ union {
        u32 mUnk_28;
        StoredSpawnIds mUnk_28b;
    };
    /* 0x2c */ union {
        u32 mUnk_2c;
        StoredPlayerIndex mUnk_2cb;
    };
    /* 0x30 */ u32 mUnk_30;
    /* 0x34 */ u8 mUnk_34;
    /* 0x35 */ u8 mUnk_35;
    /* 0x36 */ u8 pad_36[0x2];
    /* 0x38 */ s16 mUnk_38;
    /* 0x3a */ u16 mUnk_3a;
    /* 0x3c */ u32 mUnk_3c;
};

struct StoredParty {
    union {
        u32 mUnk_raw[0x187];
        struct {
            /* 0x000 */ u8 pad_rows[0x1c];
            /* 0x01c */ Unk02014c24W mUnk_rows[24];
        };
        struct {
            /* 0x000 */ u8 mIsWritten;
            /* 0x001 */ u8 pad_001[0x1];
            /* 0x002 */ u16 mMemberCount;
            /* 0x004 */ u32 mUnk_004[6];
            /* 0x01c */ u8 mUnk_01c;
            /* 0x01d */ u8 mUnk_01d;
            /* 0x01e */ u8 pad_01e[0x2];
            /* 0x020 */ u16 mUnk_020;
            /* 0x022 */ u8 pad_022[0x2];
            /* 0x024 */ u32 mUnk_024;
            /* 0x028 */ u32 mUnk_028;
            /* 0x02c */ u16 mUnk_02c;
            /* 0x02e */ u16 mUnk_02e;
            /* 0x030 */ u16 mUnk_030;
            /* 0x032 */ u16 mUnk_032;
            /* 0x034 */ u16 mUnk_034;
            /* 0x036 */ u16 mUnk_036;
            /* 0x038 */ u32 mUnk_038;
            /* 0x03c */ u32 mUnk_03c;
            /* 0x040 */ u32 mUnk_040;
            /* 0x044 */ u32 mUnk_044;
            /* 0x048 */ u32 mUnk_048;
            /* 0x04c */ u8 pad_04c[0x8];
            /* 0x054 */ u16 mUnk_054;
            /* 0x056 */ u16 mUnk_056;
            /* 0x058 */ u32 mUnk_058;
            /* 0x05c */ u8 mUnk_05c;
            /* 0x05d */ u8 mUnk_05d;
            /* 0x05e */ u8 pad_05e[0x2];
            /* 0x060 */ u32 mUnk_060;
            /* 0x064 */ u32 mUnk_064;
            /* 0x068 */ u32 mUnk_068;
            /* 0x06c */ u32 mUnk_06c;
            /* 0x070 */ u32 mUnk_070;
            /* 0x074 */ u32 mUnk_074;
            /* 0x078 */ u32 mUnk_078;
            /* 0x07c */ u32 mUnk_07c;
            /* 0x080 */ u32 mUnk_080;
            /* 0x084 */ s16 mUnk_084;
            /* 0x086 */ s16 mUnk_086;
            /* 0x088 */ u16 mUnk_088;
            /* 0x08a */ u8 pad_08a[0x2];
            /* 0x08c */ u32 mUnk_08c;
            /* 0x090 */ u8 mUnk_090;
            /* 0x091 */ u8 mUnk_091;
            /* 0x092 */ u8 pad_092[0x2];
            /* 0x094 */ u16 mUnk_094;
            /* 0x096 */ u16 mUnk_096;
            /* 0x098 */ u32 mUnk_098;
            /* 0x09c */ u8 pad_09c[0x580];
        };
    };
};

struct Unk02014c24Q {
    union {
        u32 mUnk_raw[0xb];
        struct {
            /* 0x00 */ u8 mUnk_00;
        };
    };
};

struct StoredSoundSeqs {
    union {
        u32 mUnk_raw[4];
        struct {
            /* 0x00 */ u8 mIsWritten;
            /* 0x01 */ u8 mUnk_01;
            /* 0x02 */ u8 pad_02[0x2];
            /* 0x04 */ s32 mSoundSeqId;
            /* 0x08 */ s32 mBaseSoundSeqId;
            /* 0x0c */ s32 mOverrideSoundSeqId;
        };
    };
};

struct StoredMissionState {
    union {
        u32 mUnk_raw[0x4a];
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
            /* 0xa8 */ u32 mUnk_a8[32];
        };
    };
};

struct StoredMapObjectRecords {
    union {
        u32 mUnk_raw[0x201];
        struct {
            /* 0x000 */ u8 mHasRecords;
            /* 0x001 */ u8 pad_001[0x3];
            /* 0x004 */ CopiedMapObjectRecord mUnk_004[128];
        };
    };
};

struct StoredMapState {
    union {
        u32 mUnk_raw[0x4a3];
        struct {
            /* 0x0000 */ u8 mIsWritten;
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
    /* 0x14e0 */ Unk02014c24Q mUnk_14e0;
    /* 0x150c */ StoredSoundSeqs mSoundSeqs;
    /* 0x151c */ StoredMissionState mMissionState;
    /* 0x1644 */ StoredMapObjectRecords mMapObjectRecords;
    /* 0x1e48 */ StoredMapState mMapState;
};

struct Unk02014de0A {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u16 mUnk_0c[6];
};

struct Unk02014908 {
    /* 0x00 */ u8 pad_00[0x6];
    /* 0x06 */ u16 mUnk_06;
};

struct DeliveryMissionFile {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 mDataOffset;
    /* 0x14 */ u32 mDataSize;
    /* 0x18 */ s32 mTextsOffset;
};

typedef struct LevelRow {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mHpMax;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mLineLength;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u32 mExperience;
} LevelRow;

typedef struct DeliveryMission {
    /* 000 */ s8 mName;
    /* 001 */ u8 pad_001[0x4f];
    /* 050 */ u32 mTitleId;
    /* 054 */ u32 mTextId;
    /* 058 */ u32 mPlaceId;
    /* 05c */ u16 mUnk_05c;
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

typedef struct GameData {
    s32 func_020148d4();
    GameData *Release();
    GameData *Init();
    void AddPendingCountToStat();
    void SetupForMission(s32 b);
    void ClearDeliveryMission(s32 b);
    void SetupNewGame();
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
    /* 260c */ SaveData mUnk_260c;
    /* 56e0 */ u8 mUnk_56e0;
    /* 56e1 */ u8 mUnk_56e1;
    /* 56e2 */ u16 mPlayerCount;
    /* 56e4 */ u16 mLocalPlayerIndex;
    /* 56e6 */ u16 mPlayerRecordIndices[1];
    /* 56e8 */ u16 mPlayerInputIndices;
    /* 56ea */ u8 pad_56ea[0x2];
    /* 56ec */ PlayerRecord mPlayerRecords[1];
    /* 60dc */ Party mParties[1];
    /* 741c */ s32 mNextMissionId;
    /* 7420 */ s32 mNextMissionInfoIndex;
    /* 7424 */ s32 mNextMapId;
    /* 7428 */ u8 mNextIsFreeMode;
    /* 7429 */ u8 mUnk_7429;
    /* 742a */ u8 pad_742a[0x2];
    /* 742c */ void *mGlobalFile;
    /* 7430 */ u8 *mRankTable;
    /* 7434 */ s32 mRankMax;
    /* 7438 */ LevelRow *mLevelTable;
    /* 743c */ s32 mLevelMax;
    /* 7440 */ u8 mSaveDataLoaded;
    /* 7441 */ u8 pad_7441[0x3];
    /* 7444 */ u32 mPendingCount;
    /* 7448 */ s32 mUnk_7448;
    /* 744c */ s32 mUnk_744c;
    /* 7450 */ u8 mUnk_7450[0x10];
    /* 7460 */ s32 mUnk_7460;
    /* 7464 */ s32 mUnk_7464;
    /* 7468 */ u8 mUnk_7468;
    /* 7469 */ u8 pad_7469[0x7];
    /* 7470 */ s32 mDefaultSpecies;
    /* 7474 */ u8 pad_7474[0x4];
    /* 7478 */ s32 mSpeedRate;
} GameData;

s32 AreFollowerControlsDone(Party *party);
void RecallFollowers(Party *party, s32 plainOnly);
void StartFollowerRunsToPosition(Party *party, s32 paceByDistance);
void ReturnRecalledFollowers(Party *party);
void UpdateParty(Party *party);
void SetMenuStatus(Party *party);
void BuildSaveData(GameData *game, SaveData *save);
void BuildCommonData(GameData *game, GameData *destination);
void SetCommonData(GameData *game, GameData *source);
s32 RegisterDeliveryMission(GameData *game, DeliveryMissionFile *file);
s32 IsDeliveryMissionUnlocked(GameData *game, s32 missionId);
s32 IsDeliveryMissionNew(GameData *game, s32 missionId);
void SetDeliveryMissionNew(GameData *game, s32 missionId, s32 isNew);
s32 HasDeliveryUnlockBit(GameData *game, s32 missionId);
void UnlockDeliveryMission(GameData *game, s32 missionId);
u16 *GetDeliveryMissionTitle(GameData *a, s32 b);
u16 *GetDeliveryMissionText(GameData *a, s32 b);
u16 *GetDeliveryMissionClient(GameData *a, s32 b);
u32 GetDeliveryMissionPlaceId(GameData *a, s32 b);
s32 IsRengerNetUnlocked(GameData *a);
void SetRengerNetUnlocked(GameData *a, s32 b);
s32 IsPasswordUnlocked(GameData *a);
void SetPasswordUnlocked(GameData *a, s32 b);
void GetStampDate(GameData *a, u32 *b, s32 *c, u32 *d, s32 *e);
void ClearStampState(GameData *a);
void SetStampDate(GameData *a);
void SetStampSent(GameData *a);
s32 IsStampUndated(GameData *a);
s32 IsStampDated(GameData *a);
s32 IsStampSent(GameData *a);
void SetStampStateByPassword(GameData *a);
s32 IsStampStateSet(GameData *a);
s32 IsExcludedVariable(u32 variableId);
void CopyProgressToSaveData(GameData *game, SaveData *save);
void ResetPendingCount(GameData *gameData);
void IncrementPendingCount(GameData *gameData);
void NopTrailPointConstructor(void *a);
Party *ConstructParty(Party *party);
void NopTrailPointDestructor(void *a);
Party *DestructParty(Party *party);
s32 ComputeLineLengthLimit(LevelRow *a);

void func_02018864(PlayerRecord *a, s32 b);

s32 func_02018fcc(PlayerRecord *a);
s32 GetLeadingClearedTrialCount(PlayerRecord *a);
s32 GetFirstUnclearedTrial(PlayerRecord *a);
s32 func_020190dc(PlayerRecord *a, s32 b);
s32 func_02019100(PlayerRecord *a, s32 b);
void func_02019124(PlayerRecord *a, s32 b);
void func_02019144(PlayerRecord *a, s32 b);
u32 func_02019164(PlayerRecord *a);

void func_02019210(PlayerRecord *a, s32 b);
void func_02019214(PlayerRecord *a, s32 b);

#include "main/code_0201a5c8.h"

struct Unk02019218 {
    /* 0x000 */ u8 pad_000[0x635];
    /* 0x635 */ u8 mUnk_635[1];
};

extern PlayStats *gPlayStats;

s32 IsZukanEntryCaptured(PlayerRecord *record, u32 pokemonNumber);
s32 IsZukanEntrySeenOnly(PlayerRecord *record, u32 pokemonNumber);

s32 IsYakumonoReactionSeen(PlayerRecord *a, u32 b);
s32 IsYakumonoEntrySeen(PlayerRecord *a, u32 b);

struct PlayStats;

struct MissionProgressRow {
    /* 0x0 */ u32 mProgress;
    /* 0x4 */ s32 mMissionId;
};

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
u32 func_02019824(PlayerRecord *record);
u32 GetMissionProgress(PlayerRecord *record);
void SetPartnerGaugeFraction(PlayerRecord *record, s32 hundredths);
void SetPartnerGauge(PlayerRecord *record, s32 value);
void SetHp(PlayerRecord *record, s32 value);
void SetReviveCount(PlayerRecord *record, s32 value);
void SavePlayerRecord(PlayerRecord *record, SaveData *save);
void LoadPlayerRecord(PlayerRecord *record, SaveData *save);
u32 GetPlayerType(PlayerRecord *record);
void ResetSaveData(GameData *game);
SaveData *GetSaveData(GameData *game);
void ApplySaveData(GameData *game, SaveData *save);
void InitSaveData(SaveData *save);
void InitCommonData(GameData *game);
void LoadDeliveryMissions();
void RefreshAllTotalStats(PlayStats *stats);
