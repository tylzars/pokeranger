#include "main/code_020b44a0.h"
#include "main/code_020b46d8.h"
#include "code_020cbe2c.h"
#include "main/code_020b45b8.h"
#include "flush_memcmp_raise_and_string_copy.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020d5758.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"
#include "code_020cb968.h"

#pragma optimization_level 0

CompressibleFile *InitAndOpenFile(CompressibleFile *file, const char *path, ...) {
    InitFile(file);
    if (OpenCompressibleFile(file, path) == FALSE) {
        file;
    }
    return file;
}

static char gCatExtension[] = ".cat";

static inline void *AllocPathBuffer(u32 count, u32 unit) {
    return AllocBlock(count * unit);
}

BOOL OpenCompressibleFile(CompressibleFile *file, const char *path, ...) {
    u8 *fullPath;
    char *extension;
    u32 isOpened;

    if (IsFileOpen(file) != FALSE) {
        FS_CloseFile(file);
    }
    fullPath = (u8 *) AllocPathBuffer(strlen(*(const u8 **) (&file + 1)) + 5, 1);
    strcpy((char *) fullPath, path);
    extension = strrchr((char *) fullPath, 46);
    if (extension == NULL) {
        extension = (char *) (fullPath + strlen(fullPath));
    }
    if (extension[0] == 0) {
        strcpy(extension, gCatExtension);
        if (*&(isOpened = FS_OpenFile(file, fullPath)) != 0) {
            file->mIsCompressed = 1;
        } else {
            strcpy(extension, ".dat");
            if (*&(isOpened = FS_OpenFile(file, fullPath)) != 0) {
                file->mIsCompressed = 0;
            }
        }
    } else {
        if (strcmp(extension, gCatExtension) == 0 || strcmp(extension, ".usc") == 0) {
            file->mIsCompressed = 1;
        } else {
            file->mIsCompressed = 0;
        }
        isOpened = FS_OpenFile(file, fullPath);
    }
    FreeBlock(fullPath);
    return isOpened != 0 ? TRUE : FALSE;
}

#define FILE_READ_CHUNK_SIZE 0x200

u32 GetFileDataSize(CompressibleFile *file) {
    u32 size;
    if (IsFileOpen(file) != FALSE) {
        if (file->mIsCompressed == 0) {
            size = file->mProp.w.mUnk_08 - file->mProp.w.mUnk_04;
        } else {
            FSFile copy = *file;
            ReadFile(&copy, &gCompressionHeader, 4);
            DC_FlushRange(&gCompressionHeader, 4);
            size = gCompressionHeader >> 8;
        }
    } else {
        size = 0;
    }
    return size;
}

BOOL ReadFileData(CompressibleFile *file, void *buffer, s32 maxSize, ...) {
    s32 size;
    u8 *chunk;
    s32 type;
    s32 readSize;
    MIUncompContextLZ context;
    if (file->mIsCompressed == 0) {
        if (maxSize == 0) {
            maxSize = 0x7fffffff;
        }
        size = ReadFile(file, buffer, maxSize);
    } else {
        chunk = (u8 *) AllocBlock(FILE_READ_CHUNK_SIZE);
        ReadFile(file, &gCompressionHeader, 4);
        DC_FlushRange(&gCompressionHeader, 4);
        size = gCompressionHeader >> 8;
        type = gCompressionHeader & 0xf0;
        if (type == 0x10) {
            MI_InitUncompContextLZ(&context, (u8 *) buffer, (const MICompressionHeader *) &gCompressionHeader);
            for (;;) {
                readSize = ReadFile(file, chunk, FILE_READ_CHUNK_SIZE);
                if (MI_ReadUncompLZ8(&context, chunk, readSize) == 0) {
                    break;
                }
            }
        } else if (type == 0x20) {
            size = 0;
        } else if (type == 0x30) {
            size = 0;
        } else {
            size = 0;
        }
        FreeBlock(chunk);
    }
    if (size >= 0) {
        return TRUE;
    }
    return FALSE;
}
