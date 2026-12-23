#pragma once

#include "types.h"

struct Bg;

void QueueBgScreenRect(Bg *background, u32 bgNumber, s32 tileX, s32 tileY, u16 *entries, s32 width, s32 height);
