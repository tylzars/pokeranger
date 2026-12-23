#pragma once

#include "types.h"
#include "main/code_0206450c.h"
#include "main/code_02005450.h"
#include "main/code_02003260.h"

struct Unk020054e0B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ char *mName;
};

BOOL LoadObjDescEntries(CachedDataFileRef *fileRef, const void *fileName, const Unk020054e0B *entryNames, s32 count,
                        ObjDescEntry **entries);
void TurnCharacterTowardHeading(Unk02003260A *character, s32 targetHeading);
void SetCharacterTurnEnabled(Unk02003260A *character, s32 enabled);
