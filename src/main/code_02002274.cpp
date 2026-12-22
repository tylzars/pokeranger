#include "main/code_02002274.h"

AnimPlayer *func_02002274(AnimPlayer *player) {
    player->mUnk_00 = 0;
    player->mAnimIndex = 0;
    player->mLoopRemaining = 0;
    player->mLoopStartPos = 0;
    player->mStepsPerCall = 1;
    player->mUnk_0f = 0;
    player->Rewind();
    return player;
}
