#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02007048.h"

#pragma thumb off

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
