#include "Effect/effect_csv_tables.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/string_copy.h"
#include "Menu/menu_screens.h"
#include "file_command_handlers.h"
#include "file_archive_access_7.h"
#include "Effect/polygon_effect_kind_updates.h"
#include "File/compressible_file.h"
#include "File/compressible_file_open.h"
#include "code_020cbe2c.h"

#pragma thumb on

EffectCsvTables *gEffectCsvTables;

static inline void *AllocEffectCsvBuffer(CompressibleFile *file, s32 count) {
    return AllocBlock(GetFileDataSize(file) * count);
}

EffectCsvTables::EffectCsvTables() {
    CompressibleFile csvFile;
    CompressibleFile reqFile;

    gEffectCsvTables = this;
    InitFile(&csvFile);
    InitFile(&reqFile);
    OpenCompressibleFile(&csvFile, "ef/effect_csv.dat");
    OpenCompressibleFile(&reqFile, "ef/effect_req_csv.dat");
    mEffectReqCsv = (EffectReqCsvRow *) AllocEffectCsvBuffer(&reqFile, 1);
    ReadFileData(&reqFile, mEffectReqCsv, 0);
    DC_FlushRange(mEffectReqCsv, 4);
    mEffectCsv = (EffectCsvRow *) AllocEffectCsvBuffer(&csvFile, 1);
    ReadFileData(&csvFile, mEffectCsv, 0);
    DC_FlushRange(mEffectCsv, 4);
    if (IsFileOpen(&reqFile)) {
        FS_CloseFile(&reqFile);
    }
    if (IsFileOpen(&csvFile)) {
        FS_CloseFile(&csvFile);
    }
}

EffectCsvTables::~EffectCsvTables() {
    FreeBlock(mEffectCsv);
    FreeBlock(mEffectReqCsv);
    gEffectCsvTables = NULL;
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
    strcpy(tables->mPath.mText, "ef/");
    strcat(tables->mPath.mText, fileName);
    return &tables->mPath;
}

#pragma thumb off
