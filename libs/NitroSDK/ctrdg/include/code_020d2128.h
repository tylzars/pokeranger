#pragma once

#include "types.h"
#include "code_020d23c4.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 AccessCartridge(u32 a, u32 b, void *c, u32 d);
s32 ReadCartridge32(u32 a, void *b);
s32 CopyCartridge(u32 a, void *b, void *c, u32 d, u32 e);
s32 CopyCartridge16(u32 a, void *b, u32 c);

#ifdef __cplusplus
}
#endif
