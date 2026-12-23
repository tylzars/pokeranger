#include "main/code_0209b0fc.h"
#include "main/code_02003260.h"
#include "code_020c80ec.h"
#include "main/code_02007818.h"
#include "main/code_0209b2f0.h"

#pragma thumb on

// takes a free thread, gives it the owner and script and moves it to the running list
ScriptThread *StartScriptThread(ScriptMgr *mgr, s32 scriptId, Unk02003260A *owner, u32 runByMgr) {
    ScriptThread *thread = (ScriptThread *) RemoveLastListNode(mgr, &mgr->mFreeThreads);
    if (thread != NULL) {
        SetCharacterHandle(&thread->mOwner, owner);
        thread->mRunByMgr = runByMgr;
        SetThreadScript(mgr, thread, scriptId);
        AppendListNode(mgr, mgr, (ListNode *) thread);
    } else {
        OS_Terminate();
    }
    return thread;
}

void StopScriptThread(ScriptMgr *mgr, ListNode *thread) {
    RemoveListNode(mgr, mgr, thread);
    AppendListNode(mgr, &mgr->mFreeThreads, thread);
}

#pragma thumb on

void SetThreadScript(ScriptMgr *mgr, ScriptThread *thread, s32 scriptId) {
    thread->mCode = GetScriptCode(mgr, scriptId);
    thread->mPc = thread->mCode;
    thread->mCodeSize = GetScriptSize(mgr, scriptId);
    thread->mStackTop = -1;
    thread->mUnk_2c = -1;
    thread->mFrameBase = 30;
    thread->mCallStackTop = -1;
    thread->mSwitchStackTop = -1;
    thread->mWaitTimer = 0;
}

#pragma thumb on

s32 IsScriptThreadFinished(ScriptMgr *mgr, s32 threadNo) {
    ScriptThread *thread = (ScriptThread *) mgr->mFirst;
    s32 i;
    for (i = 0; i < mgr->mCount; i++) {
        if (thread->mThreadNo == threadNo && IsThreadAtScriptEnd(thread) != 0) {
            return TRUE;
        }
        thread = thread->mNext;
    }
    thread = (ScriptThread *) mgr->mFreeThreads.mFirst;
    for (i = 0; i < mgr->mFreeThreads.mCount; i++) {
        if (thread->mThreadNo == threadNo && IsThreadAtScriptEnd(thread) != 0) {
            return TRUE;
        }
        thread = thread->mNext;
    }
    return FALSE;
}

s32 GetScriptParam(ScriptMgr *mgr, s32 index) {
    return mgr->mParams[index];
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u8 *GetScriptCode(ScriptMgr *mgr, s32 scriptId) {
    u8 *code = NULL;
    if (mgr->mScripts != NULL) {
        code = mgr->mScripts[scriptId + 1]->mCode;
    }
    return code;
}

u32 GetScriptSize(ScriptMgr *mgr, s32 scriptId) {
    u32 size = 0;
    if (mgr->mScripts != NULL) {
        size = mgr->mScripts[scriptId + 1]->mSize;
    }
    return size;
}

void LinkListNodeAfter(void *mgr, ListNode *prevNode, ListNode *node) {
    node->mPrev = prevNode;
    node->mNext = prevNode->mNext;
    prevNode->mNext->mPrev = node;
    prevNode->mNext = node;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

// with no trailNode appends leadNode; with no leadNode links trailNode after the first node and makes it first
ListNode *InsertListNode(void *mgr, NodeList *list, ListNode *leadNode, ListNode *trailNode) {
    list->mCount++;
    if (trailNode == NULL) {
        if (list->mLast) {
            LinkListNodeAfter(mgr, list->mLast, leadNode);
        } else {
            leadNode->mPrev = leadNode;
            leadNode->mNext = leadNode;
            list->mFirst = leadNode;
        }
        list->mLast = leadNode;
        return list->mLast;
    }
    if (leadNode == NULL) {
        if (list->mFirst) {
            LinkListNodeAfter(mgr, list->mFirst, trailNode);
        } else {
            trailNode->mPrev = trailNode;
            trailNode->mNext = trailNode;
            list->mLast = trailNode;
        }
        list->mFirst = trailNode;
        return list->mFirst;
    }
    LinkListNodeAfter(mgr, leadNode, trailNode);
    return trailNode;
}

#pragma thumb on

ListNode *RemoveListNode(void *mgr, NodeList *list, ListNode *node) {
    list->mCount = list->mCount - 1;
    if (list->mCount != 0) {
        ListNode *end = list->mFirst;
        if (end == node) {
            list->mFirst = end->mNext;
        }
        end = list->mLast;
        if (end == node) {
            list->mLast = end->mPrev;
        }
        node->mNext->mPrev = node->mPrev;
        node->mPrev->mNext = node->mNext;
    } else {
        list->mFirst = NULL;
        list->mLast = NULL;
    }
    return node;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

ListNode *AppendListNode(void *mgr, NodeList *list, ListNode *node) {
    return InsertListNode(mgr, list, node, NULL);
}

#pragma thumb on

ListNode *RemoveLastListNode(void *mgr, NodeList *list) {
    return RemoveListNode(mgr, list, list->mLast);
}
