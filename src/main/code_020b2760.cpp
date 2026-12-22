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

HSN::HeapBase::HeapBase(u32 *a, s32 b) {
    UnkStruct_020b2690 *d = func_020b26b0(data_020f1864, (u32) a, b, &data_020f1864->mUnk_04);
    func_v5((Mgr *) ((u8 *) d + 16));
}
