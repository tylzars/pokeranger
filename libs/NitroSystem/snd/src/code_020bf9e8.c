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

void func_020bfa68(NNSSndStrmPlayer *a, u32 b) {
    if (ArcGetFileAddress(b) == 0) {
        a->mOpenFunc = func_020bf9e8;
        a->mCloseFunc = CloseFileStrm;
        a->mReadFunc = ReadFileStrm;
        a->mStopFunc = func_020bf98c;
        return;
    }
    a->mOpenFunc = func_020bf95c;
    a->mCloseFunc = NopCloseMemoryStrm;
    a->mReadFunc = ReadMemoryStrm;
    a->mStopFunc = NopStopMemoryStrm;
}

BOOL func_020bf9e8(NNSSndStrmPlayer *a, u32 b) {
    Unk020f5a6cF c;

    if (func_020bdd8c(b, a->mHeader, 0x40, 0) != 0x40) {
        return 0;
    }
    GetArcFileId(&c);
    if (OpenFileFast(&a->mFile, c) == 0) {
        return 0;
    }
    a->mFile.mUnk_44 = (FileCommandData *) GetArcFileOffset(b);
    return 1;
}
