#include "main/code_0206f484.h"

#pragma thumb on

void PushEffectColorAnim(EffectColorAnim *anim, EffectColorAnimList *list) {
    if (list->mHead != NULL) {
        list->mHead->mPrev = anim;
        anim->mNext = list->mHead;
    } else {
        anim->mNext = NULL;
    }
    anim->mPrev = NULL;
    list->mHead = anim;
}

void RemoveEffectColorAnim(EffectColorAnim *anim, EffectColorAnimList *list) {
    if (anim->mNext != NULL) {
        anim->mNext->mPrev = anim->mPrev;
    }
    if (anim->mPrev != NULL) {
        anim->mPrev->mNext = anim->mNext;
    } else if (list->mHead == anim) {
        list->mHead = anim->mNext;
    }
    anim->mPrev = NULL;
    anim->mNext = anim->mPrev;
}
