#include "code_020cb968.h"
#include "code_020cbb2c.h"

s32 ReadFile(FSFile *file, void *buffer, s32 length) {
    return ReadFileCore(file, buffer, length, 0);
}
