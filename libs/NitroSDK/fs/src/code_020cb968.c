#include "code_020cb968.h"
#include "code_020cbb2c.h"

s32 ReadFile(FSFile *a, void *b, s32 c) {
    return ReadFileCore(a, b, c, 0);
}
