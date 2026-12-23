#include "code_020b7f44.h"
#include "code_020c76dc.h"
#include "code_020badb8.h"
#include "code_020b9328.h"
#include "hash_digest_and_scan_match.h"

void (*gSignatureFree)(void *);
void *(*gSignatureAlloc)(u32);

s32 ComputeModPowFromBytes(u8 *a, s32 b, u8 *c, s32 d, const u8 *e, s32 f, u32 g) {
    BigNumber base;
    BigNumber i;
    BigNumber j;
    BigNumber k;
    BigNumberPool *pool;
    s32 length;
    if (a == 0 || c == 0 || e == 0) {
        return -3;
    }
    pool = BigNumberPoolCreate();
    BigNumberInit(&base);
    BigNumberInit(&i);
    BigNumberInit(&j);
    BigNumberInit(&k);
    if (BigNumberFromBytes(c, d, &base) == 0) {
        return -2;
    }
    if (BigNumberSetWord(&j, g) == 0) {
        return -2;
    }
    if (BigNumberFromBytes(e, f, &k) == 0) {
        return -2;
    }
    BigNumberModPow(&i, &base, &j, &k, pool);
    if ((BigNumberBitLength(&i) + 7) / 8 > b) {
        return -1;
    }
    length = BigNumberToBytes(&i, a);
    BigNumberFree(&base);
    BigNumberFree(&i);
    BigNumberFree(&j);
    BigNumberFree(&k);
    if (pool != 0) {
        BigNumberPoolFree(pool);
    }
    return length;
}

s32 ReadTagAndLength(u8 **a, u32 *b, s32 c, u32 *d) {
    u8 *pos = *a;
    u32 newRemaining = 0;
    u32 contentLen = 0;
    u8 tagByte = *pos++;
    u32 i;
    u8 j;
    i = *b;
    if (tagByte != c) {
        return 0;
    }
    if (i < 1) {
        return 0;
    }
    i = *b - 1;
    j = *pos;
    if ((j & 0x80) != 0) {
        j = j & 0x7f;
        if (i < j + 1) {
            return 0;
        }
        newRemaining = i - j;
        if (d != 0) {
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
    *a = pos;
    *b = newRemaining;
    if (d != 0) {
        *d = contentLen;
    }
    return 1;
}

s32 FindSignaturePayload(u8 *a, u32 b, u8 **c, u32 *d) {
    u8 *end;
    u8 *cursor;
    s32 padIndex;
    if (b < 10) {
        return 0;
    }
    end = a + b;
    if (*a != 1) {
        return 0;
    }
    cursor = a + 1;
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
    *d = end - (cursor + 1);
    *c = cursor + 1;
    return 1;
}

s32 FindSignatureDigest(u8 *a, u32 b, u8 **c, u32 *d, u8 **e, u32 *f) {
    u32 contentLen;
    if (ReadTagAndLength(&a, &b, 0x30, 0) == 0) {
        return 0;
    }
    if (ReadTagAndLength(&a, &b, 0x30, 0) == 0) {
        return 0;
    }
    if (ReadTagAndLength(&a, &b, 6, &contentLen) == 0) {
        return 0;
    }
    if (c != 0) {
        *c = a;
    }
    if (d != 0) {
        *d = contentLen;
    }
    a += contentLen;
    if (b < contentLen) {
        return 0;
    }
    b = b - contentLen;
    if (ReadTagAndLength(&a, &b, 5, &contentLen) == 0) {
        return 0;
    }
    a += contentLen;
    if (b < contentLen) {
        return 0;
    }
    b = b - contentLen;
    if (ReadTagAndLength(&a, &b, 4, &contentLen) == 0) {
        return 0;
    }
    if (e != 0) {
        *e = a;
    }
    if (f != 0) {
        *f = contentLen;
    }
    return 1;
}

s32 DoesSignatureMatchDigest(u8 *a, u8 *b, const u8 *c) {
    u8 decrypted[256];
    u8 *payload;
    u32 payloadSize = 0;
    u8 *digest;
    u32 digestSize = 0;
    s32 i;
    u8 *k;
    if (FindSignaturePayload(decrypted, ComputeModPowFromBytes(decrypted, 0x100, b, 0x80, c, 0x80, 0x10001), &payload,
                             &payloadSize) == 0) {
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
        if (*k != *a) {
            return 0;
        }
        a++;
        k++;
    }
    return 1;
}

s32 DoesSignatureMatchData(u8 *data, s32 size, u8 *signature, const u8 *key) {
    u8 digest[20];
    ComputeHashDigest(digest, data, size);
    return DoesSignatureMatchDigest(digest, signature, key);
}

void *AllocSignatureMemory(u32 a) {
    if (gSignatureAlloc != 0) {
        return gSignatureAlloc(a);
    }
    return OS_AllocFromHeap(ARENA_SLOT_MAIN_RAM, -1, a);
}

void FreeSignatureMemory(void *a) {
    if (gSignatureFree != 0) {
        gSignatureFree(a);
        return;
    }
    OS_FreeToHeap(ARENA_SLOT_MAIN_RAM, -1, a);
}

void SetSignatureWorkAllocator(void *(*alloc)(u32), void (*free)(void *)) {
    gSignatureAlloc = alloc;
    gSignatureFree = free;
}
