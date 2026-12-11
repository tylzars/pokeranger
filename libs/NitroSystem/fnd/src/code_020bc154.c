#include "code_020bc154.h"
#include "linked_list_init.h"

// Adds object at the end of list; an empty list gets it as its only object.
void NNS_FndAppendListObject(NNSFndList *list, void *object) {
    NNSFndLink *links;

    if (list->mHead == 0) {
        SetFirstObject(list, object);
        return;
    }
    links = OFFSET_PTR(NNSFndLink, object, list->mLinkOffset);
    links->mPrevObject = list->mTail;
    links->mNextObject = 0;
    (OFFSET_PTR(NNSFndLink, list->mTail, list->mLinkOffset))->mNextObject = object;
    list->mTail = object;
    list->mCount++;
}

// Adds object at the start of list; an empty list gets it as its only object.
void NNS_FndPrependListObject(NNSFndList *list, void *object) {
    NNSFndLink *links;

    if (list->mHead == 0) {
        SetFirstObject(list, object);
        return;
    }
    links = OFFSET_PTR(NNSFndLink, object, list->mLinkOffset);
    links->mPrevObject = 0;
    links->mNextObject = list->mHead;
    (OFFSET_PTR(NNSFndLink, list->mHead, list->mLinkOffset))->mPrevObject = object;
    list->mHead = object;
    list->mCount++;
}

// Puts object in front of target; a NULL target appends it at the end.
void NNS_FndInsertListObject(NNSFndList *list, void *target, void *object) {
    u32 linkOffset;
    NNSFndLink *links;
    void *prevElement;

    if (target == 0) {
        NNS_FndAppendListObject(list, object);
        return;
    }
    if (target == list->mHead) {
        NNS_FndPrependListObject(list, object);
        return;
    }
    linkOffset = list->mLinkOffset;
    links = OFFSET_PTR(NNSFndLink, object, linkOffset);
    prevElement = (OFFSET_PTR(NNSFndLink, target, linkOffset))->mPrevObject;
    links->mPrevObject = prevElement;
    links->mNextObject = target;
    (OFFSET_PTR(NNSFndLink, prevElement, linkOffset))->mNextObject = object;
    (OFFSET_PTR(NNSFndLink, target, list->mLinkOffset))->mPrevObject = object;
    list->mCount++;
}

// Unlinks object from list and clears its links.
void NNS_FndRemoveListObject(NNSFndList *list, void *object) {
    NNSFndLink *links;
    void *neighbor;

    links = OFFSET_PTR(NNSFndLink, object, list->mLinkOffset);
    neighbor = links->mPrevObject;
    if (neighbor == 0) {
        list->mHead = links->mNextObject;
    } else {
        (OFFSET_PTR(NNSFndLink, neighbor, list->mLinkOffset))->mNextObject = links->mNextObject;
    }
    neighbor = links->mNextObject;
    if (neighbor == 0) {
        list->mTail = links->mPrevObject;
    } else {
        (OFFSET_PTR(NNSFndLink, neighbor, list->mLinkOffset))->mPrevObject = links->mPrevObject;
    }
    links->mPrevObject = 0;
    links->mNextObject = 0;
    list->mCount--;
}
