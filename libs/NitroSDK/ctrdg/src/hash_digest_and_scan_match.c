#include "hash_digest_and_scan_match.h"

void DGT_Hash2SetSource(DGTHash2Context *ctx, const u8 *input, u32 length);
void func_020cca04(DGTHash2Context *ctx, u8 *digest, ...);
void DGT_Hash2Reset(DGTHash2Context *ctx);

void ComputeHashDigest(void *digest, const void *source, u32 size) {
    DGTHash2Context context;

    DGT_Hash2Reset(&context);
    DGT_Hash2SetSource(&context, source, size);
    func_020cca04(&context, digest);
}
