#include "Commu/text_digest_check.h"
#include "Memory/new_and_block_alloc.h"
#include "Memory/new_and_delete.h"
#include "one_call_message_digest.h"
#include "processor_copy_and_fill_loops.h"

static u8 gTextDigests[][20] = {
    {0x01, 0x8e, 0xba, 0x1f, 0x6c, 0x71, 0x73, 0x3c, 0x99, 0x10,
     0x39, 0x10, 0x35, 0x47, 0xe3, 0x82, 0x08, 0xad, 0xf2, 0x91},
};

// Compares the digest of the text with the stored ones
BOOL DoesTextMatchDigest(u16 *text, u32 length) {
    u32 i;
    u32 j;
    u32 k;
    s32 isMatch;
    u8 *padded;
    u8 *digest;
    padded = (u8 *) AllocBlock(20);
    MI_CpuFill8(padded, 0xff, 20);
    for (i = 0; i < length; i++) {
        padded[i] = text[i];
    }
    digest = (u8 *) AllocBlock(20);
    ComputeHashDigest(digest, padded, 20);
    isMatch = 0;
    for (j = 0; j < 1; j++) {
        isMatch = 1;
        for (k = 0; k < 20; k++) {
            if (digest[k] != gTextDigests[j][k]) {
                isMatch = 0;
                break;
            }
        }
        if (isMatch != 0) {
            break;
        }
    }
    FreeBlock(digest);
    FreeBlock(padded);
    return isMatch;
}
