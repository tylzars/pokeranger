#include "code_020bf9e8.h"
#include "code_020bdd44.h"
#include "code_020bdd8c.h"
#include "code_020bde38.h"
#include "code_020bf934.h"
#include "code_020bf938.h"
#include "code_020bf958.h"
#include "code_020bf95c.h"
#include "code_020bf99c.h"
#include "code_020bf9d8.h"
#include "code_020cbb2c.h"
#include "main/unk_c_types.h"

BOOL func_020bf9e8(NNSSndStrmPlayer *a, u32 b) {
    Unk020f5a6cF c;

    if (func_020bdd8c(b, a->mUnk_a4, 0x40, 0) != 0x40) {
        return 0;
    }
    func_020bdd6c(&c);
    if (func_020cbb2c(&a->mFile, c) == 0) {
        return 0;
    }
    a->mFile.mResult = (FileCommandData *) func_020bde38(b);
    return 1;
}

void func_020bfa68(NNSSndStrmPlayer *a, u32 b) {
    if (func_020bdd44(b) == 0) {
        a->mUnk_15c = func_020bf9e8;
        a->mUnk_160 = func_020bf9d8;
        a->mUnk_164 = func_020bf99c;
        a->mUnk_168 = func_020bf98c;
        return;
    }
    a->mUnk_15c = func_020bf95c;
    a->mUnk_160 = func_020bf958;
    a->mUnk_164 = func_020bf938;
    a->mUnk_168 = func_020bf934;
}
