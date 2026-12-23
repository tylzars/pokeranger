#pragma once

#include "types.h"

struct RegionAllocator;

void NopRegionBlockDestructor();

extern RegionAllocator *gRegionAllocator;
