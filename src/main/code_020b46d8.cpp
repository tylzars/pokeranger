#include "main/code_020b46d8.h"
#include "code_020cbe2c.h"

#pragma thumb on
#pragma optimization_level 0

CompressibleFile *InitAndOpenFile(CompressibleFile *file, const char *path, ...) {
    InitFile(file);
    if (OpenCompressibleFile(file, path) == FALSE) {
        file;
    }
    return file;
}
