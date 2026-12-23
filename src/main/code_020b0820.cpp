#include "main/code_020b0820.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020148d4.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline s32 func_020b0838_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020b0838_inline2(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

ItemTable *func_020b0838(ItemTable *a) {
    DataFile u;
    CompressibleFile f;
    s32 i;
    s32 n;
    u8 *p;
    a->mParams = 0;
    data_020f4fc8 = a;
    InitAndOpenFile(&f, "item/item_csv.dat");
    a->mFile = AllocBlock(func_020b0838_inline2(&f, 1));
    ReadFileData(&f, a->mFile, 0);
    DC_FlushRange(a->mFile, GetFileDataSize(&f));
    n = GetFileDataSize(&f);
    p = (u8 *) a->mFile;
    ClearDataFile(&u);
    LoadDataFileData(&u, p, n);
    a->mFlagData = (Unk020f4fc8C *) FindDataFileEntry(&u, "itemflag");
    a->mParams = (ItemParam *) FindDataFileEntry(&u, "param");
    a->mIdLimit = *(s32 *) FindDataFileEntry(&u, "max");
    a->mUnk_04 = 0;
    for (i = 1; i < a->mIdLimit; i++) {
        if (a->mParams[i].mUnk_13 != 0) {
            a->mUnk_04++;
        }
    }
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return a;
}

ItemTable *data_020f4fc8;

ItemTable *func_020b0820(ItemTable *a) {
    data_020f4fc8 = 0;
    FreeBlock(a->mFile);
    return a;
}
