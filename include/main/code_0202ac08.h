#pragma once

#include "types.h"

struct Obj;
struct Unk020f1984;

Unk020f1984 *func_0202ac08(Obj *obj);
void FreeBit(u32 *usedMask, s32 bit);
s32 AllocBit(u32 *usedMask);
