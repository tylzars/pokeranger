#include "code_020bdd8c.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"
#include "code_020bdd10.h"
#include "code_020bdd28.h"

u32 ArcGetFileSize(u32 fileId) {
    NNSSndArcFat *fat = sCurrent->mFat;

    if (fileId >= fat->mCount) {
        return 0;
    }
    return fat->mFiles[fileId].mSize;
}

s32 ArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcFat *fat = arc->mFat;
    NNSSndArcFileInfo *entry;
    u32 restSize;

    if (fileId >= fat->mCount) {
        return -1;
    }
    entry = &fat->mFiles[fileId];
    restSize = entry->mSize - offset;
    if (size > restSize) {
        size = restSize;
    }
    if (SeekFile(&arc->mFile, entry->mOffset + offset, 0) == 0) {
        return -1;
    }
    return ReadFile(&arc->mFile, buffer, size);
}
