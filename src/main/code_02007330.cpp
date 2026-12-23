#include "main/code_02007330.h"

#pragma thumb off

void ClearPolygonAttr(u32 *flags) {
    *flags = *flags & ~1;
}
