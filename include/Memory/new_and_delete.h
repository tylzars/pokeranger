#pragma once

#include "types.h"

void FreeBlock(void *block);
void operator delete(void *block);

struct FontData;

void *AllocBlock(u32 size);
void *operator new(unsigned long size);
