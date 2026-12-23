#include "main/code_02002274.h"

AnimPlayer *InitAnimPlayer(AnimPlayer *player) {
    player->mCellIndex = 0;
    player->mAnimIndex = 0;
    player->mLoopRemaining = 0;
    player->mLoopStartPos = 0;
    player->mStepsPerCall = 1;
    player->mFlags = 0;
    player->Rewind();
    return player;
}
