#pragma once

#include "types.h"
#include "print_memory_multibyte_write.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 FileFlushBuffer(FILE *file, u32 *written);

#ifdef __cplusplus
}
#endif
