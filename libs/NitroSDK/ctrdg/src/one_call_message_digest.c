#include "one_call_message_digest.h"
#include "message_digest_reset_update_and_finish.h"

void ComputeHashDigest(void *digest, const void *source, u32 size) {
    DGTHash2Context context;

    DGT_Hash2Reset(&context);
    DGT_Hash2SetSource(&context, source, size);
    Hash2GetDigest(&context, digest);
}
