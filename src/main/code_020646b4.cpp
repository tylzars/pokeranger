#include "main/code_020646b4.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

// Loads the file into a new block with one reference; mData stays NULL when it fails to open.
CachedDataFile::CachedDataFile(const char *path) {
    CompressibleFile file;
    mPrev = NULL;
    mNext = NULL;
    ClearDataFile(&mFile);
    mData = NULL;
    mPath = path;
    mSize = 0;
    mRefCount = 1;
    mFlags = 0;
    InitFile(&file);
    if (OpenCompressibleFile(&file, path) != FALSE) {
        mData = AllocBlock(((GetFileDataSize(&file) >> 2) + 1) << 2);
        mSize = ((GetFileDataSize(&file) >> 2) + 1) << 2;
        ReadFileData(&file, mData, 0);
        DC_FlushRange(mData, GetFileDataSize(&file));
        LoadDataFileData(&mFile, mData, GetFileDataSize(&file));
    }
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

CachedDataFile::CachedDataFile(u32 size, s32 flags) {
    u32 words;
    mPrev = NULL;
    mNext = NULL;
    ClearDataFile(&mFile);
    mData = NULL;
    mPath = NULL;
    mSize = 0;
    mRefCount = 1;
    mFlags = flags;
    words = (size >> 2) + 1;
    mData = AllocBlock(words * 4);
    mSize = words << 2;
}

void ReloadDataFile(CachedDataFile *node, const char *path) {
    CompressibleFile file;
    if (node->mData != NULL) {
        InitFile(&file);
        if (OpenCompressibleFile(&file, path) != FALSE) {
            ReadFileData(&file, node->mData, 0);
            DC_FlushRange(node->mData, GetFileDataSize(&file));
            LoadDataFileData(&node->mFile, node->mData, GetFileDataSize(&file));
            node->mPath = path;
            if (IsFileOpen(&file)) {
                FS_CloseFile(&file);
            }
        } else if (IsFileOpen(&file)) {
            FS_CloseFile(&file);
        }
    }
}

#pragma thumb off
