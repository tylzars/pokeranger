#pragma once

#include "types.h"
#include "Memory/initialize_class_and_arena_heap.h"
#include "Runtime/hsn_templates.h"



#pragma push
#pragma thumb off

namespace HSN {

class HeapBase : public ObjLinkM<HeapBase> {
public:
    HeapBase() {}
    HeapBase(u32 *buffer, s32 size);
    virtual s32 GetStart() {
        return 0;
    }
    virtual s32 GetSize() {
        return -16;
    }
    virtual s32 CountBlocks() {
        return 0;
    }
    virtual s32 GetFreeSize() {
        return 0;
    }
    virtual u32 *AllocBytes(s32 size) {
        return NULL;
    }
    virtual void FreeBytes(u32 *block) {}
    virtual void WalkBlocks() {}

    /* 10 */ Mgr mChildHeaps;
};

} // namespace HSN

#pragma pop
