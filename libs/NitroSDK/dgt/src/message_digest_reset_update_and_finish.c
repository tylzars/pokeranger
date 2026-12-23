#include "message_digest_reset_update_and_finish.h"
#include "digest_hash_block.h"

void DGT_Hash2Reset(DGTHash2Context *ctx) {
    ctx->mWords[0] = 0x67452301u;
    ctx->mWords[1] = 0xefcdab89u;
    ctx->mWords[2] = 0x98badcfeu;
    ctx->mWords[3] = 0x10325476u;
    ctx->mWords[4] = 0xc3d2e1f0u;
    ctx->mBitCountLow = 0x0u;
    ctx->mBitCountHigh = 0x0u;
    ctx->mBufferLen = 0x0u;
}

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void FillWords(u32 data, void *destp, u32 size);
static void (*gHash2BlockFunc)(DGTHash2Context *ctx, const void *block, u32 size) = DGTi_hash2_arm4_small;

void DGT_Hash2SetSource(DGTHash2Context *ctx, const u8 *input, u32 length) {
    u8 *buf;
    u32 chunkLen;
    u32 total;
    u32 prev;

    buf = ctx->mMessageBlock;
    if (length == 0) {
        return;
    }
    prev = ctx->mBitCountLow;
    total = prev + (length << 3);
    if (total < prev) {
        ctx->mBitCountHigh++;
    }
    ctx->mBitCountHigh += length >> 29;
    ctx->mBitCountLow = total;
    if (ctx->mBufferLen != 0) {
        if (ctx->mBufferLen + length >= 0x40) {
            chunkLen = 0x40 - ctx->mBufferLen;
            MI_CpuCopy8(input, buf + ctx->mBufferLen, chunkLen);
            length -= chunkLen;
            input += chunkLen;
            gHash2BlockFunc(ctx, buf, 0x40);
            ctx->mBufferLen = 0;
        } else {
            MI_CpuCopy8(input, buf + ctx->mBufferLen, length);
            ctx->mBufferLen += length;
            return;
        }
    }
    if (length >= 0x40) {
        chunkLen = length & ~0x3f;
        length -= chunkLen;
        if (((u32) input & 3) == 0) {
            gHash2BlockFunc(ctx, input, chunkLen);
            input += chunkLen;
        } else {
            do {
                MI_CpuCopy8(input, buf, 0x40);
                input += 0x40;
                gHash2BlockFunc(ctx, buf, 0x40);
                chunkLen -= 0x40;
            } while ((s32) chunkLen > 0);
        }
    }
    ctx->mBufferLen = length;
    if (length != 0) {
        MI_CpuCopy8(input, buf, length);
    }
}

void Hash2GetDigest(DGTHash2Context *ctx, u8 *digest, ...) {
    u32 *words;
    u8 *buf;
    u32 len;
    s32 i;
    u32 value;
    volatile u32 zero;

    len = ctx->mBufferLen;
    words = (u32 *) ctx->mMessageBlock;
    i = (s32) len >> 2;
    if ((len & 3) == 0) {
        words[i] = 0;
    }
    buf = ctx->mMessageBlock;
    buf[len] = 0x80;
    len++;
    while ((len & 3) != 0) {
        buf[len] = 0;
        len++;
    }
    i++;
    if (ctx->mBufferLen >= 0x38) {
        for (; i < 16; i++) {
            words[i] = 0;
        }
        gHash2BlockFunc(ctx, words, 0x40);
        i = 0;
    }
    for (; i < 14; i++) {
        words[i] = 0;
    }
    value = ctx->mBitCountLow;
    buf[0x3f] = value;
    buf[0x3e] = value >> 8;
    buf[0x3d] = value >> 16;
    buf[0x3c] = value >> 24;
    value = ctx->mBitCountHigh;
    buf[0x3b] = value;
    buf[0x3a] = value >> 8;
    buf[0x39] = value >> 16;
    buf[0x38] = value >> 24;
    gHash2BlockFunc(ctx, words, 0x40);
    value = ctx->mWords[0];
    digest[0] = value >> 24;
    digest[1] = value >> 16;
    digest[2] = value >> 8;
    digest[3] = value;
    value = ctx->mWords[1];
    digest[4] = value >> 24;
    digest[5] = value >> 16;
    digest[6] = value >> 8;
    digest[7] = value;
    value = ctx->mWords[2];
    digest[8] = value >> 24;
    digest[9] = value >> 16;
    digest[10] = value >> 8;
    digest[11] = value;
    value = ctx->mWords[3];
    digest[12] = value >> 24;
    digest[13] = value >> 16;
    digest[14] = value >> 8;
    digest[15] = value;
    value = ctx->mWords[4];
    digest[16] = value >> 24;
    digest[17] = value >> 16;
    digest[18] = value >> 8;
    digest[19] = value;
    ctx->mBufferLen = 0;
    zero = 0;
    FillWords(zero, &ctx, 4);
}
