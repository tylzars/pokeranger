#pragma once

#include "types.h"
#include "digest_hmac_overlay_hash.h"

#ifdef __cplusplus
extern "C" {
#endif

void ComputeHashDigest(void *digest, const void *source, u32 size);

#ifdef __cplusplus
}
#endif
