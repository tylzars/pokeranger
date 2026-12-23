#include "main/code_02045a44.h"
#include "main/code_02045bc0.h"

#pragma thumb off

void LinkTPTarget(TPTargetMgr *list, TPTarget *node) {
    node->mUnk_04 = list->mHead;
    if (node->mUnk_04 != NULL) {
        node->mUnk_04->mUnk_08 = node;
    }
    node->mUnk_08 = NULL;
    list->mHead = node;
}

void UnlinkTPTarget(TPTargetMgr *list, TPTarget *node) {
    if (node->mUnk_04 != NULL) {
        node->mUnk_04->mUnk_08 = node->mUnk_08;
    }
    if (node->mUnk_08 != NULL) {
        node->mUnk_08->mUnk_04 = node->mUnk_04;
    }
    if (list->mHead == node) {
        list->mHead = node->mUnk_04;
    }
}
