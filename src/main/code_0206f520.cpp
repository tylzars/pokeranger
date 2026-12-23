#include "main/code_0206f520.h"
#include "main/code_0206f618.h"
#include "main/code_02069c40.h"
#include "main/code_0206fd84.h"
#include "main/code_020b46d8.h"
#include "main/code_020b5148.h"
#include "main/code_020b4f84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "file_archive_access_7.h"
#include "main/code_020b44a0.h"

#pragma thumb on

EffectSequencePool *gEffectSequencePool;

static inline u32 GetEffectSeqFileBytes(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}

static inline s32 IsEffectSeqFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

EffectSequenceMgr::EffectSequenceMgr() {
    CompressibleFile file;
    DataFile *table;
    mScriptFile = NULL;
    gEffectSequencePool = this;
    InitAndOpenFile(&file, "ef/effect_sequence_csv.dat");
    mScriptFile = func_020b20e8(GetEffectSeqFileBytes(&file, 1));
    ReadFileData(&file, mScriptFile, 0);
    table = (DataFile *) ::operator new(60);
    if (table != NULL) {
        u32 fileSize = GetFileDataSize(&file);
        void *data = mScriptFile;
        ClearDataFile(table);
        LoadDataFileData(table, data, fileSize);
    }
    mScriptTable = table;
    if (IsEffectSeqFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

EffectSequenceMgr::~EffectSequenceMgr() {
    if (mScriptTable != NULL) {
        ::operator delete(mScriptTable);
    }
    func_020b20b0(mScriptFile);
    gEffectSequencePool = NULL;
}

void AdvanceEffectSequences(EffectSequencePool *pool, Unk020519ccH *system) {
    u32 i;
    for (i = 0; i < EFFECT_SEQUENCE_COUNT; i++) {
        AdvanceEffectSequence(&pool->mSequences[i], system);
    }
}
