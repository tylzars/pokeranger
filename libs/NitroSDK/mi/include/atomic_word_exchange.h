#pragma once

#include "types.h"
#include "lock_word_and_bus_ownership.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 MI_SwapWord(u16 a, OSLockWord *b);

#ifdef __cplusplus
}
#endif
