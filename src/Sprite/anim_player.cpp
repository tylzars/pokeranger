#include "Sprite/anim_player.h"
#include "Sprite/anim_player_construct.h"
#include "Sprite/anim_player_set.h"
#include "Runtime/memory_clear.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/billboard_anim_restart.h"

AnimPlayer::AnimPlayer() {
    mCellIndex = 0;
    mAnimIndex = 0;
    mLoopRemaining = 0;
    mLoopStartPos = 0;
    mStepsPerCall = 1;
    mFlags = 0;
    Rewind();
}

#pragma thumb off

BOOL SetAnim(AnimPlayer *anim, ObjDescEntry *table, s32 animIndex) {
    u32 velocity[2];
    u32 accel[2];
    s32 count;
    s16 timer;
    if (anim->mAnimIndex == animIndex) {
        return FALSE;
    }
    count = table->mAnimList->mCount;
    if (count != 0) {
        if (count < animIndex) {
            animIndex = 0;
        }
    }
    anim->mAnimIndex = animIndex;
    if (anim->mCommandPos >= 0) {
        __clear(velocity, 8);
        __clear(accel, 8);
        timer = anim->mFrameTimer;
        ExecAnimCommands(anim, table, velocity, accel);
        anim->mFrameTimer = timer;
        return TRUE;
    }
    return FALSE;
}

void AnimPlayer::Rewind() {
    mFrameTimer = 0;
    mCommandPos = -1;
    mLoopStartPos = 0;
    mOffsetX = 0;
    mOffsetY = 0;
    mLoopRemaining = 0;
}

void AnimPlayer::ResetPlayback() {
    mCellIndex = 0;
    Rewind();
}

void AnimPlayer::ResetToDefaults() {
    mStepsPerCall = 1;
    mFlags = 0;
    ResetPlayback();
}

// TRUE when the last frame of the current animation runs out on this update.
BOOL AnimPlayer::IsAnimEnding(ObjDescEntry *data) {
    AnimPlayer *player = this;
    AnimPlayer *anim;
    u16 *command;
    u16 *nextEntry;
    int i;
    anim = player;
    if (anim->mCommandPos >= 0 && anim->mFrameTimer <= anim->mStepsPerCall) {
        command = (u16 *) data->mAnimList->mLists[anim->mAnimIndex][anim->mCommandPos + 1];
        if (command == NULL) {
            return TRUE;
        }
        if (anim->mLoopRemaining == 1) {
            nextEntry = NULL;
            i = 1;
            for (;;) {
                u16 header;
                if (command >= nextEntry) {
                    anim = player;
                    i++;
                    if (i >= 3) {
                        return FALSE;
                    }
                    nextEntry = (u16 *) data->mAnimList->mLists[anim->mAnimIndex][anim->mCommandPos + i];
                    if (nextEntry == NULL) {
                        return TRUE;
                    }
                }
                header = *command;
                if (header == ANIM_CMD_FRAME) {
                    return FALSE;
                }
                command += (header >> 8) + 1;
            }
        }
    }
    return FALSE;
}

#pragma thumb on
