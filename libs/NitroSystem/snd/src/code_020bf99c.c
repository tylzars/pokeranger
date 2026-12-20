#include "code_020bf99c.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"

u32 func_020bf99c(NNSSndStrmPlayer *a, void *b, u32 c, u32 d) {
    func_020cb8fc(&a->mFile, (u32) a->mFile.mUnk_44 + d, 0);
    return func_020cb968(&a->mFile, b, c);
}
