#include "main/code_02064694.h"

#pragma thumb on

u8 *FindDataEntryByName(Unk02064694 *file, const char *name) {
    return func_020b4fb0(&file->mUnk_08, name);
}
