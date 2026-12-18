#include "code_020be1a8.h"
#include "main/unk_c_types.h"
#include "code_020bdd10.h"
#include "code_020bdd1c.h"
#include "code_020be510.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"
#include "code_020cbb2c.h"
#include "code_020cbc00.h"
#include "code_020cbe2c.h"

BOOL func_020be1a8(Unk020f5a6c *a, NNSSndHeap *b, BOOL c) {
    s32 n;

    if (func_020cb8fc((FSFile *) a->mUnk_34, 0, 0) == 0) {
        return 0;
    }
    if (func_020cb968((FSFile *) a->mUnk_34, a, 0x30) != 0x30) {
        return 0;
    }
    if (b != 0) {
        a->mUnk_88 = NNS_SndHeapAlloc(b, a->mUnk_00.mInfoSize, SymbolDisposeCallback, a, 0);
        if (a->mUnk_88 == 0) {
            return 0;
        }
        if (func_020cb8fc((FSFile *) a->mUnk_34, a->mUnk_00.mInfoOffset, 0) == 0) {
            return 0;
        }
        n = func_020cb968((FSFile *) a->mUnk_34, a->mUnk_88, a->mUnk_00.mInfoSize);
        if (n != a->mUnk_00.mInfoSize) {
            return 0;
        }
        a->mUnk_80 = NNS_SndHeapAlloc(b, a->mUnk_00.mFatSize, func_020bdd10, a, 0);
        if (a->mUnk_80 == 0) {
            return 0;
        }
        if (func_020cb8fc((FSFile *) a->mUnk_34, a->mUnk_00.mFatOffset, 0) == 0) {
            return 0;
        }
        n = func_020cb968((FSFile *) a->mUnk_34, a->mUnk_80, a->mUnk_00.mFatSize);
        if (n != a->mUnk_00.mFatSize) {
            return 0;
        }
        if (c != 0 && a->mUnk_00.mSymbolDataSize != 0) {
            a->mUnk_84 = NNS_SndHeapAlloc(b, a->mUnk_00.mSymbolDataSize, FatDisposeCallback, a, 0);
            if (a->mUnk_84 == 0) {
                return 0;
            }
            if (func_020cb8fc((FSFile *) a->mUnk_34, a->mUnk_00.mSymbolDataOffset, 0) == 0) {
                return 0;
            }
            n = func_020cb968((FSFile *) a->mUnk_34, a->mUnk_84, a->mUnk_00.mSymbolDataSize);
            if (n != a->mUnk_00.mSymbolDataSize) {
                return 0;
            }
        }
    }
    return 1;
}

void func_020be3c4(Unk020f5a6c *a, const u8 *b, NNSSndHeap *c, BOOL d) {
    a->mUnk_88 = 0;
    a->mUnk_80 = 0;
    a->mUnk_84 = 0;
    if (func_020cbc00(&a->mUnk_78, b) == 0) {
        return;
    }
    func_020cbe2c((FSFile *) a->mUnk_34);
    if (func_020cbb2c((FSFile *) a->mUnk_34, a->mUnk_78) == 0) {
        return;
    }
    a->mUnk_30 = 1;
    if (func_020be1a8(a, c, d) != 0) {
        sCurrent = a;
    }
}
