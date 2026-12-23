#include "main/code_02045a44.h"
#include "main/code_02045bc0.h"

#pragma thumb off

void LinkTPTarget(TPTargetMgr *list, TPTarget *node) {
    node->mNextTPTarget = list->mHead;
    if (node->mNextTPTarget != NULL) {
        node->mNextTPTarget->mPrevTPTarget = node;
    }
    node->mPrevTPTarget = NULL;
    list->mHead = node;
}

void UnlinkTPTarget(TPTargetMgr *list, TPTarget *node) {
    if (node->mNextTPTarget != NULL) {
        node->mNextTPTarget->mPrevTPTarget = node->mPrevTPTarget;
    }
    if (node->mPrevTPTarget != NULL) {
        node->mPrevTPTarget->mNextTPTarget = node->mNextTPTarget;
    }
    if (list->mHead == node) {
        list->mHead = node->mNextTPTarget;
    }
}
