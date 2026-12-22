#include "main/code_020b2760.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::Mgr() : mUnk_04(0), mUnk_08(0), mUnk_0c(0) {}

inline HSN::ObjLinkM<HSN::HeapBase>::ObjLinkM() {
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
}

HSN::HeapBase::HeapBase(u32 *buffer, s32 size) {
    UnkStruct_020b2690 *parent = FindContainingHeap(data_020f1864, (u32) buffer, size, &data_020f1864->mRootHeap);
    func_v5((Mgr *) ((u8 *) parent + 16));
}
