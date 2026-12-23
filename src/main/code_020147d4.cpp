#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_02053f70.h"
#include "main/code_02000dd8.h"
#include "main/code_02007bc4.h"
#include "main/code_02008c90.h"
#include "types.h"
#include "main/code_0201a654.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201a5c8.h"
#include "code_020cf3b4.h"
#include "main/code_020b12fc.h"
#include "main/code_020029a8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "cpu_copy_fill_2.h"
#include "file_archive_access_7.h"
#include "main/code_02002e6c.h"
#include "main/code_0201b854.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_0200f410.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

PlayerData *gPlayerData;

#pragma thumb on

static inline u32 func_020147d4_inline(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

static inline s32 func_020147d4_inline2(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

PlayerData *LoadPlayerData(PlayerData *a) {
    CompressibleFile f;
    DataFile d;
    CompressibleFile h;
    DataFile g;
    gPlayerData = a;
    InitAndOpenFile(&f, "player/player_csv");
    a->mPlayerFile = func_020b20e8(func_020147d4_inline(&f, 1));
    ReadFileData(&f, a->mPlayerFile, 0);
    DC_FlushRange(a->mPlayerFile, GetFileDataSize(&f));
    {
        u32 s = GetFileDataSize(&f);
        void *p = a->mPlayerFile;
        ClearDataFile(&d);
        LoadDataFileData(&d, p, s);
    }
    a->mCharacterTable = FindDataFileEntry(&d, "character");
    if (func_020147d4_inline2(&f)) {
        FS_CloseFile(&f);
    }
    InitAndOpenFile(&h, "player/mychar_csv");
    a->mMyCharFile = func_020b20e8(func_020147d4_inline(&h, 1));
    ReadFileData(&h, a->mMyCharFile, 0);
    DC_FlushRange(a->mMyCharFile, GetFileDataSize(&h));
    {
        u32 s = GetFileDataSize(&h);
        void *p = a->mMyCharFile;
        ClearDataFile(&g);
        LoadDataFileData(&g, p, s);
    }
    a->mPlayerParams = (Unk02003260L *) FindDataFileEntry(&g, "playerparam");
    if (func_020147d4_inline2(&h)) {
        FS_CloseFile(&h);
    }
    return a;
}

#pragma thumb off
