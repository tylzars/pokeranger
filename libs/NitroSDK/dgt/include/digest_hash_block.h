#pragma once

#include "types.h"
#include "keyed_message_digest.h"

#ifdef __cplusplus
extern "C" {
#endif

void DGTi_hash2_arm4_small(DGTHash2Context *ctx, const void *block, u32 size);

#ifdef __cplusplus
}
#endif
