#pragma once

#include "types.h"
#include "main/code_02058828.h"
#include "main/code_02003260G.h"
#include "main/code_020b7ac8.h"
#include "main/code_02096248.h"
#include "main/code_020027b8.h"
#include "main/code_02003260.h"
#include "main/code_0209b054.h"

struct ScriptThread;

// a NodeList holds the first and last of a circular list
struct NodeList {
    /* 0x00 */ ScriptThread *mFirst;
    /* 0x04 */ ScriptThread *mLast;
    /* 0x08 */ s32 mCount;
};

ScriptThread *RemoveListNode(void *mgr, NodeList *list, ScriptThread *node);

ScriptThread *RemoveLastListNode(void *mgr, NodeList *list);

struct ScriptRecord {
    /* 0x00 */ u32 mSize;
    /* 0x04 */ u8 mCode[4];
};

struct ScriptMgr : public NodeList {
    ScriptMgr(s32 threadCount, s32 missionId);
    ~ScriptMgr();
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

void LinkListNodeAfter(void *mgr, ScriptThread *prevNode, ScriptThread *node);
u32 GetScriptSize(ScriptMgr *mgr, s32 scriptId);
u8 *GetScriptCode(ScriptMgr *mgr, s32 scriptId);

ScriptThread *InsertListNode(void *mgr, NodeList *list, ScriptThread *leadNode, ScriptThread *trailNode);

ScriptThread *AppendListNode(void *mgr, NodeList *list, ScriptThread *node);

struct ThreadOwnerRef : public CharacterHandle {
    ThreadOwnerRef() {
        mCharacter = NULL;
    }
};

class MessageWindow;

struct ScriptThread {
    ScriptThread(ScriptMgr *a, s32 b)
        : mPrev(0), mNext(0), mScriptMgr(a), mThreadNo(b), mPartyIndex(0), mParamBase(0), mMoveInputX(0),
          mMoveInputY(0) {
        mMessageWidth = 0;
        mMessageLines = 0;
        mMessageWindow = NULL;
        mMessagePosition = 0xff;
    }

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    s32 ScriptProcessMessage(s32 b);
    s32 ScriptExecTrial(s32 b);
    s32 ScriptRequestMission(s32 b);
    s32 ScriptRequestCompe(s32 b);
    s32 ScriptStartMoveToMapPoint(s32 b);
    s32 ScriptExecCompe(s32 b);
    s32 ScriptExecObtainedItems(s32 b);
    s32 ScriptProcessCharacter(s32 b);
    s32 ScriptPushMidpoint(s32 b);
    s32 ScriptExecMisc(s32 b);
    s32 ScriptExecPlayer(s32 b);
    s32 ScriptResetCameraToPlayer(s32 b);
    s32 ScriptExecSound(s32 b);
    s32 ScriptShowCharacterMessage(s32 b);
    s32 NopScriptCommand60(s32 b);
    s32 ScriptWaitBothCharacterControls(s32 b);
    s32 ScriptStartCharacterApproach(s32 b);
    s32 ScriptProcessTargetCharacter(s32 b);
    s32 ScriptGetCoordinate(s32 b);
    s32 ScriptFindCharacterIndex(s32 b);
    s32 ScriptSpawnItem(s32 b);
    s32 ScriptGetPartnerSpecies(s32 b);
    s32 ScriptSpawnPokemonWithId(s32 b);
    s32 ScriptGetCharacterHeading(s32 b);
    s32 ScriptDeletePartyMember(s32 b);
    s32 ScriptWaitActionControl(s32 b);
    s32 ScriptIsCharacterHidden(s32 b);
    s32 ScriptWaitCharactersNear(s32 b);
    s32 ScriptPushMapPoint(s32 b);
    s32 ScriptHideCharacter(s32 b);
    s32 ScriptRemoveCharacterScript(s32 b);
    s32 ScriptSetMessagePosition(s32 b);
    s32 ScriptHasNpcMember(s32 b);
    s32 ScriptDisableCharacterCollision(s32 b);
    s32 ScriptGetCaptureResult(s32 b);
    s32 ScriptExecIdleAndDelayedScript(s32 b);
    s32 ScriptSetPlayerHpOrRevives(s32 b);
    s32 ScriptWalkNpcLeftOfPlayer(s32 b);
    s32 ScriptTurnToEachOther(s32 b);
    s32 NopScriptCommandBB(s32 b);
    s32 ScriptClearHelpDoneScript(s32 b);
    s32 ScriptClearHelpDoneScriptByIndex(s32 b);
    s32 ScriptClearCharacterTalkScript(s32 b);
    s32 ScriptSpawnAnimLoopEffect(s32 b);
    s32 ScriptSpawnEffect(s32 b);
    s32 ScriptSetCharacterTalkScript(s32 b);
    s32 ScriptCountPokemonMembers(s32 b);
    s32 ScriptSpawnNpc(s32 b);
    s32 ScriptGetOwnerIndex(s32 b);
    s32 ScriptGetCharacterKind(s32 b);
    s32 ScriptSetHelpDoneScriptByIndex(s32 b);
    s32 ScriptHideMapWeatherKiri3(s32 b);
    s32 ScriptShowMapWeatherKiri3(s32 b);
    s32 NopScriptCommand5C(s32 b);
    s32 ScriptGetPlayerHpOrRevives(s32 b);
    s32 ScriptStartShakePattern2(s32 b);
    s32 ScriptSetPlayerHeadingToNpc(s32 b);
    s32 ScriptWalkPlayerBack(s32 b);
    s32 ScriptEnablePlayerAnimUpdates(s32 b);
    s32 ScriptDisablePlayerAnimUpdates(s32 b);
    s32 ScriptWalkPlayerInDirection(s32 b);
    s32 ScriptShowCharacter(s32 b);
    s32 ScriptDropValue(s32 b);
    s32 NopScriptCommand5B(s32 b);
    s32 ScriptSetCharacterEffect(s32 b);
    s32 ScriptUnfreezeWithLimitsRaised(s32 b);
    s32 ScriptSetCharacterScript(s32 b);
    s32 ScriptTurnToHeading(s32 b);
    s32 ScriptPlaceCharacterAtRecord(s32 b);
    s32 NopScriptCommand3F(s32 b);
    s32 ScriptDeleteSpecies58Members(s32 b);
    s32 ScriptDisableCharacterCollisionFlag(s32 b);
    s32 ScriptExecCapture(s32 b);
    s32 ScriptPushOffsetMapPoint(s32 b);
    s32 ScriptWaitApproachAction(s32 b);
    s32 ScriptWalkCharacterBack(s32 b);
    s32 ScriptPushCharacterOffsetPoint(s32 b);
    s32 ScriptGetParam(s32 b);
    s32 ScriptHasPokemonMember(s32 b);
    s32 ScriptRemoveNpcMemberNoResult(s32 b);
    s32 ScriptCameraToCharacter(s32 b);
    s32 ScriptAddNpcMember(s32 b);
    s32 ScriptRequestModeCheckSystem(s32 b);
    s32 ScriptCountCapturedPokemon(s32 b);
    s32 ScriptPlaceNpcLeftOfPlayer(s32 b);
    s32 ScriptPlaceNpcAboveRightOfPlayer(s32 b);
    s32 ScriptWalkNpcBelowPlayer(s32 b);
    s32 ScriptPlaceNpcBelowPlayer(s32 b);
    s32 ScriptWalkNpcsBelowPlayer(s32 b);
    s32 ScriptPlaceNpcsBelowPlayer(s32 b);
    s32 ScriptGetMissionVariable(s32 b);
    s32 ScriptSetMissionVariable(s32 b);
    s32 ScriptStopCurrentSoundSeq(s32 b);
    s32 ScriptSetBaseSoundSeq(s32 b);
    s32 ScriptStartSoundSeqById(s32 b);
    s32 ScriptWaitCamera(s32 b);
    s32 NopScriptCommand80(s32 b);
    s32 ScriptCameraToNpc(s32 b);
    s32 ScriptCameraToPlayer(s32 b);
    s32 ScriptCameraToMapPoint(s32 b);
    s32 NopScriptCommand7C(s32 b);
    s32 ScriptCameraFollowNpc(s32 b);
    s32 ScriptCameraFollowParty(s32 b);
    s32 ScriptForceCharacterSpawns(s32 b);
    s32 ScriptIsScreenShaking(s32 b);
    s32 ScriptStopShakePattern(s32 b);
    s32 ScriptSpawnPokemonMember(s32 b);
    s32 ScriptRequestMapChangeNoScript(s32 b);
    s32 ScriptRequestMapChange(s32 b);
    s32 ScriptFadeMainScreenToWhiteByParam(s32 b);
    s32 ScriptFadeMainScreenToWhite(s32 b);
    s32 ScriptFadeMainScreenToBlackByParam(s32 b);
    s32 ScriptFadeMainScreenToBlack(s32 b);
    s32 ScriptWaitMainScreenFade(s32 b);
    s32 ScriptFadeInMainScreenByParam(s32 b);
    s32 ScriptWaitScreenShake(s32 b);
    s32 ScriptExecMission(s32 b);
    s32 NopScriptCommand56(s32 b);
    s32 ScriptWalkCharacterToPlayer(s32 b);
    s32 ScriptKeepPlayerTurnedToCharacter(s32 b);
    s32 ScriptSetCharacterId(s32 b);
    s32 ScriptFindPokemonIndex(s32 b);
    s32 ScriptRemoveNpcMember(s32 b);
    s32 ScriptFindNpcIndex(s32 b);
    s32 ScriptWaitPlayerControl(s32 b);
    s32 ScriptGetPlayerIdOrPokemonLimit(s32 b);
    s32 ScriptGetMapPointX(s32 b);
    s32 NopScriptCommand5F(s32 b);
    s32 ScriptResetTrail(s32 b);
    void ScriptReturn();
    s32 ScriptExecCharacterScript(s32 b);
    s32 ScriptSetPlayerWait(s32 b);
    s32 NopScriptCommand54(s32 b);
    s32 ScriptSetPlayerDirection(s32 b);
    s32 ScriptTurnPlayerToNpc(s32 b);
    s32 ScriptSetDirectionUnchecked(s32 b);
    s32 ScriptGetMapPointY(s32 b);
    s32 ScriptSetCharacterControlWait(s32 b);
    s32 ScriptWaitCharacterControl(s32 b);
    s32 ScriptTurnPlayerToDirection(s32 b);
    s32 ScriptWalkPlayerToMapPoint50(s32 b);
    s32 ScriptWalkPlayerToMapPoint(s32 b);
    s32 ScriptGetPlayerCharacterIndex(s32 b);
    s32 ScriptWalkCharacterToMapPoint(s32 b);
    s32 ScriptWaitCharactersApart(s32 b);
    s32 NopScriptCommand30(s32 b);
    s32 ScriptSetCharacterDirection(s32 b);
    s32 ScriptEnableCharacterCollision(s32 b);
    s32 ScriptGetCharacterCollisionFlag(s32 b);
    s32 ScriptStartApproachAction(s32 b);
    s32 ScriptIsCharacterOnScreen(s32 b);
    s32 ScriptFindYakumonoIndex(s32 b);
    s32 ScriptWalkTowardHeading(s32 b);
    s32 ScriptKeepPlayerTurnedToNpc(s32 b);
    s32 ScriptPlaceCharacterAtMapPoint(s32 b);
    s32 ScriptWalkCharacterAhead(s32 b);
    s32 ScriptFreezeWithLimitsRestored(s32 b);
    s32 ScriptHasYakumono(s32 b);
    s32 ScriptSetHelpDoneScript(s32 b);
    s32 ScriptFindNearbyYakumono(s32 b);
    s32 ScriptPlacePlayerAtMapPoint(s32 b);
    s32 ScriptPlayStreamSound(s32 b);
    s32 ScriptPlaceNpcAtMapPoint(s32 b);
    s32 ScriptKeepTurnedToCharacter(s32 b);
    s32 ScriptTurnToCharacter(s32 b);
    s32 ScriptRunPoints(s32 b);
    s32 ScriptWalkPoints(s32 b);
    s32 ScriptRunToMapPoint(s32 b);
    s32 ScriptWalkToMapPoint(s32 b);
    s32 ScriptSpawnNpcMember(s32 b);
    void ScriptPop();
    void ScriptPopToLocal();
    s32 NopScriptCommand2F(s32 b);
    s32 ScriptCountCapturedPokemonOfId(s32 b);
    s32 ScriptSpawnYakumono(s32 b);
    s32 ScriptClearEnabledFlag1(s32 b);
    s32 ScriptSetEnabledFlag1(s32 b);
    s32 ScriptClearCaptureEndScript(s32 b);
    s32 ScriptSetCaptureEndScript(s32 b);
    s32 ScriptChooseFromMenu(s32 b);
    s32 ScriptCloseOwnMessage(s32 b);
    s32 ScriptShowMessage(s32 b);
    s32 ScriptCloseMessage(s32 b);
    s32 ScriptShowSpeakerMessage(s32 b);
    s32 NopScriptCommand23(s32 b);
    s32 NopScriptCommand22(s32 b);
    s32 NopScriptCommand21(s32 b);
    s32 NopScriptCommand20(s32 b);
    s32 NopScriptCommand1F(s32 b);
    s32 NopScriptCommand1E(s32 b);
    s32 NopScriptCommand1D(s32 b);
    s32 ScriptClearFreezeFlag4(s32 b);
    s32 ScriptSetFreezeFlag4(s32 b);
    s32 ScriptRestoreAllPriorityLimits(s32 b);
    s32 ScriptRaiseAllPriorityLimits(s32 b);
    s32 ScriptWait(s32 b);
    s32 ScriptWaitForThread(s32 b);
    s32 ScriptStartThread(s32 b);
    s32 ScriptSetThreadScript(s32 b);
    s32 ScriptBitNot(s32 b);
    s32 ScriptLogicalNot(s32 b);
    s32 ScriptNegate(s32 b);
    s32 ScriptShiftRight(s32 b);
    s32 ScriptShiftLeft(s32 b);
    s32 ScriptLess(s32 b);
    s32 ScriptGreater(s32 b);
    s32 ScriptNotEqual(s32 b);
    s32 ScriptEqual(s32 b);
    s32 ScriptLessOrEqual(s32 b);
    s32 ScriptGreaterOrEqual(s32 b);
    s32 ScriptLogicalOr(s32 b);
    s32 ScriptLogicalAnd(s32 b);
    s32 ScriptBitXor(s32 b);
    s32 ScriptBitOr(s32 b);
    s32 ScriptBitAnd(s32 b);
    s32 ScriptModulo(s32 b);
    s32 ScriptDivide(s32 b);
    s32 ScriptMultiply(s32 b);
    s32 ScriptSubtract(s32 b);
    s32 ScriptAdd(s32 b);
    s32 ScriptStartShakePattern(s32 b);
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
    s32 ScriptFadeInMainScreen(s32 b);
    s32 ScriptGetPlayerMapId(s32 b);
    void ScriptPushLocal();
    void ScriptPushWord();
    void ScriptPushHalf();
    void ScriptPushByte();
    s32 ScriptRandomBelow(s32 b);
    void ScriptAllocLocals();
    s32 ScriptRemoveKind1PokemonMember(s32 b);
    s32 ScriptExecMap(s32 b);
    s32 ScriptDeletePokemon(s32 b);
    s32 ScriptSpawnPokemon(s32 b);
    s32 ScriptRequestCapture(s32 b);
    s32 ScriptIsPartyMember(s32 b);
    s32 ScriptDeletePokemonMembers(s32 b);
    s32 ScriptRunCharacterToMapPoint(s32 b);
    s32 ScriptGetCharacterIdOrIndex(s32 b);
    s32 ScriptRemovePartyMember(s32 b);
    s32 ScriptSetCharacterHeadingToPoint(s32 b);
    s32 ScriptEnableCharacterCollisionFlag(s32 b);
    s32 ScriptRequestPairCapture(s32 b);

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
