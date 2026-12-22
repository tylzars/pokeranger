#include "main/code_020b44a0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "code_020cb968.h"

#pragma thumb on
#pragma optimization_level 0
#define FILE_READ_CHUNK_SIZE 0x200

static inline s32 IsSizedFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

u32 func_020b4554(FSFile *file) {
    u32 size;
    if (IsSizedFileOpen(file) != 0) {
        if (((CompressibleFile *) file)->mIsCompressed == 0) {
            size = file->mProp.w.mUnk_08 - file->mProp.w.mUnk_04;
        } else {
            FsFileCopy copy = *(FsFileCopy *) file;
            func_020cb968((FSFile *) &copy, &gCompressionHeader, 4);
            DC_FlushRange(&gCompressionHeader, 4);
            size = (u32) gCompressionHeader >> 8;
        }
    } else {
        size = 0;
    }
    return size;
}

BOOL func_020b44a0(FSFile *file, void *buffer, s32 maxSize, ...) {
    s32 size;
    u8 *chunk;
    s32 type;
    s32 readSize;
    MIUncompContextLZ context;
    if (((CompressibleFile *) file)->mIsCompressed == 0) {
        if (maxSize == 0) {
            maxSize = 0x7fffffff;
        }
        size = func_020cb968(file, buffer, maxSize);
    } else {
        chunk = (u8 *) func_020b20e8(FILE_READ_CHUNK_SIZE);
        func_020cb968(file, &gCompressionHeader, 4);
        DC_FlushRange(&gCompressionHeader, 4);
        size = (u32) gCompressionHeader >> 8;
        type = gCompressionHeader & 0xf0;
        if (type == 0x10) {
            MI_InitUncompContextLZ(&context, (u8 *) buffer, (const MICompressionHeader *) &gCompressionHeader);
            for (;;) {
                readSize = func_020cb968(file, chunk, FILE_READ_CHUNK_SIZE);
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
        func_020b20b0(chunk);
    }
    if (size >= 0) {
        return TRUE;
    }
    return FALSE;
}
