#include "main/code_020b45b8.h"
#include "flush_memcmp_raise_and_string_copy.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020d5758.h"
#include "main/code_020d580c.h"
#include "main/code_020d59ac.h"

static char gCatExtension[] = ".cat";

#pragma thumb on
#pragma optimization_level 0

static inline s32 IsCompressibleFileOpen(FSFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

static inline void *AllocPathBuffer(u32 count, u32 unit) {
    return func_020b20e8(count * unit);
}

u32 func_020b45b8(FSFile *file, const char *path, ...) {
    u8 *fullPath;
    s8 *extension;
    u32 isOpened;

    if (IsCompressibleFileOpen(file) != 0) {
        FS_CloseFile(file);
    }
    fullPath = (u8 *) AllocPathBuffer(strlen(*(const u8 **) (&file + 1)) + 5, 1);
    func_020d59ac((char *) fullPath, *(const char **) (&file + 1));
    extension = (s8 *) func_020d5758((char *) fullPath, 46);
    if (extension == NULL) {
        extension = (s8 *) (fullPath + strlen(fullPath));
    }
    if (extension[0] == 0) {
        func_020d59ac((char *) extension, gCatExtension);
        if (*&(isOpened = FS_OpenFile(file, fullPath)) != 0) {
            ((CompressibleFile *) file)->mIsCompressed = 1;
        } else {
            func_020d59ac((char *) extension, ".dat");
            if (*&(isOpened = FS_OpenFile(file, fullPath)) != 0) {
                ((CompressibleFile *) file)->mIsCompressed = 0;
            }
        }
    } else {
        if (func_020d580c((char *) extension, gCatExtension) == 0 || func_020d580c((char *) extension, ".usc") == 0) {
            ((CompressibleFile *) file)->mIsCompressed = 1;
        } else {
            ((CompressibleFile *) file)->mIsCompressed = 0;
        }
        isOpened = FS_OpenFile(file, fullPath);
    }
    func_020b20b0(fullPath);
    return isOpened != 0 ? 1 : 0;
}
