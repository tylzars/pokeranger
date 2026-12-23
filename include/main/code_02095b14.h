#pragma once

#include "types.h"
#include "main/code_020b51f8.h"

void NopBlockHeapWrapper(BlockHeap *heap);

void ResetVramHeap(BlockHeap *heap, u32 size);

struct ObjCharsVramMgr;

struct CharsVramRef {
    /* 0x00 */ Unk020b5214B *mBlock;
    /* 0x04 */ ObjCharsVramMgr *mMgr;
};

struct ObjCharsVramMgr {
    /* 0x0000 */ BlockHeap mVramHeap;
    /* 0x0010 */ BlockHeap mNodeHeap;
    /* 0x0020 */ Unk020b5214B mNodes[512];
    /* 0x2820 */ CharsVramRef mRefs[512];
};

void FreeCharsVramBlock(ObjCharsVramMgr *mgr, Unk020b5214B **block);
CharsVramRef *AllocCharsVram(ObjCharsVramMgr *mgr, u32 size, u32 alignment);

ObjCharsVramMgr *InitObjCharsVramMgr(ObjCharsVramMgr *mgr, u32 vramSize);

CharsVramRef *FreeCharsVramRef(CharsVramRef *ref);
