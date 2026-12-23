#include "code_020bdd28.h"

NNSSndArc *sCurrent;

void ArcSetFileAddress(u32 fileId, void *address) {
    sCurrent->mFat->mFiles[fileId].mMem = address;
}
