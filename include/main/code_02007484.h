#pragma once

#include "types.h"
#include "main/code_02007354.h"

// Draws at once when alpha is 31 or 0, else lists the object by its sort key.
void DrawOrAddZSort(void *self, s32 sortKey, s32 unused);
