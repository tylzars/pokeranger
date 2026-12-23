#include "main/code_02058828.h"
#include "main/code_02003e88.h"
#include "main/code_0201dba4.h"
#include "main/code_0201a654.h"
#include "main/code_02003260.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_02092d04.h"
#include "main/code_02007bc4.h"
#include "main/code_0202c42c.h"

#pragma thumb on

s32 Pokemon::func_02002408() {
    if ((mPokemonFlags & 0x200) != 0) {
        return 1;
    }
    return 0;
}

void ModeBase::func_v112(s32 b, s32 c, Unk02003260A *d, u8 e) {}

void ModeMgr::func_v112(s32 b, s32 c, Unk02003260A *d, u8 e) {
    if (mUnk_00064 != 0) {
        mUnk_00064->func_v112(b, c, d, e);
    }
}

s32 ModeBase::func_v30(s32 a, s32 b, Unk02003260A *c) {
    return 0;
}

s32 ModeMgr::func_v30(s32 a, s32 b, Unk02003260A *c) {
    if (mUnk_00064 != NULL) {
        return mUnk_00064->func_v30(a, b, c);
    }
    return 0;
}

s32 Character::func_02003e88(s32 playerIndex) {
    s32 scriptId;
    s32 talkScriptId;
    Map *map;
    MapSpawnMgr *spawns;
    s32 mapScript;
    if ((mCharacterFlags & 0xe000) != 0 || ((func_02002290() == 3 || func_02002290() == 4) && func_02002408() != 0)) {
        return 0;
    }
    if (mUnk_46c != 0) {
        data_020f18c8->vfunc_112(playerIndex, mUnk_46c, this, 1);
        return 1;
    }
    if (gMissionState != 0) {
        scriptId = FindYakuQueuedScriptId(gMissionData, this);
        if (scriptId != 0) {
            data_020f18c8->vfunc_112(playerIndex, scriptId, this, 1);
            return 1;
        }
    }
    if (mUnk_470 != 0) {
        data_020f18c8->vfunc_30(playerIndex, mUnk_470, this);
        return 1;
    }
    if (gMissionState != 0) {
        scriptId = FindYakuMessageId(gMissionData, this);
        if (scriptId != 0) {
            data_020f18c8->vfunc_30(playerIndex, scriptId, this);
            return 1;
        }
    }
    map = MapAccess::mUnk_00;
    if (map != NULL) {
        spawns = map->mUnk_19e4;
        if (spawns != NULL) {
            scriptId = GetCharacterTalkScriptId(spawns, (Unk02003260A *) this);
            talkScriptId = GetCharacterTalkMessageId(spawns, (Unk02003260A *) this);
            if (scriptId != 0) {
                data_020f18c8->vfunc_112(playerIndex, scriptId, this, 1);
                return 1;
            }
            if (talkScriptId != 0) {
                data_020f18c8->vfunc_30(playerIndex, talkScriptId, this);
                return 1;
            }
        }
        mapScript = func_0204f5ec(map, (Unk02003260A *) this);
        if (mapScript != 0) {
            data_020f18c8->vfunc_30(playerIndex, mapScript, this);
            return 1;
        }
    }
    return 0;
}
