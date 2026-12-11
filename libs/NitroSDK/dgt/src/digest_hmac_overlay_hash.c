#include "digest_hmac_overlay_hash.h"

void func_020cca04(DGTHash2Context *ctx, u8 *digest, ...);
void DGT_Hash2SetSource(DGTHash2Context *ctx, const u8 *input, u32 length);
void DGT_Hash2Reset(DGTHash2Context *ctx);

// HMAC-SHA-1 of bin with key, written to digest; a key longer than 64 bytes is hashed down first. Does nothing if
// digest, bin or key is NULL or binLen or keyLen is 0.
void DGT_Hash2CalcHmac(u8 *digest, const u8 *binPtr, u32 binLen, const u8 *keyPtr, s32 keyLen) {
    u8 innerKeyBlock[0x40];
    u8 outerKeyBlock[0x40];
    u8 tempDigest[0x14];
    DGTHash2Context ctx;
    u8 *tempDigestPtr;
    s32 keyIndex;

    tempDigestPtr = tempDigest;
    if (digest == 0 || binPtr == 0 || binLen == 0 || keyPtr == 0 || keyLen == 0) {
        return;
    }
    if (keyLen > 0x40) {
        DGT_Hash2Reset(&ctx);
        DGT_Hash2SetSource(&ctx, keyPtr, keyLen);
        func_020cca04(&ctx, tempDigestPtr);
        keyPtr = tempDigestPtr;
        keyLen = 0x14;
    }
    for (keyIndex = 0; keyIndex < keyLen; keyIndex++) {
        innerKeyBlock[keyIndex] = *keyPtr ^ 0x36;
        outerKeyBlock[keyIndex] = *keyPtr++ ^ 0x5c;
    }
    for (; keyIndex < 0x40; keyIndex++) {
        innerKeyBlock[keyIndex] = 0x36;
        outerKeyBlock[keyIndex] = 0x5c;
    }
    DGT_Hash2Reset(&ctx);
    DGT_Hash2SetSource(&ctx, innerKeyBlock, 0x40);
    DGT_Hash2SetSource(&ctx, binPtr, binLen);
    func_020cca04(&ctx, tempDigestPtr);
    DGT_Hash2Reset(&ctx);
    DGT_Hash2SetSource(&ctx, outerKeyBlock, 0x40);
    DGT_Hash2SetSource(&ctx, tempDigestPtr, 0x14);
    func_020cca04(&ctx, digest);
}
