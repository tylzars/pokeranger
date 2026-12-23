#include "main/code_02000b88.h"
#include "main/code_02000f90.h"
#include "main/code_02001afc.h"
#include "main/code_02001184.h"
#include "main/code_0200140c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b2760.h"
#include "main/code_020b2624.h"
#include "registers.h"
#include "main/code_020b0be8.h"
#include "main/code_0209b0fc.h"
#include "main/code_020b2690.h"
#include "main/code_02000d88.h"
#include "main/code_02000dd8.h"
#include "main/code_020a2fb4.h"

#pragma thumb on

Unk02000b88C *gMainLoop;
HeapMgr *gHeapMgr;

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::Mgr() : mUnk_04(0), mUnk_08(0), mUnk_0c(0) {}

inline HSN::ObjLinkM<HSN::HeapBase>::ObjLinkM() {
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
}

inline HSN::HeapBase::HeapBase() {}

inline UnkStruct_02000e10B::UnkStruct_02000e10B() {
    gHeapMgr = (HeapMgr *) this;
    mCurrentHeap = 0;
}

inline UnkStruct_02000e10::UnkStruct_02000e10() {}

inline Unk02000b88C::Unk02000b88C() {
    gMainLoop = this;
}

inline UnkStruct_02001184::UnkStruct_02001184() {}

inline GameMainLoop::GameMainLoop() {
    VBlankIntrWait();
}

void main() {
    HeapView *previousHeap;
    HeapView *newHeap;
    HeapView *previousHeapCopy;
    Unk02000b88B params;
    params.mUnk_00 = 2;
    params.mUnk_04 = 3;
    params.mUnk_08 = -1;
    params.mUnk_0c = 1;
    static HSN::InitializeStd initialize(&params);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    u32 *buffer = func_020b0ef0(data_020f1870, 0);
    static UnkStruct_02000e10 heapMgr;
    static HSN::HeapExp gameHeap(buffer, GetAllocSize(0, buffer));
    newHeap = (HeapView *) &gameHeap;
    previousHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &newHeap);
    static SaveFileMgr saveFileMgr;
    static GameMainLoop *mainLoop = new GameMainLoop;
    mainLoop->func_v2();
    previousHeapCopy = *(HeapView **) &previousHeap;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &previousHeapCopy);
}

#pragma thumb off
