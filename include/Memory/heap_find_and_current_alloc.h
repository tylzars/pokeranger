#pragma once

#include "types.h"
#include "Memory/heap_exp_and_heap_mgr.h"

void *AllocFromCurrentHeap(HeapMgr *mgr, u32 size);
