#include "main/code_02064694.h"

#pragma thumb on

u8 *FindDataEntryByName(Unk02064694 *file, const char *name) {
    return FindDataFileEntry(&file->mFile, name);
}
