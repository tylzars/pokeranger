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

BOOL Pokemon::IsHiddenOutOfPlay() {
    if ((mPokemonFlags & POKEMON_FLAG_HIDDEN_OUT_OF_PLAY) != 0) {
        return TRUE;
    }
    return FALSE;
}

void ModeBase::func_v112(s32 playerIndex, s32 script, Character *owner, u8 lowPriority) {}

void ModeMgr::func_v112(s32 playerIndex, s32 script, Character *owner, u8 lowPriority) {
    if (mCurrentMode != NULL) {
        mCurrentMode->func_v112(playerIndex, script, owner, lowPriority);
    }
}

BOOL ModeBase::StartTalk(s32 playerIndex, s32 messageId, Character *character) {
    return FALSE;
}

BOOL ModeMgr::StartTalk(s32 playerIndex, s32 messageId, Character *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->StartTalk(playerIndex, messageId, character);
    }
    return FALSE;
}

// Starts the first talk or script this character has for a player; FALSE when blocked or there is none.
BOOL Character::TryStartTalkOrScript(s32 playerIndex) {
    s32 scriptId;
    s32 talkScriptId;
    Map *map;
    MapSpawnMgr *spawns;
    s32 mapScript;
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0 ||
        ((GetCharacterKind() == 3 || GetCharacterKind() == 4) && IsHiddenOutOfPlay() != FALSE)) {
        return FALSE;
    }
    // Only the first found runs: own script, queued mission script, own message, then the others.
    if (mTalkScriptId != 0) {
        gModeMgr->func_v112(playerIndex, mTalkScriptId, this, 1);
        return TRUE;
    }
    if (gMissionState != NULL) {
        scriptId = FindYakuQueuedScriptId(gMissionData, this);
        if (scriptId != 0) {
            gModeMgr->func_v112(playerIndex, scriptId, this, 1);
            return TRUE;
        }
    }
    if (mTalkMessageId != 0) {
        gModeMgr->StartTalk(playerIndex, mTalkMessageId, this);
        return TRUE;
    }
    if (gMissionState != NULL) {
        scriptId = FindYakuMessageId(gMissionData, this);
        if (scriptId != 0) {
            gModeMgr->StartTalk(playerIndex, scriptId, this);
            return TRUE;
        }
    }
    map = MapAccess::mAccessMap;
    if (map != NULL) {
        spawns = map->mSpawnMgr;
        if (spawns != NULL) {
            scriptId = GetCharacterTalkScriptId(spawns, this);
            talkScriptId = GetCharacterTalkMessageId(spawns, this);
            if (scriptId != 0) {
                gModeMgr->func_v112(playerIndex, scriptId, this, 1);
                return TRUE;
            }
            if (talkScriptId != 0) {
                gModeMgr->StartTalk(playerIndex, talkScriptId, this);
                return TRUE;
            }
        }
        mapScript = FindMapYakumonoMessage(map, this);
        if (mapScript != 0) {
            gModeMgr->StartTalk(playerIndex, mapScript, this);
            return TRUE;
        }
    }
    return FALSE;
}
