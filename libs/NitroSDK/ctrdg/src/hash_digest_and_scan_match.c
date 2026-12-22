#include "hash_digest_and_scan_match.h"
#include "code_020cca04.h"

void DGT_Hash2Reset(DGTHash2Context *ctx);

void ComputeHashDigest(void *digest, const void *source, u32 size) {
    DGTHash2Context context;

    DGT_Hash2Reset(&context);
    DGT_Hash2SetSource(&context, source, size);
    Hash2GetDigest(&context, digest);
}
