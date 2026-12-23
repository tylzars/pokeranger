#pragma once

#include "types.h"
#include "digest_hmac_overlay_hash.h"

#ifdef __cplusplus
extern "C" {
#endif

void Hash2GetDigest(DGTHash2Context *ctx, u8 *digest, ...);
void DGT_Hash2SetSource(DGTHash2Context *ctx, const u8 *input, u32 length);
void DGT_Hash2Reset(DGTHash2Context *ctx);

#ifdef __cplusplus
}
#endif
