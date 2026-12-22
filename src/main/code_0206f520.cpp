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

Unk0206f4cc *gEffectSequencePool;

static inline u32 GetEffectSeqFileBytes(FSFile *file, s32 count) {
    return func_020b4554(file) * count;
}

static inline s32 IsEffectSeqFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02048accF::Unk02048accF() {
    FSFile file;
    Unk020b4f84 *table;
    mScriptFile = NULL;
    gEffectSequencePool = this;
    func_020b46d8(&file, "ef/effect_sequence_csv.dat");
    mScriptFile = func_020b20e8(GetEffectSeqFileBytes(&file, 1));
    func_020b44a0(&file, mScriptFile, 0);
    table = (Unk020b4f84 *) ::operator new(60);
    if (table != NULL) {
        u32 fileSize = func_020b4554(&file);
        void *data = mScriptFile;
        func_020b5124(table);
        func_020b5148(table, data, fileSize);
    }
    mScriptTable = table;
    if (IsEffectSeqFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

Unk02048accF::~Unk02048accF() {
    if (mScriptTable != NULL) {
        ::operator delete(mScriptTable);
    }
    func_020b20b0(mScriptFile);
    gEffectSequencePool = NULL;
}

void AdvanceEffectSequences(Unk0206f4cc *pool, Unk020519ccH *system) {
    u32 i;
    for (i = 0; i < EFFECT_SEQUENCE_COUNT; i++) {
        AdvanceEffectSequence(&pool->mSequences[i], system);
    }
}
