#pragma once

#include "types.h"

extern "C" BOOL DoesCatchTypeMatch(const u8 *thrownName, const u8 *catchName, u32 *offsetOut);
