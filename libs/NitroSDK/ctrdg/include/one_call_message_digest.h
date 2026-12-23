#pragma once

#include "types.h"
#include "keyed_message_digest.h"

#ifdef __cplusplus
extern "C" {
#endif

void ComputeHashDigest(void *digest, const void *source, u32 size);

#ifdef __cplusplus
}
#endif
