#include "code_020cbe2c.h"

void InitFile(FSFile *file) {
    file->mLink.mPrev = 0;
    file->mLink.mNext = file->mLink.mPrev;
    *(u16 *) &file->mQueue = 0;
    file->mArc = 0;
    file->mCommand = 14;
    file->mStat = 0;
}
