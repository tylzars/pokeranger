#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_02014158.h"

struct Unk02003260A;
class Map;
struct Unk02003260D;
struct YakuMessageEntry;
struct MapEventEntry;
struct CharacterSpawn;
struct PlayerData;
struct AreaTrigger;
struct Unk020f18b4C;
struct MissionInfo;

struct Unk02012ef4E {
    Unk02012ef4E();
    /* 0x00 */ u8 mUnk_00[0x34];
};

struct Unk02012ef4F : public Vec3 {
    Unk02012ef4F() {
        x = y = z = 0;
    }
};

extern PlayerData *gPlayerData;

typedef struct Unk020f18b4B {
    /* 00 */ MissionInfo *mMissionInfo;
    /* 04 */ MapEventEntry *mMapEvents;
    /* 08 */ YakuMessageEntry *mYakuMessages;
    /* 0c */ u8 pad_0c[0x8];
    /* 14 */ Unk020f18b4C *mPointList;
    /* 18 */ AreaTrigger *mEventList;
    /* 1c */ CharacterSpawn *mNpcList;
    /* 20 */ NpcParams *mNpcParams;
    /* 24 */ u8 mUnk_24[0x4];
    /* 28 */ u16 mEventCount;
    /* 2a */ u16 mMapEventCount;
    /* 2c */ u16 mYakuMessageCount;
    /* 2e */ u16 mNpcCount;
} Unk020f18b4B;

struct PlayerMotion {
    /* 0x00 */ s32 mDescIndex;
    /* 0x04 */ s32 mOccasionalMotion;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mRidingDescIndex;
    /* 0x10 */ s32 mFallbackMotion;
    /* 0x14 */ u16 mDirectionModes[6];
    /* 0x20 */ s32 mRidePokemonDescIndex;
    /* 0x24 */ u16 mRidePokemonDirectionMode;
};

struct PlayerIdCharacter {
    /* 0x00 */ s32 mPlayerId;
    /* 0x04 */ s32 mCharacterIndex;
};

struct PlayerStateFlags {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u8 mFlags[16];
};

extern const PlayerStateFlags gPlayerStateFlags[];

BOOL func_02013f6c(UnkStruct_02007bc4 *character);
s32 func_02013fdc(UnkStruct_02007bc4 *a);
s32 func_02014038(UnkStruct_02007bc4 *a);

#include "main/code_020027b8.h"

struct Unk0201233cE {
    MapFgmHandle mUnk_00[2];
};

BOOL ShouldSkipUpdate(UnkStruct_02007bc4 *character);
void KeepPlayerHeldInput(UnkStruct_02007bc4 *character);
void IgnorePlayerHeldInput(UnkStruct_02007bc4 *character);
s32 func_02013f80(UnkStruct_02007bc4 *character);

#include "main/code_02003260.h"

struct Unk020140ac {
    /* 0x000 */ u8 pad_000[0x3cc];
    /* 0x3cc */ s32 mCharacterHeading;
    /* 0x3d0 */ u8 pad_3d0[0x48];
    /* 0x418 */ u32 mCharacterFlags;
    /* 0x41c */ u8 pad_41c[0x278];
    /* 0x694 */ u8 mUnk_694;
    /* 0x695 */ u8 pad_695[0x13];
    /* 0x6a8 */ s32 mUnk_6a8;
};

void SetCharacterHeading(Unk02003260A *character, s32 heading);

#include "main/code_02002398.h"

class Player : public Character {
public:
    virtual ~Player();
    virtual s32 GetCharacterKind();
    virtual s32 GetCharacterId();
    virtual s32 GetNoInKind();
    virtual s32 GetPlayerKind();
    virtual s32 GetSpawnId();
    virtual s32 GetSpeciesNo();
    virtual s32 GetCharacterPartyIndex();
    virtual void SetCharacterPartyIndex(s32 a);
    virtual s32 TryEnterState(s32 a);
    virtual s32 TryStartTalkOrScript(s32 a);
    virtual void func_020023b8();
    virtual s32 IsControlDone();
    virtual void SetAnimUpdatesEnabled(s32 a);
    virtual ObjDescEntry **GetObjDescs();
    virtual s32 HasMapIcon();
    virtual void UpdateMoveInput();
    virtual void func_0200465c();
    virtual void UpdateAnim();
    virtual void DrawCharacter();
    virtual Vec3 func_02002434();
    virtual void SetPosition(Vec3 *a);
    virtual void SetPositionCoords(s32 a, s32 b, s32 c);
    virtual void ApplyHitArea(HitArea *a);
    virtual void func_020024b0();
    virtual s32 StopAndEnterState11(s32 a, s32 b);
    virtual s32 RequestSpawnMapChange(s32 a);
    virtual s32 HoldInState13();
    virtual s32 StopAndEnterState14();
    virtual s32 EndStateHoldAndRemove(Character *a);
    virtual s32 EndStateHold(Character *a);
    virtual s32 StopAndEnterState17();
    virtual s32 StartLaunchToward(Vec3 *a);
    virtual void StartCaptureReaction();
    virtual void StopCaptureReaction(s32 a);
    virtual void SetMemberIndex(s32 a);
    virtual s32 IsBusy();
    virtual void func_v2(CollCommon *a);
    virtual void UpdateTouchArea();
    virtual s32 TryTouch(s32 a, s32 b);

    Player(Unk02003260D *b, Map *c);

    /* 480 */ s32 mListHead;
    /* 484 */ s32 mNextCharacter;
    /* 488 */ s32 mPrevCharacter;
    /* 48c */ s32 mKind;
    /* 490 */ PlayerPad mPlayerPad;
    /* 4d4 */ Unk02012ef4E mShadow;
    /* 508 */ MapFgmHandle mFgmHandles[2];
    /* 548 */ s32 mUnk_548;
    /* 54c */ s32 mUnk_54c;
    /* 550 */ CharacterTableRow *mCharacterData;
    /* 554 */ NpcParams *mPlayerIdOrData;
    /* 558 */ s16 mPartyIndex;
    /* 55a */ s16 mCharacterId;
    /* 55c */ s16 mUnk_55c;
    /* 55e */ u16 mUnk_55e;
    /* 560 */ s32 mSpawnId;
    /* 564 */ u8 mUnk_564;
    /* 565 */ u8 mUnk_565;
    /* 566 */ u8 mUnk_566;
    /* 567 */ u8 mUnk_567[0xd];
    /* 574 */ ObjDescEntry *mObjDescs[31];
    /* 5f0 */ s32 mState;
    /* 5f4 */ u16 mUnk_5f4;
    /* 5f6 */ u16 mUnk_5f6;
    /* 5f8 */ u16 mUnk_5f8;
    /* 5fa */ u16 mUnk_5fa;
    /* 5fc */ u16 mUnk_5fc;
    /* 5fe */ u16 mUnk_5fe;
    /* 600 */ u8 mUnk_600;
    /* 601 */ u8 mUnk_601;
    /* 602 */ u8 mUnk_602[0x2];
    /* 604 */ s32 mUnk_604;
    /* 608 */ u16 mUnk_608;
    /* 60a */ s16 mUnk_60a;
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mUnk_60d;
    /* 60e */ u8 mUnk_60e;
    /* 60f */ u8 mUnk_60f;
    /* 610 */ u16 mUnk_610;
    /* 612 */ u8 mUnk_612;
    /* 613 */ u8 mUnk_613;
    /* 614 */ u8 mUnk_614;
    /* 615 */ u8 mUnk_615;
    /* 616 */ u8 mUnk_616;
    /* 617 */ u8 mUnk_617;
    /* 618 */ u16 mUnk_618;
    /* 61a */ u16 mNoHitTimer;
    /* 61c */ s32 mUnk_61c;
    /* 620 */ s32 mUnk_620;
    /* 624 */ s32 mUnk_624;
    /* 628 */ s32 mUnk_628;
    /* 62c */ PlayerParams *mUnk_62c;
    /* 630 */ s32 mUnk_630;
    /* 634 */ s32 mUnk_634;
    /* 638 */ s32 mUnk_638;
    /* 63c */ s32 mUnk_63c;
    /* 640 */ s32 mUnk_640;
    /* 644 */ s32 mUnk_644;
    /* 648 */ s32 mUnk_648;
    /* 64c */ s32 mUnk_64c;
    /* 650 */ Unk02012ef4F mUnk_650;
    /* 65c */ s32 mUnk_65c;
    /* 660 */ s32 mUnk_660;
    /* 664 */ s32 mUnk_664;
    /* 668 */ u8 mUnk_668;
    /* 669 */ u8 mUnk_669[0x3];
    /* 66c */ s32 mUnk_66c;
    /* 670 */ s32 mDrawOffsetX;
    /* 674 */ s32 mDrawOffsetY;
    /* 678 */ s32 mDrawOffsetZ;
    /* 67c */ s32 mUnk_67c;
    /* 680 */ u16 mUnk_680;
    /* 682 */ u8 mUnk_682[0x2];
    /* 684 */ s32 mUnk_684;
    /* 688 */ u16 mUnk_688;
    /* 68a */ u8 mUnk_68a[0x2];
    /* 68c */ BillboardAnimator mUnk_68c;
    /* 6b4 */ s32 mUnk_6b4;
    /* 6b8 */ BillboardAnimator mUnk_6b8;
    /* 6e0 */ Billboard *mUnk_6e0;
    /* 6e4 */ u16 mUnk_6e4;
    /* 6e6 */ u16 mUnk_6e6;
    /* 6e8 */ s32 mUnk_6e8;
    /* 6ec */ s32 mUnk_6ec;
    /* 6f0 */ s32 mUnk_6f0;
    /* 6f4 */ s32 mUnk_6f4;
    /* 6f8 */ s32 mUnk_6f8;
    /* 6fc */ u16 mUnk_6fc;
    /* 6fe */ u16 mUnk_6fe;
    /* 700 */ u16 mUnk_700;
    /* 702 */ u8 mUnk_702;
    /* 703 */ u8 mStateHeld;
};

#include "main/code_02003e88.h"
#include "main/code_020054e0.h"
#include "main/code_020b132c.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e80.h"
#include "main/code_02005420.h"
#include "main/code_02005450.h"
#include "main/code_020070c8.h"
#include "main/code_020071b0.h"
#include "main/code_020079b0.h"
#include "main/code_02007960.h"
#include "main/code_02064440.h"
#include "main/code_02004058.h"
#include "main/code_0200405c.h"
#include "main/code_02040018.h"
#include "main/code_020346f0.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"

struct RideData {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ const char *mPath;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

void StartLandingFgm(MapFgmHandle *handles);
void StartFallFgm(MapFgmHandle *handles);
void StartJumpFgm(MapFgmHandle *handles);

#include "main/code_02004f14.h"
#include "main/code_02005008.h"
#include "main/code_020051a8.h"
#include "main/code_0200cd7c.h"
#include "main/code_0200e998.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02058510.h"
#include "main/code_0206549c.h"

s32 FindFreeSide(UnkStruct_02007bc4 *a, Vec3 *b, Vec3 *c);
s32 GetLadderStepFgm(s32 terrain);
BOOL IsOffLadder(Unk02003260A *character);

#include "main/code_020b126c.h"
#include "code_020c1734.h"
