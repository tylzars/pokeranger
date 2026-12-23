#include "code_020b7f44.h"
#include "code_020c76dc.h"
#include "code_020badb8.h"
#include "code_020b9328.h"
#include "hash_digest_and_scan_match.h"

void (*gSignatureFree)(void *);
void *(*gSignatureAlloc)(u32);

s32 ComputeModPowFromBytes(u8 *a, s32 b, u8 *c, s32 d, const u8 *e, s32 f, u32 g) {
    BigNumber h;
    BigNumber i;
    BigNumber j;
    BigNumber k;
    BigNumberPool *l;
    s32 m;
    if (a == 0 || c == 0 || e == 0) {
        return -3;
    }
    l = BigNumberPoolCreate();
    BigNumberInit(&h);
    BigNumberInit(&i);
    BigNumberInit(&j);
    BigNumberInit(&k);
    if (BigNumberFromBytes(c, d, &h) == 0) {
        return -2;
    }
    if (BigNumberSetWord(&j, g) == 0) {
        return -2;
    }
    if (BigNumberFromBytes(e, f, &k) == 0) {
        return -2;
    }
    BigNumberModPow(&i, &h, &j, &k, l);
    if ((BigNumberBitLength(&i) + 7) / 8 > b) {
        return -1;
    }
    m = BigNumberToBytes(&i, a);
    BigNumberFree(&h);
    BigNumberFree(&i);
    BigNumberFree(&j);
    BigNumberFree(&k);
    if (l != 0) {
        BigNumberPoolFree(l);
    }
    return m;
}

s32 ReadTagAndLength(u8 **a, u32 *b, s32 c, u32 *d) {
    u8 *e = *a;
    u32 f = 0;
    u32 g = 0;
    u8 h = *e++;
    u32 i;
    u8 j;
    i = *b;
    if (h != c) {
        return 0;
    }
    if (i < 1) {
        return 0;
    }
    i = *b - 1;
    j = *e;
    if ((j & 0x80) != 0) {
        j = j & 0x7f;
        if (i < j + 1) {
            return 0;
        }
        f = i - j;
        if (d != 0) {
            e++;
            do {
                g = (g << 7) + (*e & 0x7f);
                j--;
            } while (j != 0);
        } else {
            e += j;
        }
    } else {
        e++;
        g = j;
        if (i < 1) {
            return 0;
        }
        f = i - 1;
    }
    *a = e;
    *b = f;
    if (d != 0) {
        *d = g;
    }
    return 1;
}

s32 FindSignaturePayload(u8 *a, u32 b, u8 **c, u32 *d) {
    u8 *e;
    u8 *f;
    s32 g;
    if (b < 10) {
        return 0;
    }
    e = a + b;
    if (*a != 1) {
        return 0;
    }
    f = a + 1;
    for (g = 0; g < 8; g++) {
        if (*f++ != 0xff) {
            return 0;
        }
    }
    if (f != e) {
        do {
            if (*f != 0xff) {
                break;
            }
            f++;
        } while (f != e);
    }
    if (f == e) {
        return 0;
    }
    if (*f != 0) {
        return 0;
    }
    *d = e - (f + 1);
    *c = f + 1;
    return 1;
}

s32 FindSignatureDigest(u8 *a, u32 b, u8 **c, u32 *d, u8 **e, u32 *f) {
    u32 g;
    if (ReadTagAndLength(&a, &b, 0x30, 0) == 0) {
        return 0;
    }
    if (ReadTagAndLength(&a, &b, 0x30, 0) == 0) {
        return 0;
    }
    if (ReadTagAndLength(&a, &b, 6, &g) == 0) {
        return 0;
    }
    if (c != 0) {
        *c = a;
    }
    if (d != 0) {
        *d = g;
    }
    a += g;
    if (b < g) {
        return 0;
    }
    b = b - g;
    if (ReadTagAndLength(&a, &b, 5, &g) == 0) {
        return 0;
    }
    a += g;
    if (b < g) {
        return 0;
    }
    b = b - g;
    if (ReadTagAndLength(&a, &b, 4, &g) == 0) {
        return 0;
    }
    if (e != 0) {
        *e = a;
    }
    if (f != 0) {
        *f = g;
    }
    return 1;
}

s32 DoesSignatureMatchDigest(u8 *a, u8 *b, const u8 *c) {
    u8 d[256];
    u8 *e;
    u32 f = 0;
    u8 *g;
    u32 h = 0;
    s32 i;
    u8 *k;
    if (FindSignaturePayload(d, ComputeModPowFromBytes(d, 0x100, b, 0x80, c, 0x80, 0x10001), &e, &f) == 0) {
        return 0;
    }
    if (FindSignatureDigest(e, f, 0, 0, &g, &h) == 0) {
        return 0;
    }
    if (h != 20) {
        return 0;
    }
    k = g;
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
