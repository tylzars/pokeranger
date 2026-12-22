#include "main/hsn.h"

#pragma thumb on

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

void HSN::ObjLinkM<HSN::HeapBase>::func_v8() {
    HSN::ObjLinkM<HSN::HeapBase> *prev = mUnk_08;
    if (prev == NULL) {
        mUnk_04->mUnk_08 = mUnk_0c;
        Mgr *headList = mUnk_04;
        HSN::ObjLinkM<HSN::HeapBase> *head = headList->mUnk_08;
        if (head != NULL) {
            head->mUnk_08 = NULL;
        }
    } else {
        prev->mUnk_0c = mUnk_0c;
    }
    HSN::ObjLinkM<HSN::HeapBase> *next = mUnk_0c;
    if (next == NULL) {
        mUnk_04->mUnk_0c = mUnk_08;
        Mgr *tailList = mUnk_04;
        HSN::ObjLinkM<HSN::HeapBase> *tail = tailList->mUnk_0c;
        if (tail != NULL) {
            tail->mUnk_0c = NULL;
        }
    } else {
        next->mUnk_08 = mUnk_08;
    }
    mUnk_0c = NULL;
    mUnk_08 = mUnk_0c;
    mUnk_04->mUnk_04--;
    mUnk_04 = NULL;
}

void HSN::ObjLinkM<HSN::HeapBase>::func_v7(Mgr *list) {
    mUnk_04 = list;
    if (list->mUnk_08 != NULL) {
        mUnk_08 = list->mUnk_0c;
        list->mUnk_0c->mUnk_0c = this;
        list->mUnk_0c = this;
    } else {
        list->mUnk_0c = this;
        list->mUnk_08 = list->mUnk_0c;
    }
    list->mUnk_04++;
}

void HSN::ObjLinkM<HSN::HeapBase>::func_v6(Mgr *list) {
    mUnk_04 = list;
    HSN::ObjLinkM<HSN::HeapBase> *head = list->mUnk_08;
    if (head != NULL) {
        mUnk_0c = head;
        list->mUnk_08->mUnk_08 = this;
        list->mUnk_08 = this;
    } else {
        list->mUnk_0c = this;
        list->mUnk_08 = list->mUnk_0c;
    }
    list->mUnk_04++;
}

void HSN::ObjLinkM<HSN::HeapBase>::func_v5(Mgr *list) {
    func_v7(list);
}

HSN::ObjLinkM<HSN::HeapBase> *HSN::ObjLinkM<HSN::HeapBase>::func_v4() {
    return mUnk_0c;
}

HSN::ObjLinkM<HSN::HeapBase> *HSN::ObjLinkM<HSN::HeapBase>::func_v3() {
    return mUnk_08;
}

static void func_02001348_inline(HSN::ObjLinkM<HSN::HeapBase> *a) {
    a->~ObjLinkM();
}

#pragma thumb off
