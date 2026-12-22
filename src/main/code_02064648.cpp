#include "main/code_02064648.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"
#include "main/code_02064494.h"

#pragma thumb on

UnkStruct_02064648 *gDataFileCache;

u8 *func_02064688(Unk02064694 *file, u32 index) {
    return func_020b4f84(&file->mUnk_08, index);
}

UnkStruct_02064648::UnkStruct_02064648() {
    mUnk_00 = NULL;
    mUnk_04 = 0;
    gDataFileCache = this;
}

UnkStruct_02064648::~UnkStruct_02064648() {
    Unk0206450c *p = mUnk_00;
    while (p != NULL) {
        Unk0206450c *q = p->mUnk_04;
        if (p != NULL) {
            DestroyDataFile((Unk020646a0 *) p);
            ::operator delete(p);
        }
        p = q;
    }
    gDataFileCache = NULL;
}

#pragma thumb off
