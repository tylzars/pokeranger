#pragma once

#include "types.h"
#include "Memory/heap_exp.h"
#include "Memory/heap_mgr.h"
#include "Mode/game_main_loop.h"

u8 ExchangeAlignment(u8 *dest, u8 *source);
u8 ExchangeAllocFromLow(u8 *dest, u8 *source);

struct HeapSettingArg {
    HeapSettingArg() {}
    HeapSettingArg(u8 value) : mValue(value) {}
    /* 00 */ mutable u8 mValue;
};

// Sets the current heap's alignment to 4 and its allocation direction for as long as it lives.
class HeapSettingsScope {
public:
    HeapSettingsScope(const HeapSettingArg &allocFromLow = 0, const HeapSettingArg &alignment = HeapSettingArg()) {
        HSN::HeapExpBase *p = gHeapMgr->mCurrentHeap;
        mHeap = p;
        alignment.mValue = 4;
        mSavedAlignment = ExchangeAlignment(&p->mAlignment, &alignment.mValue);
        mSavedAllocFromLow = ExchangeAllocFromLow(&p->mAllocFromLow, &allocFromLow.mValue);
    }
    ~HeapSettingsScope() {
        mHeap->mAllocFromLow = mSavedAllocFromLow;
        mHeap->mAlignment = mSavedAlignment;
    }

    /* 00 */ HSN::HeapExpBase *mHeap;
    /* 04 */ u8 mSavedAlignment;
    /* 05 */ u8 mSavedAllocFromLow;
};
