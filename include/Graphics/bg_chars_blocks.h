#pragma once

#include "types.h"

struct HeapBlock;
struct RegionBlock;

void FreeBgCharsBlock(u32 bgIndex, HeapBlock **block);
BOOL IsMainScreenBg(u32 bgIndex);

RegionBlock *AllocBgCharsBlock(u32 bgIndex, u32 size);
