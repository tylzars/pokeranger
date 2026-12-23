#include "main/code_020646b4.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 IsCachedFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

CachedDataFile *InitLoadedDataFile(CachedDataFile *node, const char *path) {
    CompressibleFile file;
    node->mPrev = NULL;
    node->mNext = NULL;
    ClearDataFile(&node->mFile);
    node->mData = NULL;
    node->mPath = path;
    node->mSize = 0;
    node->mRefCount = 1;
    node->mFlags = 0;
    InitFile(&file);
    if (OpenCompressibleFile(&file, path) != 0) {
        node->mData = func_020b20e8(((GetFileDataSize(&file) >> 2) + 1) << 2);
        node->mSize = ((GetFileDataSize(&file) >> 2) + 1) << 2;
        ReadFileData(&file, node->mData, 0);
        DC_FlushRange(node->mData, GetFileDataSize(&file));
        LoadDataFileData(&node->mFile, node->mData, GetFileDataSize(&file));
    }
    if (IsCachedFileOpen(&file)) {
        FS_CloseFile(&file);
    }
    return node;
}

CachedDataFile *InitEmptyDataFile(CachedDataFile *node, u32 size, s32 flags) {
    u32 words;
    node->mPrev = NULL;
    node->mNext = NULL;
    ClearDataFile(&node->mFile);
    node->mData = NULL;
    node->mPath = NULL;
    node->mSize = 0;
    node->mRefCount = 1;
    node->mFlags = flags;
    words = (size >> 2) + 1;
    node->mData = func_020b20e8(words * 4);
    node->mSize = words << 2;
    return node;
}

void ReloadDataFile(CachedDataFile *node, const char *path) {
    CompressibleFile file;
    if (node->mData != NULL) {
        InitFile(&file);
        if (OpenCompressibleFile(&file, path) != 0) {
            ReadFileData(&file, node->mData, 0);
            DC_FlushRange(node->mData, GetFileDataSize(&file));
            LoadDataFileData(&node->mFile, node->mData, GetFileDataSize(&file));
            node->mPath = path;
            if (IsCachedFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        } else if (IsCachedFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
}

#pragma thumb off
