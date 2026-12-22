#pragma once

#include "types.h"

class UnkStruct_020b2690 {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual UnkStruct_020b2690 *vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();
    virtual u32 vfunc_24();
    virtual u32 vfunc_28();
    virtual void vfunc_2c();
    virtual void vfunc_30();
    virtual void *vfunc_34(u32 a);
    virtual void vfunc_38(u32 a);

    /* 0x04 */ u8 pad_04[0x14];
    /* 0x18 */ UnkStruct_020b2690 *mUnk_18;
    /* 0x1c */ u8 mUnk_1c[0x4];
    /* 0x20 */ u8 mUnk_20;
    /* 0x21 */ u8 mUnk_21;
    /* 0x22 */ u8 mUnk_22;
};

struct HeapMgr {
    /* 0x00 */ UnkStruct_020b2690 *mUnk_00;
    /* 0x04 */ UnkStruct_020b2690 mRootHeap;
};

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size);
UnkStruct_020b2690 *FindContainingHeap(void *mgr, u32 address, u32 size, UnkStruct_020b2690 *heap);
