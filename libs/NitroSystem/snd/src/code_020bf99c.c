#include "code_020bf99c.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"

u32 ReadFileStrm(NNSSndStrmPlayer *a, void *b, u32 c, u32 d) {
    SeekFile(&a->mFile, a->mUnk_a0 + d, 0);
    return ReadFile(&a->mFile, b, c);
}
