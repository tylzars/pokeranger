#include "main/code_020697bc.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "main/code_0206fd84.h"
#include "file_command_handlers.h"
#include "file_archive_access_7.h"
#include "main/code_02068fa4.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"

#pragma thumb on

EffectCsvTables *gEffectCsvTables;

static inline void *AllocEffectCsvBuffer(CompressibleFile *file, s32 count) {
    return AllocBlock(GetFileDataSize(file) * count);
}

static inline BOOL IsEffectCsvFileOpen(CompressibleFile *file) {
    return (file->mStat & FILE_STATUS_BIT_IS_FILE) ? 1 : 0;
}

EffectCsvTables *LoadEffectCsvTables(EffectCsvTables *tables) {
    CompressibleFile csvFile;
    CompressibleFile reqFile;

    gEffectCsvTables = tables;
    InitFile(&csvFile);
    InitFile(&reqFile);
    OpenCompressibleFile(&csvFile, "ef/effect_csv.dat");
    OpenCompressibleFile(&reqFile, "ef/effect_req_csv.dat");
    tables->mEffectReqCsv = (EffectReqCsvRow *) AllocEffectCsvBuffer(&reqFile, 1);
    ReadFileData(&reqFile, tables->mEffectReqCsv, 0);
    DC_FlushRange(tables->mEffectReqCsv, 4);
    tables->mEffectCsv = (EffectCsvRow *) AllocEffectCsvBuffer(&csvFile, 1);
    ReadFileData(&csvFile, tables->mEffectCsv, 0);
    DC_FlushRange(tables->mEffectCsv, 4);
    if (IsEffectCsvFileOpen(&reqFile)) {
        FS_CloseFile(&reqFile);
    }
    if (IsEffectCsvFileOpen(&csvFile)) {
        FS_CloseFile(&csvFile);
    }
    return tables;
}

EffectCsvTables *ReleaseEffectCsvTables(EffectCsvTables *tables) {
    FreeBlock(tables->mEffectCsv);
    FreeBlock(tables->mEffectReqCsv);
    gEffectCsvTables = NULL;
    return tables;
}

EffectFilePath *BuildEffectReqFilePath(EffectCsvTables *tables, const EffectReqCsvRow *row) {
    return BuildEffectFilePath(tables, row->mFileName);
}

EffectCsvRow *GetEffectCsvRow(EffectCsvTables *tables, s32 index) {
    return tables->mEffectCsv + index;
}

EffectReqCsvRow *GetEffectReqCsvRow(EffectCsvTables *tables, s32 index) {
    return tables->mEffectReqCsv + index;
}

EffectFilePath *BuildEffectFilePath(EffectCsvTables *tables, const char *fileName) {
    func_020d59ac(tables->mPath.mText, "ef/");
    func_020d5918(tables->mPath.mText, fileName);
    return &tables->mPath;
}

#pragma thumb off
