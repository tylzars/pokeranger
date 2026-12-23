#pragma once

#include "types.h"

struct HeapBlock;
struct Unk0201c9c4B;

void FreeBgCharsBlock(u32 bgIndex, HeapBlock **block);
BOOL IsMainScreenBg(u32 bgIndex);

Unk0201c9c4B *AllocBgCharsBlock(u32 bgIndex, u32 size);
