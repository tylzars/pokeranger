#pragma once

#include "types.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

HeapView *ExchangeWord(HeapView **current, HeapView **heap);

class Unk020aef18E {
public:
    Unk020aef18E(void *a) {
        HeapView *l = (HeapView *) a;
        mUnk_00 = ExchangeWord(&gHeapMgr->mCurrentHeap, &l);
    }
    ~Unk020aef18E() {
        HeapView *k = mUnk_00;
        ExchangeWord(&gHeapMgr->mCurrentHeap, &k);
    }

    /* 00 */ HeapView *mUnk_00;
};
