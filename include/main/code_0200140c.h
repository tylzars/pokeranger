#pragma once

#include "types.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

template <class T> T ExchangeWord(T *current, T *value) {
    T previous = *current;
    *current = *value;
    return previous;
}

class Unk020aef18E {
public:
    Unk020aef18E(HSN::HeapExpBase *a) {
        HSN::HeapExpBase *l = a;
        mSavedHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &l);
    }
    ~Unk020aef18E() {
        HSN::HeapExpBase *k = mSavedHeap;
        ExchangeWord(&gHeapMgr->mCurrentHeap, &k);
    }

    /* 00 */ HSN::HeapExpBase *mSavedHeap;
};
