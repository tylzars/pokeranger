#pragma once

#include "types.h"
#include "main/code_02001afc.h"

#pragma push
#pragma thumb off

struct HeapMgr;

struct Unk02000b88B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
};

extern "C" s32 GetAllocSize(s32 a, u32 *b);

void main();

extern HeapMgr *gHeapMgr;

class UnkStruct_02000e10B {
public:
    UnkStruct_02000e10B() {
        gHeapMgr = (HeapMgr *) this;
        mCurrentHeap = 0;
    }
    ~UnkStruct_02000e10B() {
        gHeapMgr = 0;
    }

    /* 00 */ s32 mCurrentHeap;
};

#pragma pop
