#include "Effect/effect_color_anim.h"
#include "Effect/effect_color_anim_list_links.h"
#include "Effect/effect_color_anim_calls.h"
#include "Effect/active_effect_stop.h"
#include "Effect/effect_sound_play.h"
#include "Menu/menu_screens.h"
#include "File/file_init_and_open.h"
#include "File/data_file_load.h"
#include "File/data_file_entry_get.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "fixed_divide_and_square_root.h"
#include "file_open_read_and_seek.h"
#include "File/compressible_file.h"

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

EffectColorAnimPool *gEffectColorAnimPool;

#define EFFECT_ANIM_CMD_WAIT 1
#define EFFECT_ANIM_CMD_COLOR 2
#define EFFECT_ANIM_CMD_LEVEL 3
#define EFFECT_ANIM_CMD_LOOP_START 4
#define EFFECT_ANIM_CMD_LOOP_END 5
#define EFFECT_ANIM_CMD_JUMP 6
#define EFFECT_ANIM_CMD_END 7
#define EFFECT_ANIM_CMD_COLOR_TARGET 8
#define EFFECT_ANIM_CMD_LEVEL_TARGET 9
#define EFFECT_ANIM_CMD_COLOR_FADE 10
#define EFFECT_ANIM_CMD_LEVEL_FADE 11
#define EFFECT_ANIM_CMD_SOUND 12
#define EFFECT_ANIM_PAUSED 1
#define EFFECT_ANIM_REPEAT 2
#define EFFECT_ANIM_DONE 4
#define EFFECT_ANIM_JUMPED 8
#define EFFECT_ANIM_IN_LOOP 0x10
#define EFFECT_ANIM_COLOR_FADING 0x20
#define EFFECT_ANIM_LEVEL_FADING 0x40

EffectColorAnim::EffectColorAnim() {
    mScript = NULL;
    mNext = NULL;
    mPrev = NULL;
    PushEffectColorAnim(this, &gEffectColorAnimPool->mFreeList);
    ResetEffectColorAnim(this);
}

void ResetEffectColorAnim(EffectColorAnim *anim) {
    u32 i;
    anim->mCommandIndex = 0;
    anim->mWaitTimer = 0;
    anim->mLoopsRemaining = 0;
    anim->mLoopStartIndex = 0;
    anim->mFlags = 0;
    for (i = 0; i < 4; i++) {
        anim->mColor[i] = 30;
        anim->mTargetColor[i] = 0;
        anim->mStartColor[i] = 0;
    }
    anim->mColorFadeFrameCount = 0;
    anim->mLevelFadeFrameCount = 0;
    anim->mColorFadeFrames = 0;
    anim->mLevelFadeFrames = 0;
}

u8 BlendColorChannel(s32 ratio, s32 target, s32 start) {
    s32 level;
    u32 difference;
    difference = target - start;
    target = difference * ratio;
    level = target / 0x1000 + start;
    if (level > 31) {
        level = 31;
    } else if (level < 0) {
        level = 0;
    }
    return level;
}

// Steps the fades and script commands; FALSE on the call that ends the script.
BOOL AdvanceEffectColorAnim(EffectColorAnim *anim) {
    u8 *command;
    s32 ratio;
    if (anim->mScript != NULL && (anim->mFlags & (EFFECT_ANIM_PAUSED | EFFECT_ANIM_DONE)) == 0) {
        if ((anim->mFlags & EFFECT_ANIM_COLOR_FADING) != 0) {
            anim->mColorFadeFrames = anim->mColorFadeFrames + 1;
            if (anim->mColorFadeFrames <= anim->mColorFadeFrameCount) {
                ratio = FX_DivS32(anim->mColorFadeFrames << 12, anim->mColorFadeFrameCount);
                anim->mColor[0] = BlendColorChannel(ratio, anim->mTargetColor[0], anim->mStartColor[0]);
                anim->mColor[1] = BlendColorChannel(ratio, anim->mTargetColor[1], anim->mStartColor[1]);
                anim->mColor[2] = BlendColorChannel(ratio, anim->mTargetColor[2], anim->mStartColor[2]);
            } else {
                anim->mFlags &= ~EFFECT_ANIM_COLOR_FADING;
            }
        }
        if ((anim->mFlags & EFFECT_ANIM_LEVEL_FADING) != 0) {
            anim->mLevelFadeFrames = anim->mLevelFadeFrames + 1;
            if (anim->mLevelFadeFrames <= anim->mLevelFadeFrameCount) {
                ratio = FX_DivS32(anim->mLevelFadeFrames << 12, anim->mLevelFadeFrameCount);
                anim->mColor[3] = BlendColorChannel(ratio, anim->mTargetColor[3], anim->mStartColor[3]);
            } else {
                anim->mFlags &= ~EFFECT_ANIM_LEVEL_FADING;
            }
        }
        for (;;) {
            if (anim->mWaitTimer != 0) {
                anim->mWaitTimer = anim->mWaitTimer - 1;
                break;
            }
            command = anim->mScript + anim->mCommandIndex * 4;
            switch (command[0]) {
                case EFFECT_ANIM_CMD_WAIT:
                    anim->mWaitTimer = command[1];
                    break;
                case EFFECT_ANIM_CMD_COLOR:
                    anim->mColor[0] = command[1];
                    anim->mColor[1] = command[2];
                    anim->mColor[2] = command[3];
                    break;
                case EFFECT_ANIM_CMD_LEVEL:
                    anim->mColor[3] = command[1];
                    break;
                case EFFECT_ANIM_CMD_LOOP_START:
                    anim->mLoopStartIndex = anim->mCommandIndex;
                    break;
                case EFFECT_ANIM_CMD_LOOP_END:
                    if ((anim->mFlags & EFFECT_ANIM_IN_LOOP) != 0) {
                        if (anim->mLoopsRemaining == 1) {
                            anim->mFlags &= ~EFFECT_ANIM_IN_LOOP;
                            anim->mLoopsRemaining = 0;
                            break;
                        }
                        if (anim->mLoopsRemaining != 0) {
                            anim->mLoopsRemaining = anim->mLoopsRemaining - 1;
                        }
                        anim->mCommandIndex = anim->mLoopStartIndex;
                    } else {
                        anim->mFlags |= EFFECT_ANIM_IN_LOOP;
                        anim->mLoopsRemaining = command[1];
                        anim->mCommandIndex = anim->mLoopStartIndex;
                    }
                    break;
                case EFFECT_ANIM_CMD_JUMP:
                    anim->mCommandIndex = command[1];
                    anim->mFlags |= EFFECT_ANIM_JUMPED;
                    break;
                case EFFECT_ANIM_CMD_END:
                    if ((anim->mFlags & EFFECT_ANIM_REPEAT) != 0) {
                        anim->mCommandIndex = 0;
                        anim->mFlags |= EFFECT_ANIM_JUMPED;
                    } else {
                        anim->mFlags |= EFFECT_ANIM_DONE;
                        RemoveEffectColorAnim(anim, &gEffectColorAnimPool->mUsedList);
                        PushEffectColorAnim(anim, &gEffectColorAnimPool->mFreeList);
                        anim->mScript = NULL;
                        return FALSE;
                    }
                    break;
                case EFFECT_ANIM_CMD_COLOR_TARGET:
                    anim->mStartColor[0] = anim->mColor[0];
                    anim->mStartColor[1] = anim->mColor[1];
                    anim->mStartColor[2] = anim->mColor[2];
                    anim->mTargetColor[0] = command[1];
                    anim->mTargetColor[1] = command[2];
                    anim->mTargetColor[2] = command[3];
                    break;
                case EFFECT_ANIM_CMD_LEVEL_TARGET:
                    anim->mStartColor[3] = anim->mColor[0];
                    anim->mTargetColor[3] = command[1];
                    break;
                case EFFECT_ANIM_CMD_COLOR_FADE:
                    anim->mColorFadeFrameCount = command[1];
                    anim->mColorFadeFrames = 0;
                    anim->mFlags |= EFFECT_ANIM_COLOR_FADING;
                    break;
                case EFFECT_ANIM_CMD_LEVEL_FADE:
                    anim->mLevelFadeFrameCount = command[1];
                    anim->mLevelFadeFrames = 0;
                    anim->mFlags |= EFFECT_ANIM_LEVEL_FADING;
                    break;
                case EFFECT_ANIM_CMD_SOUND:
                    PlayEffectSound(gEffectSoundQueue, command[1]);
                    break;
            }
            if ((anim->mFlags & EFFECT_ANIM_DONE) != 0) {
                break;
            }
            if ((anim->mFlags & EFFECT_ANIM_JUMPED) != 0) {
                anim->mFlags &= ~EFFECT_ANIM_JUMPED;
            } else {
                anim->mCommandIndex = anim->mCommandIndex + 1;
            }
        }
    }
    return TRUE;
}

EffectColorAnimMgr::EffectColorAnimMgr() {
    CompressibleFile file;
    DataFile *table;
    mUsedList.mHead = NULL;
    mFreeList.mHead = NULL;
    mScriptFile = NULL;
    gEffectColorAnimPool = this;
    InitAndOpenFile(&file, "ef/effect_anim_csv.dat");
    mScriptFile = AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mScriptFile, 0);
    table = (DataFile *) ::operator new(60);
    if (table != NULL) {
        u32 fileSize = GetFileDataSize(&file);
        void *data = mScriptFile;
        ClearDataFile(table);
        LoadDataFileData(table, data, fileSize);
    }
    mScriptTable = table;
    mAnims = new EffectColorAnim[48];
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

EffectColorAnimMgr::~EffectColorAnimMgr() {
    FreeBlock(mAnims);
    if (mScriptTable != NULL) {
        ::operator delete(mScriptTable);
    }
    FreeBlock(mScriptFile);
    gEffectColorAnimPool = NULL;
}

EffectColorAnim *StartEffectColorAnim(EffectColorAnimPool *pool, s32 scriptId) {
    EffectColorAnim *anim = pool->mFreeList.mHead;
    if (anim != NULL) {
        anim->mScript = GetDataFileEntry(pool->mScriptTable, scriptId);
        ResetEffectColorAnim(anim);
        RemoveEffectColorAnim(anim, &pool->mFreeList);
        PushEffectColorAnim(anim, &pool->mUsedList);
        return anim;
    }
    return NULL;
}

void StopEffectColorAnim(EffectColorAnimPool *pool, EffectColorAnim *anim) {
    if (anim->mScript) {
        anim->mScript = NULL;
        RemoveEffectColorAnim(anim, &pool->mUsedList);
        PushEffectColorAnim(anim, &pool->mFreeList);
    }
}
