#include "code_020bdd44.h"
#include "code_020bdd28.h"

void GetArcFileId(FSFileID *fileIdOut) {
    *fileIdOut = sCurrent->mFileId;
}

void *ArcGetFileAddress(u32 fileId) {
    NNSSndArcFat *fat = sCurrent->mFat;

    if (fileId >= fat->mCount) {
        return 0;
    }
    return fat->mFiles[fileId].mMem;
}
