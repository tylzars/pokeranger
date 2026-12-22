#include "code_020bdd28.h"

Unk020f5a6c *sCurrent;

void ArcSetFileAddress(u32 fileId, void *address) {
    sCurrent->mUnk_80->mUnk_0c[fileId].mUnk_08 = address;
}
