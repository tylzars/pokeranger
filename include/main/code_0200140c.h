#pragma once

#include "types.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

template <class T> T ExchangeWord(T *current, T *value) {
    T previous = *current;
    *current = *value;
    return previous;
}

class HeapSwap {
public:
    HeapSwap(HSN::HeapExpBase *heap) {
        HSN::HeapExpBase *l = heap;
        mSavedHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &l);
    }
    ~HeapSwap() {
        HSN::HeapExpBase *k = mSavedHeap;
        ExchangeWord(&gHeapMgr->mCurrentHeap, &k);
    }

    /* 00 */ HSN::HeapExpBase *mSavedHeap;
};
