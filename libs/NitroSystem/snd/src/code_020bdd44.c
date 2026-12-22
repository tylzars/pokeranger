#include "code_020bdd44.h"
#include "code_020bdd28.h"

void GetArcFileId(Unk020f5a6cF *fileIdOut) {
    *fileIdOut = sCurrent->mUnk_78;
}

void *ArcGetFileAddress(u32 fileId) {
    Unk020f5a6cB *fat = sCurrent->mUnk_80;

    if (fileId >= fat->mUnk_08) {
        return 0;
    }
    return fat->mUnk_0c[fileId].mUnk_08;
}
