#pragma once

#include "types.h"
#include "main/code_02044ab4.h"
#include "main/code_0205f51c.h"
#include "main/code_020346f0.h"
#include "main/code_02003260.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "main/code_0205f738.h"
#include "main/code_020698d4.h"
#include "main/code_02040b80.h"
#include "main/code_02058450.h"
#include "main/code_02040ddc.h"
#include "main/code_02041110.h"
#include "main/code_020413f0.h"
#include "main/code_02042bb8.h"
#include "main/code_0204307c.h"
#include "main/code_02044948.h"
#include "main/code_020075cc.h"
#include "main/code_0206e888.h"
#include "main/code_02044aa0.h"

class MapSpecial;

struct MapArrows;
struct Unk02003260A;
class MapBg;
struct BgAnimCommand;
struct YakumonoMessage;
struct CharacterMgr;

extern CharacterMgr *gCharacterMgr;

struct MapSpawnMgr;

struct Unk02040480A {
    /* 00 */ s32 mWords[3];
};

struct Unk02040018G {
    /* 00 */ u8 mUnk_00[0x478];
    /* 478 */ u16 mSpawnCharacterId;
};

struct Unk02040018F {
    /* 00 */ s32 mX;
    /* 04 */ s32 mY;
};

struct PokemonSpawnParams {
    /* 00 */ s32 mSpecies;
    /* 04 */ s32 mKind;
    /* 08 */ s32 mPokemonFlags;
    /* 0c */ Vec3 mPosition;
    /* 18 */ s32 mHeading;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s16 mSpawnMapId;
    /* 26 */ s16 mSpawnId;
    /* 28 */ s16 mPartyIndex;
    /* 2a */ u8 mUnk_2a;
    /* 2c */ void *mUnk_2c;
};

struct MapObjectSpawnParams {
    /* 00 */ s32 mObjectId;
    /* 04 */ Vec3 mPosition;
    /* 10 */ s16 mSpawnMapId;
    /* 12 */ s16 mSpawnId;
};

u16 GetCharacterEffectFlags(Pokemon *a);
void SpawnCharacterEffect(Unk0206a318C *handle, Pokemon *character, u32 effectId, Vec3 *position, Vec3 *direction,
                          Vec3 *offset, u16 duration);
Unk02040018G *SpawnYakumonoFromCharacter(Pokemon *character, int yakumonoId, Vec3 *position);
Pokemon *SpawnPokemonFromCharacter(Pokemon *character, int species, Vec3 *position, int heading);
int IsSpecies231Or233Or235Captured(Pokemon *a);
void RequestStopFollowing(Pokemon *a);
int IsNotInHiddenWait(Pokemon *a);
int ShouldLeaveMap(Pokemon *a);
int IsFlyingOrGrounded(Pokemon *a);
int IsFullyInView(Pokemon *character);
int IsHeadingOutOfView(Pokemon *character);
int FindLineEndInSight(Pokemon *character, Vec3 *outPosition, s32 *outHeading, s32 *outDistance);
Vec3 GetPointPastFocus(Pokemon *a);
