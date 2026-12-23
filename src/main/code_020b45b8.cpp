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
