#pragma once

#include "types.h"
#include "File/data_file_entries.h"

// A running effect color script.
typedef struct EffectColorAnim {
    EffectColorAnim();

    /* 00 */ u8 *mScript;
    /* 04 */ struct EffectColorAnim *mNext;
    /* 08 */ struct EffectColorAnim *mPrev;
    /* 0c */ u16 mCommandIndex;
    /* 0e */ u16 mWaitTimer;
    /* 10 */ u16 mLoopsRemaining;
    /* 12 */ u16 mLoopStartIndex;
    /* 14 */ u8 mFlags;
    /* 15 */ u8 mColor[4];
    /* 19 */ u8 mTargetColor[4];
    /* 1d */ u8 mStartColor[4];
    /* 21 */ u8 mColorFadeFrameCount;
    /* 22 */ u8 mLevelFadeFrameCount;
    /* 23 */ u8 mColorFadeFrames;
    /* 24 */ u8 mLevelFadeFrames;
    /* 25 */ u8 pad_25[3];
} EffectColorAnim;

typedef struct EffectColorAnimList {
    /* 00 */ EffectColorAnim *mHead;
} EffectColorAnimList;

void RemoveEffectColorAnim(EffectColorAnim *anim, EffectColorAnimList *list);
void PushEffectColorAnim(EffectColorAnim *anim, EffectColorAnimList *list);

struct EffectColorAnimPool {
    /* 00 */ EffectColorAnim *mAnims;
    /* 04 */ EffectColorAnimList mUsedList;
    /* 08 */ EffectColorAnimList mFreeList;
    /* 0c */ DataFile *mScriptTable;
    /* 10 */ void *mScriptFile;
};

void StopEffectColorAnim(EffectColorAnimPool *pool, EffectColorAnim *anim);

void ResetEffectColorAnim(EffectColorAnim *anim);
u8 BlendColorChannel(s32 ratio, s32 target, s32 start);
BOOL AdvanceEffectColorAnim(EffectColorAnim *anim);
EffectColorAnim *StartEffectColorAnim(EffectColorAnimPool *pool, s32 scriptId);

struct EffectColorAnimMgr : public EffectColorAnimPool {
    EffectColorAnimMgr();
    ~EffectColorAnimMgr();
};
