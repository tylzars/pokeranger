#include "code_020bdd8c.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"
#include "code_020bdd10.h"
#include "code_020bdd28.h"

u32 ArcGetFileSize(u32 fileId) {
    Unk020f5a6cB *fat = sCurrent->mUnk_80;

    if (fileId >= fat->mUnk_08) {
        return 0;
    }
    return fat->mUnk_0c[fileId].mUnk_04;
}

s32 ArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset) {
    Unk020f5a6c *arc = sCurrent;
    Unk020f5a6cB *fat = arc->mUnk_80;
    Unk020f5a6cC *entry;
    u32 restSize;

    if (fileId >= fat->mUnk_08) {
        return -1;
    }
    entry = &fat->mUnk_0c[fileId];
    restSize = entry->mUnk_04 - offset;
    if (size > restSize) {
        size = restSize;
    }
    if (SeekFile((FSFile *) arc->mUnk_34, entry->mUnk_00 + offset, 0) == 0) {
        return -1;
    }
    return ReadFile((FSFile *) arc->mUnk_34, buffer, size);
}
