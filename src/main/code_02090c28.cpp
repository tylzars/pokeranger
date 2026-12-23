#include "main/code_02090c28.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0206fd84.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 IsYakumonoFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

// yakumono: the objects placed on a map; their tables come from one csv file
YakumonoCsv *LoadYakumonoCsv(YakumonoCsv *tables) {
    FSFile file;
    Unk020b4f84 dataFile;
    u32 size;
    void *data;
    DataFileEntry *kindMax;
    tables->mKindMax = 0xa1;
    gYakumonoCsv = tables;
    func_020b46d8(&file, "yakumono/yakumono_csv");
    tables->mFile = func_020b20e8(func_020b4554(&file) * (tables != 0 ? 1 : 1));
    func_020b44a0(&file, tables->mFile, 0);
    DC_FlushRange(tables->mFile, func_020b4554(&file));
    size = func_020b4554(&file);
    data = tables->mFile;
    func_020b5124(&dataFile);
    func_020b5148(&dataFile, data, size);
    kindMax = (DataFileEntry *) func_020b4fb0(&dataFile, "kind_max");
    if (kindMax != NULL) {
        tables->mKindMax = kindMax->mOffset;
    }
    tables->mYakumono = (Unk020f4734B *) func_020b4fb0(&dataFile, "yakumono");
    tables->mYakumonoList = (Unk02092d04N *) func_020b4fb0(&dataFile, "yakumonolist");
    tables->mAnimList = (YakumonoAnim *) func_020b4fb0(&dataFile, "animlist");
    if (IsYakumonoFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
    return tables;
}

YakumonoCsv *ReleaseYakumonoCsv(YakumonoCsv *tables) {
    gYakumonoCsv = NULL;
    func_020b20b0(tables->mFile);
    tables->mYakumonoList = NULL;
    return tables;
}
