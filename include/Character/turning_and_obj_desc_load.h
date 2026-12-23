#pragma once

#include "types.h"
#include "File/data_file_cache_release.h"
#include "Sprite/billboard_desc_texture.h"
#include "Character/character_mgr.h"

struct ObjDescName {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ char *mName;
};

BOOL LoadObjDescEntries(CachedDataFileRef *fileRef, const char *fileName, const ObjDescName *entryNames, s32 count,
                        ObjDescEntry **entries);
void TurnCharacterTowardHeading(Character *character, s32 targetHeading);
void SetCharacterTurnEnabled(Character *character, BOOL enabled);
