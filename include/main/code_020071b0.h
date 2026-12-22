#pragma once

#include "types.h"

struct ZSort;

s32 func_020b4c78(s32 a);

// Sets up the camera and, if that succeeds, empties the sorted list.
BOOL SetupZSortCamera(s32 camera);

extern struct ZSort *data_020f1894;
