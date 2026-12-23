#include "main/code_0202a9d0.h"

#pragma thumb off

void LinkObjAtHead(Obj *obj, Obj **head, Obj **tail) {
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

void LinkObjAtTail(Obj *obj, Obj **head, Obj **tail) {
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
