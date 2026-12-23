#include "main/code_02045a44.h"

#pragma thumb off

void LinkTPTarget(Unk02045a44A *list, Unk02045a44B *node) {
    node->mNext = list->mHead;
    if (node->mNext != NULL) {
        node->mNext->mPrev = node;
    }
    node->mPrev = NULL;
    list->mHead = node;
}

void UnlinkTPTarget(Unk02045a44A *list, Unk02045a44B *node) {
    if (node->mNext != NULL) {
        node->mNext->mPrev = node->mPrev;
    }
    if (node->mPrev != NULL) {
        node->mPrev->mNext = node->mNext;
    }
    if (list->mHead == node) {
        list->mHead = node->mNext;
    }
}
