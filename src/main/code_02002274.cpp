#include "main/code_02002274.h"

AnimPlayer::AnimPlayer() {
    mCellIndex = 0;
    mAnimIndex = 0;
    mLoopRemaining = 0;
    mLoopStartPos = 0;
    mStepsPerCall = 1;
    mFlags = 0;
    Rewind();
}
