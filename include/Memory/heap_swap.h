#pragma once

#include "types.h"
#include "Memory/heap_find_and_current_alloc.h"
#include "Mode/game_main_loop.h"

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
