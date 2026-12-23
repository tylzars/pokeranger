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

s32 Pokemon::HasEnteredState115() {
    if ((mPokemonFlags & 0x200) != 0) {
        return 1;
    }
    return 0;
}

void ModeBase::func_v112(s32 b, s32 c, Unk02003260A *d, u8 e) {}

void ModeMgr::func_v112(s32 b, s32 c, Unk02003260A *d, u8 e) {
    if (mCurrentMode != 0) {
        mCurrentMode->func_v112(b, c, d, e);
    }
}

s32 ModeBase::StartTalk(s32 a, s32 b, Unk02003260A *c) {
    return 0;
}

s32 ModeMgr::StartTalk(s32 a, s32 b, Unk02003260A *c) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->StartTalk(a, b, c);
    }
    return 0;
}

s32 Character::TryStartTalkOrScript(s32 playerIndex) {
    s32 scriptId;
    s32 talkScriptId;
    Map *map;
    MapSpawnMgr *spawns;
    s32 mapScript;
    if ((mCharacterFlags & 0xe000) != 0 ||
        ((GetCharacterKind() == 3 || GetCharacterKind() == 4) && HasEnteredState115() != 0)) {
        return 0;
    }
    if (mTalkScriptId != 0) {
        gModeMgr->vfunc_112(playerIndex, mTalkScriptId, this, 1);
        return 1;
    }
    if (gMissionState != 0) {
        scriptId = FindYakuQueuedScriptId(gMissionData, this);
        if (scriptId != 0) {
            gModeMgr->vfunc_112(playerIndex, scriptId, this, 1);
            return 1;
        }
    }
    if (mTalkMessageId != 0) {
        gModeMgr->vfunc_30(playerIndex, mTalkMessageId, this);
        return 1;
    }
    if (gMissionState != 0) {
        scriptId = FindYakuMessageId(gMissionData, this);
        if (scriptId != 0) {
            gModeMgr->vfunc_30(playerIndex, scriptId, this);
            return 1;
        }
    }
    map = MapAccess::mUnk_00;
    if (map != NULL) {
        spawns = map->mSpawnMgr;
        if (spawns != NULL) {
            scriptId = GetCharacterTalkScriptId(spawns, (Unk02003260A *) this);
            talkScriptId = GetCharacterTalkMessageId(spawns, (Unk02003260A *) this);
            if (scriptId != 0) {
                gModeMgr->vfunc_112(playerIndex, scriptId, this, 1);
                return 1;
            }
            if (talkScriptId != 0) {
                gModeMgr->vfunc_30(playerIndex, talkScriptId, this);
                return 1;
            }
        }
        mapScript = FindMapYakumonoMessage(map, (Unk02003260A *) this);
        if (mapScript != 0) {
            gModeMgr->vfunc_30(playerIndex, mapScript, this);
            return 1;
        }
    }
    return 0;
}
