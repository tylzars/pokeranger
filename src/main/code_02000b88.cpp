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

s32 data_020f1860;
HeapMgr *data_020f1864;

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::Mgr() : mUnk_04(0), mUnk_08(0), mUnk_0c(0) {}

inline HSN::ObjLinkM<HSN::HeapBase>::ObjLinkM() {
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
}

inline HSN::HeapBase::HeapBase() {}

inline UnkStruct_02000e10B::UnkStruct_02000e10B() {
    data_020f1864 = (HeapMgr *) this;
    mUnk_00 = 0;
}

inline UnkStruct_02000e10::UnkStruct_02000e10() {}

inline Unk02000b88C::Unk02000b88C() {
    data_020f1860 = (s32) this;
}

inline UnkStruct_02001184::UnkStruct_02001184() {}

inline GameMainLoop::GameMainLoop() {
    VBlankIntrWait();
}

void main() {
    UnkStruct_020b2690 *c;
    UnkStruct_020b2690 *b;
    UnkStruct_020b2690 *d2;
    Unk02000b88B a;
    a.mUnk_00 = 2;
    a.mUnk_04 = 3;
    a.mUnk_08 = -1;
    a.mUnk_0c = 1;
    static HSN::InitializeStd d(&a);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    u32 *e = func_020b0ef0(data_020f1870, 0);
    static UnkStruct_02000e10 f;
    static HSN::HeapExp g(e, GetAllocSize(0, e));
    b = (UnkStruct_020b2690 *) &g;
    c = func_0200140c(&data_020f1864->mUnk_00, &b);
    static Unk020f187c h;
    static GameMainLoop *i = new GameMainLoop;
    i->func_v2();
    d2 = *(UnkStruct_020b2690 **) &c;
    func_0200140c(&data_020f1864->mUnk_00, &d2);
}

#pragma thumb off
