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

extern PlayerData *gPlayerData;

typedef struct Unk020f18b4B {
    /* 00 */ MissionInfo *mUnk_00;
    /* 04 */ MapEventEntry *mUnk_04;
    /* 08 */ YakuMessageEntry *mUnk_08;
    /* 0c */ u8 pad_0c[0x8];
    /* 14 */ Unk020f18b4C *mUnk_14;
    /* 18 */ AreaTrigger *mEventList;
    /* 1c */ CharacterSpawn *mUnk_1c;
    /* 20 */ Unk02003260M *mUnk_20;
    /* 24 */ u8 mUnk_24[0x4];
    /* 28 */ u16 mEventCount;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
} Unk020f18b4B;

void DestructSegmentAnimator(void);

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

extern u8 data_020e4e20[];
extern u8 data_020e4fc4[];
extern u8 data_020e4fdc[];
extern u8 data_020e5004[];

BOOL ShouldSkipUpdate(UnkStruct_02007bc4 *character);
void func_02012c44(UnkStruct_02007bc4 *character);
void func_02012c50(UnkStruct_02007bc4 *character);
s32 func_02013f80(UnkStruct_02007bc4 *character);

#include "main/code_02003260.h"

struct Unk020140ac {
    /* 0x000 */ u8 pad_000[0x3cc];
    /* 0x3cc */ s32 mUnk_3cc;
    /* 0x3d0 */ u8 pad_3d0[0x48];
    /* 0x418 */ u32 mUnk_418;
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
    virtual s32 func_02002290();
    virtual s32 func_020022a4();
    virtual s32 func_020022cc();
    virtual s32 func_020022e0();
    virtual s32 func_020022e4();
    virtual s32 func_020022f0();
    virtual s32 func_020022f4();
    virtual void func_020022f8(s32 a);
    virtual s32 func_02005668();
    virtual Unk02007048B **func_020023fc();
    virtual s32 func_0200240c();
    virtual Vec3 func_02002434();
    virtual void func_02002458(s32 a, s32 b, s32 c);
    virtual void func_020024b0();
    virtual s32 func_020024cc(Character *a);
    virtual void func_020024e4();
    virtual void func_020024f8(s32 a);
    virtual s32 func_02002524();
    virtual void func_v2(CollCommon *a);
    virtual void vfunc_14();
    virtual s32 func_v70(s32 a, s32 b);

    Player(Unk02003260D *b, Map *c);

    /* 480 */ s32 mUnk_480;
    /* 484 */ s32 mUnk_484;
    /* 488 */ s32 mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ PlayerPad mUnk_490;
    /* 4d4 */ Unk02012ef4E mUnk_4d4;
    /* 508 */ MapFgmHandle mUnk_508[2];
    /* 548 */ u8 pad_548[0x8];
    /* 550 */ Unk02003260O *mUnk_550;
    /* 554 */ Unk02003260M *mUnk_554;
    /* 558 */ s16 mUnk_558;
    /* 55a */ s16 mUnk_55a;
    /* 55c */ u8 pad_55c[0x4];
    /* 560 */ s32 mUnk_560;
    /* 564 */ u8 pad_564[0x10];
    /* 574 */ Unk02007048B *mUnk_574[31];
    /* 5f0 */ s32 mUnk_5f0;
    /* 5f4 */ u8 pad_5f4[0x26];
    /* 61a */ u16 mUnk_61a;
    /* 61c */ u8 pad_61c[0x54];
    /* 670 */ s32 mUnk_670;
    /* 674 */ s32 mUnk_674;
    /* 678 */ s32 mUnk_678;
    /* 67c */ u8 pad_67c[0x87];
    /* 703 */ u8 mUnk_703;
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
