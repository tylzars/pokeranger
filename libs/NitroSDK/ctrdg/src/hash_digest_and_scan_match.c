#include "hash_digest_and_scan_match.h"
#include "code_020cca04.h"
#include "code_020ccd6c.h"

void ComputeHashDigest(void *digest, const void *source, u32 size) {
    DGTHash2Context context;

    DGT_Hash2Reset(&context);
    DGT_Hash2SetSource(&context, source, size);
    Hash2GetDigest(&context, digest);
}
