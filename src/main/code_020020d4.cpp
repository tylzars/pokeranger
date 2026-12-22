#include "main/code_020020d4.h"

#pragma thumb off

void AnimPlayer::Rewind() {
    mFrameTimer = 0;
    mCommandPos = -1;
    mLoopStartPos = 0;
    mUnk_0a = 0;
    mUnk_0c = 0;
    mLoopRemaining = 0;
}

void AnimPlayer::ResetPlayback() {
    mUnk_00 = 0;
    Rewind();
}

void AnimPlayer::ResetToDefaults() {
    mStepsPerCall = 1;
    mUnk_0f = 0;
    ResetPlayback();
}

// TRUE when the last frame of the current animation runs out on this update.
int func_020020d4(void *player, void *data) {
    AnimPlayer *anim;
    u16 *command;
    u16 *nextEntry;
    int i;
    anim = (AnimPlayer *) player;
    if (anim->mCommandPos >= 0 && anim->mFrameTimer <= anim->mStepsPerCall) {
        command = (*(*((u16 *****) data)))[anim->mAnimIndex][anim->mCommandPos + 1];
        if (command == NULL) {
            return TRUE;
        }
        if (anim->mLoopRemaining == 1) {
            nextEntry = NULL;
            i = 1;
            for (;;) {
                u16 header;
                if (command >= nextEntry) {
                    anim = (AnimPlayer *) player;
                    i++;
                    if (i >= 3) {
                        return FALSE;
                    }
                    nextEntry = (*(*((u16 *****) data)))[anim->mAnimIndex][anim->mCommandPos + i];
                    if (nextEntry == NULL) {
                        return TRUE;
                    }
                }
                header = *command;
                if (header == 0x101) {
                    return FALSE;
                }
                command += (header >> 8) + 1;
            }
        }
    }
    return FALSE;
}
