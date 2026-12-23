#pragma once

#include "types.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

u8 ExchangeFirstByte(u8 *dest, u8 *source);
u8 ExchangeSecondByte(u8 *dest, u8 *source);

struct HeapSettingArg {
    HeapSettingArg() {}
    HeapSettingArg(u8 v) : mValue(v) {}
    /* 00 */ mutable u8 mValue;
};

// Sets the current heap's alignment to 4 and its allocation direction for as long as it lives.
class HeapSettingsScope {
public:
    HeapSettingsScope(const HeapSettingArg &a = 0, const HeapSettingArg &b = HeapSettingArg()) {
        HSN::HeapExpBase *p = gHeapMgr->mCurrentHeap;
        mHeap = p;
        b.mValue = 4;
        mSavedAlignment = ExchangeFirstByte(&p->mAlignment, &b.mValue);
        mSavedAllocFromLow = ExchangeSecondByte(&p->mAllocFromLow, &a.mValue);
    }
    ~HeapSettingsScope() {
        mHeap->mAllocFromLow = mSavedAllocFromLow;
        mHeap->mAlignment = mSavedAlignment;
    }

    /* 00 */ HSN::HeapExpBase *mHeap;
    /* 04 */ u8 mSavedAlignment;
    /* 05 */ u8 mSavedAllocFromLow;
};
