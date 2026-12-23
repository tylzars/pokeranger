#pragma once

#include "types.h"
#include "itcm/code_01ffb4f0.h"
#include "main/code_02007bc4.h"
#include "itcm/code_01ffc51c.h"
#include "main/code_0200f410.h"
#include "main/code_020148d4.h"
#include "main/code_02003e88.h"
#include "main/code_02047210.h"
#include "main/code_02064a28.h"
#include "main/code_02056824.h"
#include "main/code_02057214.h"
#include "main/code_02058084.h"
#include "main/code_02058510.h"
#include "main/code_020586a8.h"
#include "main/code_0200cd7c.h"

struct RecentPosition {
    /* 0x00 */ s32 mX;
    /* 0x04 */ s32 mZ;
};

BOOL TryPassTriggersAndMapEntries(UnkStruct_02007bc4 *character, Vec3 *oldPos, Vec3 *newPos);
BOOL PushPlayerOutOfCharacters(UnkStruct_02007bc4 *character, Vec3 *newPosition, Vec3 *pushedPosition);
BOOL PopRecentPosition(UnkStruct_02007bc4 *character, Vec3 *position);
void PushRecentPosition(UnkStruct_02007bc4 *character, Vec3 *position);
BOOL MoveAndSlideToFreeSide(UnkStruct_02007bc4 *character, Vec3 pos, Vec3 target, Vec3 *result);
s32 GetCharacterDrawAlpha(Unk02003260A *character);
void UpdateCharacterAfterMove(Unk02003260A *character);
