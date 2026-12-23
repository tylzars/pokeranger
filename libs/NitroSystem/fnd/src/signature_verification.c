#include "signature_verification.h"
#include "heap_block_alloc_and_free.h"
#include "big_number_arithmetic.h"
#include "big_number_modular_power.h"
#include "one_call_message_digest.h"

void (*gSignatureFree)(void *);
void *(*gSignatureAlloc)(u32);

s32 ComputeModPowFromBytes(u8 *out, s32 outSize, u8 *input, s32 inputSize, const u8 *modulus, s32 modulusSize,
                           u32 exponent) {
    BigNumber base;
    BigNumber i;
    BigNumber j;
    BigNumber k;
    BigNumberPool *pool;
    s32 length;
    if (out == 0 || input == 0 || modulus == 0) {
        return -3;
    }
    pool = BigNumberPoolCreate();
    BigNumberInit(&base);
    BigNumberInit(&i);
    BigNumberInit(&j);
    BigNumberInit(&k);
    if (BigNumberFromBytes(input, inputSize, &base) == 0) {
        return -2;
    }
    if (BigNumberSetWord(&j, exponent) == 0) {
        return -2;
    }
    if (BigNumberFromBytes(modulus, modulusSize, &k) == 0) {
        return -2;
    }
    BigNumberModPow(&i, &base, &j, &k, pool);
    if ((BigNumberBitLength(&i) + 7) / 8 > outSize) {
        return -1;
    }
    length = BigNumberToBytes(&i, out);
    BigNumberFree(&base);
    BigNumberFree(&i);
    BigNumberFree(&j);
    BigNumberFree(&k);
    if (pool != 0) {
        BigNumberPoolFree(pool);
    }
    return length;
}

s32 ReadTagAndLength(u8 **cursor, u32 *remaining, s32 tag, u32 *length) {
    u8 *pos = *cursor;
    u32 newRemaining = 0;
    u32 contentLen = 0;
    u8 tagByte = *pos++;
    u32 i;
    u8 j;
    i = *remaining;
    if (tagByte != tag) {
        return 0;
    }
    if (i < 1) {
        return 0;
    }
    i = *remaining - 1;
    j = *pos;
    if ((j & 0x80) != 0) {
        j = j & 0x7f;
        if (i < j + 1) {
            return 0;
        }
        newRemaining = i - j;
        if (length != 0) {
            pos++;
            do {
                contentLen = (contentLen << 7) + (*pos & 0x7f);
                j--;
            } while (j != 0);
        } else {
            pos += j;
        }
    } else {
        pos++;
        contentLen = j;
        if (i < 1) {
            return 0;
        }
        newRemaining = i - 1;
    }
    *cursor = pos;
    *remaining = newRemaining;
    if (length != 0) {
        *length = contentLen;
    }
    return 1;
}

s32 FindSignaturePayload(u8 *block, u32 blockSize, u8 **payload, u32 *payloadSize) {
    u8 *end;
    u8 *cursor;
    s32 padIndex;
    if (blockSize < 10) {
        return 0;
    }
    end = block + blockSize;
    if (*block != 1) {
        return 0;
    }
    cursor = block + 1;
    for (padIndex = 0; padIndex < 8; padIndex++) {
        if (*cursor++ != 0xff) {
            return 0;
        }
    }
    if (cursor != end) {
        do {
            if (*cursor != 0xff) {
                break;
            }
            cursor++;
        } while (cursor != end);
    }
    if (cursor == end) {
        return 0;
    }
    if (*cursor != 0) {
        return 0;
    }
    *payloadSize = end - (cursor + 1);
    *payload = cursor + 1;
    return 1;
}

s32 FindSignatureDigest(u8 *data, u32 size, u8 **objectId, u32 *objectIdSize, u8 **digest, u32 *digestSize) {
    u32 contentLen;
    if (ReadTagAndLength(&data, &size, 0x30, 0) == 0) {
        return 0;
    }
    if (ReadTagAndLength(&data, &size, 0x30, 0) == 0) {
        return 0;
    }
    if (ReadTagAndLength(&data, &size, 6, &contentLen) == 0) {
        return 0;
    }
    if (objectId != 0) {
        *objectId = data;
    }
    if (objectIdSize != 0) {
        *objectIdSize = contentLen;
    }
    data += contentLen;
    if (size < contentLen) {
        return 0;
    }
    size = size - contentLen;
    if (ReadTagAndLength(&data, &size, 5, &contentLen) == 0) {
        return 0;
    }
    data += contentLen;
    if (size < contentLen) {
        return 0;
    }
    size = size - contentLen;
    if (ReadTagAndLength(&data, &size, 4, &contentLen) == 0) {
        return 0;
    }
    if (digest != 0) {
        *digest = data;
    }
    if (digestSize != 0) {
        *digestSize = contentLen;
    }
    return 1;
}

s32 DoesSignatureMatchDigest(u8 *expected, u8 *signature, const u8 *key) {
    u8 decrypted[256];
    u8 *payload;
    u32 payloadSize = 0;
    u8 *digest;
    u32 digestSize = 0;
    s32 i;
    u8 *k;
    if (FindSignaturePayload(decrypted, ComputeModPowFromBytes(decrypted, 0x100, signature, 0x80, key, 0x80, 0x10001),
                             &payload, &payloadSize) == 0) {
        return 0;
    }
    if (FindSignatureDigest(payload, payloadSize, 0, 0, &digest, &digestSize) == 0) {
        return 0;
    }
    if (digestSize != 20) {
        return 0;
    }
    k = digest;
    for (i = 0; i < 20; i++) {
        if (*k != *expected) {
            return 0;
        }
        expected++;
        k++;
    }
    return 1;
}

s32 DoesSignatureMatchData(u8 *data, s32 size, u8 *signature, const u8 *key) {
    u8 digest[20];
    ComputeHashDigest(digest, data, size);
    return DoesSignatureMatchDigest(digest, signature, key);
}

void *AllocSignatureMemory(u32 size) {
    if (gSignatureAlloc != 0) {
        return gSignatureAlloc(size);
    }
    return OS_AllocFromHeap(ARENA_SLOT_MAIN_RAM, -1, size);
}

void FreeSignatureMemory(void *block) {
    if (gSignatureFree != 0) {
        gSignatureFree(block);
        return;
    }
    OS_FreeToHeap(ARENA_SLOT_MAIN_RAM, -1, block);
}

void SetSignatureWorkAllocator(void *(*alloc)(u32), void (*free)(void *)) {
    gSignatureAlloc = alloc;
    gSignatureFree = free;
}
