#include "code_020cca04.h"
#include "digest_hash_block.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void func_020c87c4(u32 data, void *destp, u32 size);
static void (*gHash2BlockFunc)(DGTHash2Context *ctx, const void *block, u32 size) = DGTi_hash2_arm4_small;

void DGT_Hash2SetSource(DGTHash2Context *ctx, const u8 *input, u32 length) {
    u8 *buf;
    u32 n;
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
            n = 0x40 - ctx->mBufferLen;
            MI_CpuCopy8(input, buf + ctx->mBufferLen, n);
            length -= n;
            input += n;
            gHash2BlockFunc(ctx, buf, 0x40);
            ctx->mBufferLen = 0;
        } else {
            MI_CpuCopy8(input, buf + ctx->mBufferLen, length);
            ctx->mBufferLen += length;
            return;
        }
    }
    if (length >= 0x40) {
        n = length & ~0x3f;
        length -= n;
        if (((u32) input & 3) == 0) {
            gHash2BlockFunc(ctx, input, n);
            input += n;
        } else {
            do {
                MI_CpuCopy8(input, buf, 0x40);
                input += 0x40;
                gHash2BlockFunc(ctx, buf, 0x40);
                n -= 0x40;
            } while ((s32) n > 0);
        }
    }
    ctx->mBufferLen = length;
    if (length != 0) {
        MI_CpuCopy8(input, buf, length);
    }
}

void Hash2GetDigest(DGTHash2Context *ctx, u8 *digest, ...) {
    u32 *w;
    u8 *buf;
    u32 len;
    s32 i;
    u32 v;
    volatile u32 zero;

    len = ctx->mBufferLen;
    w = (u32 *) ctx->mMessageBlock;
    i = (s32) len >> 2;
    if ((len & 3) == 0) {
        w[i] = 0;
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
            w[i] = 0;
        }
        gHash2BlockFunc(ctx, w, 0x40);
        i = 0;
    }
    for (; i < 14; i++) {
        w[i] = 0;
    }
    v = ctx->mBitCountLow;
    buf[0x3f] = v;
    buf[0x3e] = v >> 8;
    buf[0x3d] = v >> 16;
    buf[0x3c] = v >> 24;
    v = ctx->mBitCountHigh;
    buf[0x3b] = v;
    buf[0x3a] = v >> 8;
    buf[0x39] = v >> 16;
    buf[0x38] = v >> 24;
    gHash2BlockFunc(ctx, w, 0x40);
    v = ctx->mWords[0];
    digest[0] = v >> 24;
    digest[1] = v >> 16;
    digest[2] = v >> 8;
    digest[3] = v;
    v = ctx->mWords[1];
    digest[4] = v >> 24;
    digest[5] = v >> 16;
    digest[6] = v >> 8;
    digest[7] = v;
    v = ctx->mWords[2];
    digest[8] = v >> 24;
    digest[9] = v >> 16;
    digest[10] = v >> 8;
    digest[11] = v;
    v = ctx->mWords[3];
    digest[12] = v >> 24;
    digest[13] = v >> 16;
    digest[14] = v >> 8;
    digest[15] = v;
    v = ctx->mWords[4];
    digest[16] = v >> 24;
    digest[17] = v >> 16;
    digest[18] = v >> 8;
    digest[19] = v;
    ctx->mBufferLen = 0;
    zero = 0;
    func_020c87c4(zero, &ctx, 4);
}
