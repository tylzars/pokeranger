#pragma once

#include "types.h"
#include "main/code_02058828.h"
#include "main/code_02003260G.h"
#include "main/code_020b7ac8.h"
#include "main/code_02096248.h"
#include "main/code_020027b8.h"
#include "main/code_02003260.h"
#include "main/code_0209b054.h"

// a link of a circular list; a NodeList holds the first and last
struct ListNode {
    /* 0x00 */ ListNode *mPrev;
    /* 0x04 */ ListNode *mNext;
};

struct NodeList {
    /* 0x00 */ ListNode *mFirst;
    /* 0x04 */ ListNode *mLast;
    /* 0x08 */ s32 mCount;
};

ListNode *RemoveListNode(void *mgr, NodeList *list, ListNode *node);

ListNode *RemoveLastListNode(void *mgr, NodeList *list);

struct ScriptRecord {
    /* 0x00 */ u32 mSize;
    /* 0x04 */ u8 mCode[4];
};

struct ScriptMgr : public NodeList {
    /* 0x0c */ NodeList mFreeThreads;
    /* 0x18 */ void *mScriptData;
    /* 0x1c */ ScriptRecord **mScripts;
    /* 0x20 */ void *mParamData;
    /* 0x24 */ s32 *mParams;
    /* 0x28 */ s32 mScriptCount;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ MapPoint mUnk_30[0x80];
    /* 0x430 */ s32 mUnk_430;
    /* 0x434 */ s32 mPokemonEntries[8];
    /* 0x454 */ s32 mCaptureFlags;
    /* 0x458 */ s32 mUnk_458;
    /* 0x45c */ s32 mUnk_45c;
    /* 0x460 */ s32 mUnk_460;
    /* 0x464 */ s32 mUnk_464;
    /* 0x468 */ s16 mUnk_468;
    /* 0x46a */ u8 pad_46a[0x2];
};

void LinkListNodeAfter(void *mgr, ListNode *prevNode, ListNode *node);
u32 GetScriptSize(ScriptMgr *mgr, s32 scriptId);
u8 *GetScriptCode(ScriptMgr *mgr, s32 scriptId);

ListNode *InsertListNode(void *mgr, NodeList *list, ListNode *leadNode, ListNode *trailNode);

ListNode *AppendListNode(void *mgr, NodeList *list, ListNode *node);

struct ThreadOwnerRef : public CharacterHandle {
    ThreadOwnerRef() {
        mCharacter = 0;
    }
};

class MessageWindow;

struct ScriptThread {
    ScriptThread(ScriptMgr *a, s32 b)
        : mPrev(0), mNext(0), mScriptMgr(a), mThreadNo(b), mPartyIndex(0), mUnk_164(0), mUnk_168(0), mUnk_16c(0) {
        mMessageWidth = 0;
        mMessageLines = 0;
        mMessageWindow = 0;
        mMessagePosition = 0xff;
    }

    static void *operator new(unsigned long a) {
        return ::operator new(a);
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
    s32 func_0209e674(s32 b);
    s32 func_0209cfd4(s32 b);
    s32 ScriptResetCameraToPlayer(s32 b);
    s32 func_0209cb24(s32 b);
    s32 ScriptShowCharacterMessage(s32 b);
    s32 func_020a2fac(s32 b);
    s32 ScriptWaitBothCharacterControls(s32 b);
    s32 ScriptStartCharacterApproach(s32 b);
    s32 ScriptProcessTargetCharacter(s32 b);
    s32 ScriptGetCoordinate(s32 b);
    s32 ScriptFindCharacterIndex(s32 b);
    s32 func_0209ced4(s32 b);
    s32 ScriptGetPartnerSpecies(s32 b);
    s32 ScriptSpawnPokemonWithId(s32 b);
    s32 func_020a3a50(s32 b);
    s32 ScriptDeletePartyMember(s32 b);
    s32 ScriptWaitActionControl(s32 b);
    s32 ScriptIsCharacterHidden(s32 b);
    s32 func_020a3884(s32 b);
    s32 ScriptPushMapPoint(s32 b);
    s32 ScriptHideCharacter(s32 b);
    s32 ScriptRemoveCharacterScript(s32 b);
    s32 ScriptSetMessagePosition(s32 b);
    s32 ScriptHasNpcMember(s32 b);
    s32 func_020a3954(s32 b);
    s32 ScriptGetCaptureResult(s32 b);
    s32 ScriptExecIdleAndDelayedScript(s32 b);
    s32 ScriptSetPlayerHpOrRevives(s32 b);
    s32 func_020a2084(s32 b);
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
    s32 func_020a321c(s32 b);
    s32 ScriptGetPlayerHpOrRevives(s32 b);
    s32 ScriptStartShakePattern2(s32 b);
    s32 func_020a3224(s32 b);
    s32 func_020a2fb4(s32 b);
    s32 ScriptEnablePlayerAnimUpdates(s32 b);
    s32 ScriptDisablePlayerAnimUpdates(s32 b);
    s32 func_020a30e8(s32 b);
    s32 ScriptShowCharacter(s32 b);
    s32 ScriptDropValue(s32 b);
    s32 func_020a3220(s32 b);
    s32 func_020a3b44(s32 b);
    s32 ScriptUnfreezeWithLimitsRaised(s32 b);
    s32 ScriptSetCharacterScript(s32 b);
    s32 ScriptTurnToHeading(s32 b);
    s32 func_020a375c(s32 b);
    s32 func_020a3b40(s32 b);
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
    s32 func_020a200c(s32 b);
    s32 func_020a2064(s32 b);
    s32 ScriptCountCapturedPokemon(s32 b);
    s32 func_020a212c(s32 b);
    s32 func_020a21c8(s32 b);
    s32 func_020a2268(s32 b);
    s32 func_020a2310(s32 b);
    s32 func_020a23ac(s32 b);
    s32 func_020a24c4(s32 b);
    s32 func_020a25c4(s32 b);
    s32 func_020a25f4(s32 b);
    s32 ScriptStopCurrentSoundSeq(s32 b);
    s32 ScriptSetBaseSoundSeq(s32 b);
    s32 ScriptStartSoundSeqById(s32 b);
    s32 func_020a26a8(s32 b);
    s32 func_020a26e4(s32 b);
    s32 func_020a26e8(s32 b);
    s32 func_020a2764(s32 b);
    s32 func_020a27e0(s32 b);
    s32 func_020a2844(s32 b);
    s32 func_020a2848(s32 b);
    s32 func_020a28ac(s32 b);
    s32 func_020a28e4(s32 b);
    s32 func_020a28fc(s32 b);
    s32 func_020a2964(s32 b);
    s32 ScriptSpawnPokemonMember(s32 b);
    s32 func_020a2a04(s32 b);
    s32 func_020a2a3c(s32 b);
    s32 func_020a2a7c(s32 b);
    s32 func_020a2aa8(s32 b);
    s32 func_020a2acc(s32 b);
    s32 func_020a2af8(s32 b);
    s32 func_020a2b1c(s32 b);
    s32 func_020a2b3c(s32 b);
    s32 ScriptWaitScreenShake(s32 b);
    s32 func_0209dfa0(s32 b);
    s32 func_020a33c4(s32 b);
    s32 ScriptWalkCharacterToPlayer(s32 b);
    s32 ScriptKeepPlayerTurnedToCharacter(s32 b);
    s32 ScriptSetCharacterId(s32 b);
    s32 func_020a36b0(s32 b);
    s32 func_020a2dfc(s32 b);
    s32 func_020a36e0(s32 b);
    s32 func_020a2eb8(s32 b);
    s32 func_020a2f00(s32 b);
    s32 ScriptGetMapPointX(s32 b);
    s32 func_020a2fb0(s32 b);
    s32 ScriptResetTrail(s32 b);
    void ScriptReturn();
    s32 ScriptExecCharacterScript(s32 b);
    s32 func_020a353c(s32 b);
    s32 func_020a3448(s32 b);
    s32 func_020a32f0(s32 b);
    s32 func_020a344c(s32 b);
    s32 ScriptSetDirectionUnchecked(s32 b);
    s32 ScriptGetMapPointY(s32 b);
    s32 ScriptSetCharacterControlWait(s32 b);
    s32 ScriptWaitCharacterControl(s32 b);
    s32 func_020a34cc(s32 b);
    s32 func_020a3580(s32 b);
    s32 func_020a3600(s32 b);
    s32 func_020a3710(s32 b);
    s32 ScriptWalkCharacterToMapPoint(s32 b);
    s32 func_020a37e8(s32 b);
    s32 NopScriptCommand30(s32 b);
    s32 func_020a3a90(s32 b);
    s32 func_020a3920(s32 b);
    s32 ScriptGetCharacterCollisionFlag(s32 b);
    s32 ScriptStartApproachAction(s32 b);
    s32 ScriptIsCharacterOnScreen(s32 b);
    s32 func_020a3680(s32 b);
    s32 ScriptWalkTowardHeading(s32 b);
    s32 func_020a33c8(s32 b);
    s32 func_020a3adc(s32 b);
    s32 ScriptWalkCharacterAhead(s32 b);
    s32 ScriptFreezeWithLimitsRestored(s32 b);
    s32 func_020a2c00(s32 b);
    s32 func_020a2c38(s32 b);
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
    s32 func_020a1f6c(s32 b);
    void ScriptPop();
    void ScriptPopToLocal();
    s32 NopScriptCommand2F(s32 b);
    s32 ScriptCountCapturedPokemonOfId(s32 b);
    s32 func_020a2b8c(s32 b);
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
    s32 func_020a29b0(s32 b);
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
    s32 func_020a2b68(s32 b);
    s32 ScriptGetPlayerMapId(s32 b);
    void ScriptPushLocal();
    void ScriptPushWord();
    void ScriptPushHalf();
    void ScriptPushByte();
    s32 ScriptRandomBelow(s32 b);
    void ScriptAllocLocals();
    s32 func_020a2c84(s32 b);
    s32 func_0209d900(s32 b);
    s32 func_020a2d4c(s32 b);
    s32 func_020a2d88(s32 b);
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
    /* 010 */ s32 mUnk_10;
    /* 014 */ u8 *mPc;
    /* 018 */ u8 pad_018[4];
    /* 01c */ u8 *mCode;
    /* 020 */ u32 mCodeSize;
    /* 024 */ s32 mWaitTimer;
    /* 028 */ s32 mStackTop;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mFrameBase;
    /* 034 */ s32 mStack[20];
    /* 084 */ s32 mUnk_84[30];
    /* 0fc */ s32 mUnk_fc[16];
    /* 13c */ s32 mCallStackTop;
    /* 140 */ s32 mUnk_140[4];
    /* 150 */ s32 mSwitchStackTop;
    /* 154 */ ThreadOwnerRef mOwner;
    /* 15c */ s32 mThreadNo;
    /* 160 */ s32 mPartyIndex;
    /* 164 */ s32 mUnk_164;
    /* 168 */ s32 mUnk_168;
    /* 16c */ s32 mUnk_16c;
    /* 170 */ MapFgmHandle mMapFgm;
    /* 190 */ MessageWindow *mMessageWindow;
    /* 194 */ u8 mMessagePosition;
    /* 195 */ u8 pad_195[0x3];
    /* 198 */ s32 mMessageWidth;
    /* 19c */ s32 mMessageLines;
};

void SetThreadScript(ScriptMgr *mgr, ScriptThread *thread, s32 scriptId);

s32 GetScriptParam(ScriptMgr *mgr, s32 index);
s32 IsScriptThreadFinished(ScriptMgr *mgr, s32 threadNo);

void StopScriptThread(ScriptMgr *mgr, ListNode *thread);
ScriptThread *StartScriptThread(ScriptMgr *mgr, s32 scriptId, Unk02003260A *owner, u32 runByMgr);
