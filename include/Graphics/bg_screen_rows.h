#pragma once

#include "types.h"

struct Bg;

u16 *GetBgWideScreenRow(Bg *background, s32 row);
u16 *GetBgScreenRow(Bg *background, s32 row);
