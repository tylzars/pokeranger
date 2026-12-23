#include "main/code_0209b0fc.h"
#include "main/code_02003260.h"
#include "code_020c80ec.h"
#include "main/code_02007818.h"
#include "main/code_0209b2f0.h"

#pragma thumb on

// takes a free thread, gives it the owner and script and moves it to the running list
Unk0209b244B *func_0209b2a4(Unk0209b1a4 *mgr, s32 scriptId, Unk02003260A *owner, u32 runByMgr) {
    Unk0209b244B *thread = (Unk0209b244B *) func_0209b0fc(mgr, &mgr->mUnk_0c);
    if (thread != NULL) {
        SetCharacterHandle(&thread->mUnk_154, owner);
        thread->mUnk_0c = runByMgr;
        func_0209b244(mgr, thread, scriptId);
        func_0209b108(mgr, mgr, (Unk0209b118 *) thread);
    } else {
        OS_Terminate();
    }
    return thread;
}

void func_0209b284(Unk0209b1a4 *mgr, Unk0209b118 *thread) {
    RemoveListNode(mgr, mgr, thread);
    func_0209b108(mgr, &mgr->mUnk_0c, thread);
}

#pragma thumb on

void func_0209b244(Unk0209b1a4 *mgr, Unk0209b244B *thread, s32 scriptId) {
    thread->mUnk_1c = GetScriptCode(mgr, scriptId);
    thread->mUnk_14 = thread->mUnk_1c;
    thread->mUnk_20 = GetScriptSize(mgr, scriptId);
    thread->mUnk_28 = -1;
    thread->mUnk_2c = -1;
    thread->mUnk_30 = 30;
    thread->mUnk_13c = -1;
    thread->mUnk_150 = -1;
    thread->mUnk_24 = 0;
}

#pragma thumb on

s32 func_0209b1e4(Unk0209b1a4 *mgr, s32 threadNo) {
    Unk0209b244B *thread = (Unk0209b244B *) mgr->mUnk_00;
    s32 i;
    for (i = 0; i < mgr->mUnk_08; i++) {
        if (thread->mUnk_15c == threadNo && func_0209b758(thread) != 0) {
            return TRUE;
        }
        thread = thread->mUnk_04;
    }
    thread = (Unk0209b244B *) mgr->mUnk_0c.mUnk_00;
    for (i = 0; i < mgr->mUnk_0c.mUnk_08; i++) {
        if (thread->mUnk_15c == threadNo && func_0209b758(thread) != 0) {
            return TRUE;
        }
        thread = thread->mUnk_04;
    }
    return FALSE;
}

s32 func_0209b1dc(Unk0209b1a4 *mgr, s32 index) {
    return mgr->mUnk_24[index];
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

u32 *GetScriptCode(Unk0209b1a4 *mgr, s32 scriptId) {
    u32 *code = NULL;
    if (mgr->mUnk_1c != NULL) {
        code = &mgr->mUnk_1c[scriptId + 1]->mUnk_04;
    }
    return code;
}

u32 GetScriptSize(Unk0209b1a4 *mgr, s32 scriptId) {
    u32 size = 0;
    if (mgr->mUnk_1c != NULL) {
        size = mgr->mUnk_1c[scriptId + 1]->mUnk_00;
    }
    return size;
}

void LinkListNodeAfter(void *mgr, Unk0209b118 *prevNode, Unk0209b118 *node) {
    node->mUnk_00 = prevNode;
    node->mUnk_04 = prevNode->mUnk_04;
    prevNode->mUnk_04->mUnk_00 = node;
    prevNode->mUnk_04 = node;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

// with no trailNode appends leadNode; with no leadNode links trailNode after the first node and makes it first
Unk0209b118 *InsertListNode(void *mgr, Unk0209b118B *list, Unk0209b118 *leadNode, Unk0209b118 *trailNode) {
    list->mUnk_08++;
    if (trailNode == NULL) {
        if (list->mUnk_04) {
            LinkListNodeAfter(mgr, list->mUnk_04, leadNode);
        } else {
            leadNode->mUnk_00 = leadNode;
            leadNode->mUnk_04 = leadNode;
            list->mUnk_00 = leadNode;
        }
        list->mUnk_04 = leadNode;
        return list->mUnk_04;
    }
    if (leadNode == NULL) {
        if (list->mUnk_00) {
            LinkListNodeAfter(mgr, list->mUnk_00, trailNode);
        } else {
            trailNode->mUnk_00 = trailNode;
            trailNode->mUnk_04 = trailNode;
            list->mUnk_04 = trailNode;
        }
        list->mUnk_00 = trailNode;
        return list->mUnk_00;
    }
    LinkListNodeAfter(mgr, leadNode, trailNode);
    return trailNode;
}

#pragma thumb on

Unk0209b118 *RemoveListNode(void *mgr, Unk0209b118B *list, Unk0209b118 *node) {
    list->mUnk_08 = list->mUnk_08 - 1;
    if (list->mUnk_08 != 0) {
        Unk0209b118 *end = list->mUnk_00;
        if (end == node) {
            list->mUnk_00 = end->mUnk_04;
        }
        end = list->mUnk_04;
        if (end == node) {
            list->mUnk_04 = end->mUnk_00;
        }
        node->mUnk_04->mUnk_00 = node->mUnk_00;
        node->mUnk_00->mUnk_04 = node->mUnk_04;
    } else {
        list->mUnk_00 = NULL;
        list->mUnk_04 = NULL;
    }
    return node;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

Unk0209b118 *func_0209b108(void *mgr, Unk0209b118B *list, Unk0209b118 *node) {
    return InsertListNode(mgr, list, node, NULL);
}

#pragma thumb on

Unk0209b118 *func_0209b0fc(void *mgr, Unk0209b118B *list) {
    return RemoveListNode(mgr, list, list->mUnk_04);
}
