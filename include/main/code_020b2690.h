#pragma once

#include "types.h"
#include "main/code_02000dd8.h"

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size);
HSN::HeapBase *FindContainingHeap(void *mgr, u32 address, u32 size, HSN::HeapBase *heap);
