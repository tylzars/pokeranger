#pragma once

#include "types.h"

// The running state of a hash: five mWords, the bit count (mBitCountLow, mBitCountHigh), the number of buffered bytes
// (mBufferLen) and the 64-byte mMessageBlock they sit in.
typedef struct DGTHash2Context {
    /* 00 */ u32 mWords[5];
    /* 14 */ u32 mBitCountLow;
    /* 18 */ u32 mBitCountHigh;
    /* 1c */ int mBufferLen;
    /* 20 */ u8 mMessageBlock[0x40];
    /* 60 */ u8 mUnk_60[8];
} DGTHash2Context;

#define HASH_BLOCK_BIT_COUNT_OFFSET 0x38
#define HASH_BLOCK_OFFSET_MASK 0x3f

#ifdef __cplusplus
extern "C" {
#endif

void DGT_Hash2CalcHmac(u8 *digest, const u8 *binPtr, u32 binLen, const u8 *keyPtr, s32 keyLen);

#ifdef __cplusplus
}
#endif
