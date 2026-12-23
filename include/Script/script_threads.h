#pragma once

#include "types.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Character/character_handle_struct.h"
#include "Sound/fgm_handle_class.h"
#include "Message/text_printer.h"
#include "Character/script_control_create.h"
#include "Character/character_mgr.h"
#include "Script/map_point_position.h"

struct ScriptThread;

// a NodeList holds the first and last of a circular list
struct NodeList {
    /* 0x00 */ ScriptThread *mFirst;
    /* 0x04 */ ScriptThread *mLast;
    /* 0x08 */ s32 mCount;
};

struct ScriptRecord {
    /* 0x00 */ u32 mSize;
    /* 0x04 */ u8 mCode[4];
};

struct ScriptMgr : public NodeList {
    ScriptMgr(s32 threadCount, s32 missionId);
    ~ScriptMgr();
    void LinkListNodeAfter(ScriptThread *prevNode, ScriptThread *node);
    ScriptThread *InsertListNode(NodeList *list, ScriptThread *leadNode, ScriptThread *trailNode);
    ScriptThread *RemoveListNode(NodeList *list, ScriptThread *node);
    ScriptThread *AppendListNode(NodeList *list, ScriptThread *node);
    ScriptThread *RemoveLastListNode(NodeList *list);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 0x0c */ NodeList mFreeThreads;
    /* 0x18 */ void *mScriptData;
    /* 0x1c */ ScriptRecord **mScripts;
    /* 0x20 */ void *mParamData;
    /* 0x24 */ s32 *mParams;
    /* 0x28 */ s32 mScriptCount;
    /* 0x2c */ s32 mRandomValue;
    /* 0x30 */ MapPoint mPoints[0x80];
    /* 0x430 */ s32 mNextPointIndex;
    /* 0x434 */ s32 mPokemonEntries[8];
    /* 0x454 */ s32 mCaptureFlags;
    /* 0x458 */ s32 mEncountTextId;
    /* 0x45c */ s32 mClearMessageId;
    /* 0x460 */ s32 mEncountSpeciesNo;
    /* 0x464 */ s32 mCaptureSeqId;
    /* 0x468 */ s16 mEncountKind;
    /* 0x46a */ u8 pad_46a[0x2];
};

u32 GetScriptSize(ScriptMgr *mgr, s32 scriptId);
u8 *GetScriptCode(ScriptMgr *mgr, s32 scriptId);

struct ThreadOwnerRef : public CharacterHandle {
    ThreadOwnerRef() {
        mCharacter = NULL;
    }
};

class MessageWindow;

struct ScriptThread {
    ScriptThread(ScriptMgr *scriptMgr, s32 threadNo)
        : mPrev(0), mNext(0), mScriptMgr(scriptMgr), mThreadNo(threadNo), mPartyIndex(0), mParamBase(0), mMoveInputX(0),
          mMoveInputY(0) {
        mMessageWidth = 0;
        mMessageLines = 0;
        mMessageWindow = NULL;
        mMessagePosition = 0xff;
    }

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    s32 ScriptProcessMessage(BOOL isWaiting);
    s32 ScriptExecTrial(s32 step);
    s32 ScriptRequestMission(s32 step);
    s32 ScriptRequestCompe(s32 step);
    s32 ScriptStartMoveToMapPoint(s32 step);
    s32 ScriptExecCompe(s32 step);
    s32 ScriptExecObtainedItems(s32 step);
    s32 ScriptProcessCharacter(s32 step);
    s32 ScriptPushMidpoint(s32 step);
    s32 ScriptExecMisc(BOOL isResumed);
    s32 ScriptExecPlayer(BOOL isWaiting);
    s32 ScriptResetCameraToPlayer(s32 step);
    s32 ScriptExecSound(s32 step);
    s32 ScriptShowCharacterMessage(BOOL isWaiting);
    s32 NopScriptCommand60(s32 step);
    s32 ScriptWaitBothCharacterControls(s32 step);
    s32 ScriptStartCharacterApproach(s32 step);
    s32 ScriptProcessTargetCharacter(s32 step);
    s32 ScriptGetCoordinate(s32 step);
    s32 ScriptFindCharacterIndex(s32 step);
    s32 ScriptSpawnItem(s32 step);
    s32 ScriptGetPartnerSpecies(s32 step);
    s32 ScriptSpawnPokemonWithId(s32 step);
    s32 ScriptGetCharacterHeading(s32 step);
    s32 ScriptDeletePartyMember(s32 step);
    s32 ScriptWaitActionControl(s32 step);
    s32 ScriptIsCharacterHidden(s32 step);
    s32 ScriptWaitCharactersNear(s32 step);
    s32 ScriptPushMapPoint(s32 step);
    s32 ScriptHideCharacter(s32 step);
    s32 ScriptRemoveCharacterScript(s32 step);
    s32 ScriptSetMessagePosition(s32 step);
    s32 ScriptHasNpcMember(s32 step);
    s32 ScriptDisableCharacterCollision(s32 step);
    s32 ScriptGetCaptureResult(s32 step);
    s32 ScriptExecIdleAndDelayedScript(s32 step);
    s32 ScriptSetPlayerHpOrRevives(s32 step);
    s32 ScriptWalkNpcLeftOfPlayer(s32 step);
    s32 ScriptTurnToEachOther(s32 step);
    s32 NopScriptCommandBB(s32 step);
    s32 ScriptClearHelpDoneScript(s32 step);
    s32 ScriptClearHelpDoneScriptByIndex(s32 step);
    s32 ScriptClearCharacterTalkScript(s32 step);
    s32 ScriptSpawnAnimLoopEffect(s32 step);
    s32 ScriptSpawnEffect(s32 step);
    s32 ScriptSetCharacterTalkScript(s32 step);
    s32 ScriptCountPokemonMembers(s32 step);
    s32 ScriptSpawnNpc(s32 step);
    s32 ScriptGetOwnerIndex(s32 step);
    s32 ScriptGetCharacterKind(s32 step);
    s32 ScriptSetHelpDoneScriptByIndex(s32 step);
    s32 ScriptHideMapWeatherKiri3(s32 step);
    s32 ScriptShowMapWeatherKiri3(s32 step);
    s32 NopScriptCommand5C(s32 step);
    s32 ScriptGetPlayerHpOrRevives(s32 step);
    s32 ScriptStartShakePattern2(s32 step);
    s32 ScriptSetPlayerHeadingToNpc(s32 step);
    s32 ScriptWalkPlayerBack(s32 step);
    s32 ScriptEnablePlayerAnimUpdates(s32 step);
    s32 ScriptDisablePlayerAnimUpdates(s32 step);
    s32 ScriptWalkPlayerInDirection(s32 step);
    s32 ScriptShowCharacter(s32 step);
    s32 ScriptDropValue(s32 step);
    s32 NopScriptCommand5B(s32 step);
    s32 ScriptSetCharacterEffect(s32 step);
    s32 ScriptUnfreezeWithLimitsRaised(s32 step);
    s32 ScriptSetCharacterScript(s32 step);
    s32 ScriptTurnToHeading(s32 step);
    s32 ScriptPlaceCharacterAtRecord(s32 step);
    s32 NopScriptCommand3F(s32 step);
    s32 ScriptDeleteBetbeterMembers(s32 step);
    s32 ScriptDisableCharacterCollisionFlag(s32 step);
    s32 ScriptExecCapture(s32 step);
    s32 ScriptPushOffsetMapPoint(s32 step);
    s32 ScriptWaitApproachAction(s32 step);
    s32 ScriptWalkCharacterBack(s32 step);
    s32 ScriptPushCharacterOffsetPoint(s32 step);
    s32 ScriptGetParam(s32 step);
    s32 ScriptHasPokemonMember(s32 step);
    s32 ScriptRemoveNpcMemberNoResult(s32 step);
    s32 ScriptCameraToCharacter(s32 step);
    s32 ScriptAddNpcMember(s32 step);
    s32 ScriptRequestModeCheckSystem(s32 step);
    s32 ScriptCountCapturedPokemon(s32 step);
    s32 ScriptPlaceNpcLeftOfPlayer(s32 step);
    s32 ScriptPlaceNpcAboveRightOfPlayer(s32 step);
    s32 ScriptWalkNpcBelowPlayer(s32 step);
    s32 ScriptPlaceNpcBelowPlayer(s32 step);
    s32 ScriptWalkNpcsBelowPlayer(s32 step);
    s32 ScriptPlaceNpcsBelowPlayer(s32 step);
    s32 ScriptGetMissionVariable(s32 step);
    s32 ScriptSetMissionVariable(s32 step);
    s32 ScriptStopCurrentSoundSeq(s32 step);
    s32 ScriptSetBaseSoundSeq(s32 step);
    s32 ScriptStartSoundSeqById(s32 step);
    s32 ScriptWaitCamera(s32 step);
    s32 NopScriptCommand80(s32 step);
    s32 ScriptCameraToNpc(s32 step);
    s32 ScriptCameraToPlayer(s32 step);
    s32 ScriptCameraToMapPoint(s32 step);
    s32 NopScriptCommand7C(s32 step);
    s32 ScriptCameraFollowNpc(s32 step);
    s32 ScriptCameraFollowParty(s32 step);
    s32 ScriptForceCharacterSpawns(s32 step);
    s32 ScriptIsScreenShaking(s32 step);
    s32 ScriptStopShakePattern(s32 step);
    s32 ScriptSpawnPokemonMember(s32 step);
    s32 ScriptRequestMapChangeNoScript(s32 step);
    s32 ScriptRequestMapChange(s32 step);
    s32 ScriptFadeMainScreenToWhiteByParam(s32 step);
    s32 ScriptFadeMainScreenToWhite(s32 step);
    s32 ScriptFadeMainScreenToBlackByParam(s32 step);
    s32 ScriptFadeMainScreenToBlack(s32 step);
    s32 ScriptWaitMainScreenFade(s32 step);
    s32 ScriptFadeInMainScreenByParam(s32 step);
    s32 ScriptWaitScreenShake(s32 step);
    s32 ScriptExecMission(BOOL isResumed);
    s32 NopScriptCommand56(s32 step);
    s32 ScriptWalkCharacterToPlayer(s32 step);
    s32 ScriptKeepPlayerTurnedToCharacter(s32 step);
    s32 ScriptSetCharacterId(s32 step);
    s32 ScriptFindPokemonIndex(s32 step);
    s32 ScriptRemoveNpcMember(s32 step);
    s32 ScriptFindNpcIndex(s32 step);
    s32 ScriptWaitPlayerControl(s32 step);
    s32 ScriptGetPlayerIdOrPokemonLimit(s32 step);
    s32 ScriptGetMapPointX(s32 step);
    s32 NopScriptCommand5F(s32 step);
    s32 ScriptResetTrail(s32 step);
    void ScriptReturn();
    s32 ScriptExecCharacterScript(s32 step);
    s32 ScriptSetPlayerWait(s32 step);
    s32 NopScriptCommand54(s32 step);
    s32 ScriptSetPlayerDirection(s32 step);
    s32 ScriptTurnPlayerToNpc(s32 step);
    s32 ScriptSetDirectionUnchecked(s32 step);
    s32 ScriptGetMapPointY(s32 step);
    s32 ScriptSetCharacterControlWait(s32 step);
    s32 ScriptWaitCharacterControl(s32 step);
    s32 ScriptTurnPlayerToDirection(s32 step);
    s32 ScriptWalkPlayerToMapPoint50(s32 step);
    s32 ScriptWalkPlayerToMapPoint(s32 step);
    s32 ScriptGetPlayerCharacterIndex(s32 step);
    s32 ScriptWalkCharacterToMapPoint(s32 step);
    s32 ScriptWaitCharactersApart(s32 step);
    s32 NopScriptCommand30(s32 step);
    s32 ScriptSetCharacterDirection(s32 step);
    s32 ScriptEnableCharacterCollision(s32 step);
    s32 ScriptGetCharacterCollisionFlag(s32 step);
    s32 ScriptStartApproachAction(s32 step);
    s32 ScriptIsCharacterOnScreen(s32 step);
    s32 ScriptFindYakumonoIndex(s32 step);
    s32 ScriptWalkTowardHeading(s32 step);
    s32 ScriptKeepPlayerTurnedToNpc(s32 step);
    s32 ScriptPlaceCharacterAtMapPoint(s32 step);
    s32 ScriptWalkCharacterAhead(s32 step);
    s32 ScriptFreezeWithLimitsRestored(s32 step);
    s32 ScriptHasYakumono(s32 step);
    s32 ScriptSetHelpDoneScript(s32 step);
    s32 ScriptFindNearbyYakumono(s32 step);
    s32 ScriptPlacePlayerAtMapPoint(s32 step);
    s32 ScriptPlayStreamSound(s32 step);
    s32 ScriptPlaceNpcAtMapPoint(s32 step);
    s32 ScriptKeepTurnedToCharacter(s32 step);
    s32 ScriptTurnToCharacter(s32 step);
    s32 ScriptRunPoints(s32 step);
    s32 ScriptWalkPoints(s32 step);
    s32 ScriptRunToMapPoint(s32 step);
    s32 ScriptWalkToMapPoint(s32 step);
    s32 ScriptSpawnNpcMember(s32 step);
    void ScriptPop();
    void ScriptPopToLocal();
    s32 NopScriptCommand2F(s32 step);
    s32 ScriptCountCapturedPokemonOfId(s32 step);
    s32 ScriptSpawnYakumono(s32 step);
    s32 ScriptClearEnabledFlag1(s32 step);
    s32 ScriptSetEnabledFlag1(s32 step);
    s32 ScriptClearCaptureEndScript(s32 step);
    s32 ScriptSetCaptureEndScript(s32 step);
    s32 ScriptChooseFromMenu(s32 step);
    s32 ScriptCloseOwnMessage(s32 step);
    s32 ScriptShowMessage(s32 step);
    s32 ScriptCloseMessage(s32 step);
    s32 ScriptShowSpeakerMessage(s32 step);
    s32 NopScriptCommand23(s32 step);
    s32 NopScriptCommand22(s32 step);
    s32 NopScriptCommand21(s32 step);
    s32 NopScriptCommand20(s32 step);
    s32 NopScriptCommand1F(s32 step);
    s32 NopScriptCommand1E(s32 step);
    s32 NopScriptCommand1D(s32 step);
    s32 ScriptClearFreezeFlag4(s32 step);
    s32 ScriptSetFreezeFlag4(s32 step);
    s32 ScriptRestoreAllPriorityLimits(s32 step);
    s32 ScriptRaiseAllPriorityLimits(s32 step);
    s32 ScriptWait(s32 step);
    s32 ScriptWaitForThread(s32 step);
    s32 ScriptStartThread(s32 step);
    s32 ScriptSetThreadScript(s32 step);
    s32 ScriptBitNot(s32 step);
    s32 ScriptLogicalNot(s32 step);
    s32 ScriptNegate(s32 step);
    s32 ScriptShiftRight(s32 step);
    s32 ScriptShiftLeft(s32 step);
    s32 ScriptLess(s32 step);
    s32 ScriptGreater(s32 step);
    s32 ScriptNotEqual(s32 step);
    s32 ScriptEqual(s32 step);
    s32 ScriptLessOrEqual(s32 step);
    s32 ScriptGreaterOrEqual(s32 step);
    s32 ScriptLogicalOr(s32 step);
    s32 ScriptLogicalAnd(s32 step);
    s32 ScriptBitXor(s32 step);
    s32 ScriptBitOr(s32 step);
    s32 ScriptBitAnd(s32 step);
    s32 ScriptModulo(s32 step);
    s32 ScriptDivide(s32 step);
    s32 ScriptMultiply(s32 step);
    s32 ScriptSubtract(s32 step);
    s32 ScriptAdd(s32 step);
    s32 ScriptStartShakePattern(s32 step);
    void ScriptCall();
    void ScriptPopSwitch();
    void NopScriptOpcode98();
    void NopScriptOpcode97();
    void NopScriptOpcode96();
    void NopScriptOpcode95();
    void ScriptJumpToEnd();
    void ScriptJumpIfZero();
    void ScriptJump();
    void NopScriptOpcode91();
    void NopScriptOpcode90();
    void NopScriptOpcode8F();
    void NopScriptOpcode8E();
    void ScriptCountDownOrJump();
    void NopScriptOpcode8C();
    void ScriptCaseWord();
    void ScriptCaseHalf();
    void ScriptPushSwitch();
    void ScriptCaseByte();
    s32 ScriptFadeInMainScreen(s32 step);
    s32 ScriptGetPlayerMapId(s32 step);
    void ScriptPushLocal();
    void ScriptPushWord();
    void ScriptPushHalf();
    void ScriptPushByte();
    s32 ScriptRandomBelow(s32 step);
    void ScriptAllocLocals();
    s32 ScriptRemoveFollowerMember(s32 step);
    s32 ScriptExecMap(s32 step);
    s32 ScriptDeletePokemon(s32 step);
    s32 ScriptSpawnPokemon(s32 step);
    s32 ScriptRequestCapture(s32 step);
    s32 ScriptIsPartyMember(s32 step);
    s32 ScriptDeletePokemonMembers(s32 step);
    s32 ScriptRunCharacterToMapPoint(s32 step);
    s32 ScriptGetCharacterIdOrIndex(s32 step);
    s32 ScriptRemovePartyMember(s32 step);
    s32 ScriptSetCharacterHeadingToPoint(s32 step);
    s32 ScriptEnableCharacterCollisionFlag(s32 step);
    s32 ScriptRequestPairCapture(s32 step);

    /* 000 */ ScriptThread *mPrev;
    /* 004 */ ScriptThread *mNext;
    /* 008 */ ScriptMgr *mScriptMgr;
    /* 00c */ u32 mRunByMgr;
    /* 010 */ s32 mCommandStep;
    /* 014 */ u8 *mPc;
    /* 018 */ u8 pad_018[4];
    /* 01c */ u8 *mCode;
    /* 020 */ u32 mCodeSize;
    /* 024 */ s32 mWaitTimer;
    /* 028 */ s32 mStackTop;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mFrameBase;
    /* 034 */ s32 mStack[20];
    /* 084 */ s32 mVariables[30];
    /* 0fc */ s32 mCallStack[16];
    /* 13c */ s32 mCallStackTop;
    /* 140 */ s32 mSwitchStack[4];
    /* 150 */ s32 mSwitchStackTop;
    /* 154 */ ThreadOwnerRef mOwner;
    /* 15c */ s32 mThreadNo;
    /* 160 */ s32 mPartyIndex;
    /* 164 */ s32 mParamBase;
    /* 168 */ s32 mMoveInputX;
    /* 16c */ s32 mMoveInputY;
    /* 170 */ MapFgmHandle mMapFgm;
    /* 190 */ MessageWindow *mMessageWindow;
    /* 194 */ u8 mMessagePosition;
    /* 195 */ u8 pad_195[0x3];
    /* 198 */ s32 mMessageWidth;
    /* 19c */ s32 mMessageLines;
};

void SetThreadScript(ScriptMgr *mgr, ScriptThread *thread, s32 scriptId);

s32 GetScriptParam(ScriptMgr *mgr, s32 index);
BOOL IsScriptThreadFinished(ScriptMgr *mgr, s32 threadNo);

void StopScriptThread(ScriptMgr *mgr, ScriptThread *thread);
ScriptThread *StartScriptThread(ScriptMgr *mgr, s32 scriptId, Character *owner, u32 runByMgr);
