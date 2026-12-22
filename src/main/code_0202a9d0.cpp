#include "main/code_0202a9d0.h"

#pragma thumb off

void LinkObjAtHead(Unk0202a3f0 *obj, Unk0202a3f0 **head, Unk0202a3f0 **tail) {
    if (*head != NULL) {
        (*head)->mPrev = obj;
        obj->mNext = *head;
    } else {
        obj->mNext = NULL;
    }
    obj->mPrev = NULL;
    *head = obj;
    if (*tail == NULL) {
        *tail = obj;
    }
}

void LinkObjAtTail(Unk0202a3f0 *obj, Unk0202a3f0 **head, Unk0202a3f0 **tail) {
    if (*tail != NULL) {
        (*tail)->mNext = obj;
        obj->mPrev = *tail;
    } else {
        obj->mPrev = NULL;
    }
    obj->mNext = NULL;
    *tail = obj;
    if (*head == NULL) {
        *head = obj;
    }
}
