#include "code_020cc1b8.h"
#include "type_string_match_and_global_object_register.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void DGT_Hash2CalcHmac(u8 *digest, const u8 *binPtr, u32 binLen, const u8 *keyPtr, s32 keyLen);
void MI_CpuFill8(void *dstp, u32 b, u32 c);
void DC_FlushRange(const void *startAddr, u32 nBytes);
void OS_Terminate(void);
extern OverlayDigest SDK_OVERLAY_DIGEST_END;
extern OverlayDigest gOverlayDigests[];
s32 FSi_GetOverlayBinarySize(FSOverlayInfo *info);
void MIi_UncompressBackward(u8 *a);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
u32 LoadOverlayInfo(FSOverlayInfo *info, u32 selector, u32 index);
u32 LoadOverlayImage(FSOverlayInfo *info);

static const u8 gOverlayDigestKey[0x40] = {0x21, 0x06, 0xc0, 0xde, 0xba, 0x98, 0xce, 0x3f, 0xa6, 0x92, 0xe3, 0x9d, 0x46,
                                           0xf2, 0xed, 0x01, 0x76, 0xe3, 0xcc, 0x08, 0x56, 0x23, 0x63, 0xfa, 0xca, 0xd4,
                                           0xec, 0xdf, 0x9a, 0x62, 0x78, 0x34, 0x8f, 0x6d, 0x63, 0x3c, 0xfe, 0x22, 0xca,
                                           0x92, 0x20, 0x88, 0x97, 0x23, 0xd2, 0xcf, 0xae, 0xc2, 0x32, 0x67, 0x8d, 0xfe,
                                           0xca, 0x83, 0x64, 0x98, 0xac, 0xfd, 0x3e, 0x37, 0x87, 0x46, 0x58, 0x24};

static const u8 *fsi_digest_key_ptr = gOverlayDigestKey;
static u32 fsi_digest_key_len = sizeof(gOverlayDigestKey);

u32 FSi_CompareDigest(const OverlayDigest *expected, const u8 *data, u32 size) {
    u8 d[0x14];
    u8 e[0x40];
    u32 f;
    u32 *g;
    MI_CpuFill8(d, 0, sizeof(d));
    MI_CpuCopy8(fsi_digest_key_ptr, e, fsi_digest_key_len);
    DGT_Hash2CalcHmac(d, data, size, e, fsi_digest_key_len);
    f = 0;
    g = (u32 *) d;
    do {
        if (*g != *((u32 *) ((u8 *) expected + f))) {
            break;
        }
        f = (u32) (f + 4);
        g++;
    } while (f < 0x14);
    return f == 0x14;
}

void FS_StartOverlay(FSOverlayInfo *info) {
    s32 b;
    u32 c;
    void (**d)(void);
    void (**e)(void);

    b = FSi_GetOverlayBinarySize(info);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType == 2) {
        c = 0;
        if (info->mCompressedSizeAndFlags.bytes[3] & 2) {
            if (info->mId < (&SDK_OVERLAY_DIGEST_END - gOverlayDigests)) {
                c = FSi_CompareDigest(&gOverlayDigests[info->mId], info->mRamAddress, b);
            }
        }
        if (c == 0) {
            MI_CpuFill8(info->mRamAddress, 0, b);
            OS_Terminate();
            return;
        }
    }
    if (info->mCompressedSizeAndFlags.bytes[3] & 1) {
        MIi_UncompressBackward(info->mRamAddress + b);
    }
    DC_FlushRange(info->mRamAddress, info->mRamSize);
    d = info->mSinitInit;
    e = info->mSinitInitEnd;
    for (; d < e; d++) {
        if (*d != 0) {
            (*d)();
        }
    }
}

void FS_EndOverlay(FSOverlayInfo *info) {
    DestructorEntry *d;
    DestructorEntry *g;
    DestructorEntry *h;
    DestructorEntry *e;
    DestructorEntry *f;
    DestructorEntry *c;
    u32 i;
    u32 j;
    OSIntrMode k;
    u32 b;
    while (1) {
        i = (u32) info->mRamAddress;
        j = i + (info->mRamSize + info->mBssSize);
        g = 0;
        h = 0;
        k = OS_DisableInterrupts();
        e = gGlobalDestructorChain;
        d = 0;
        for (f = e; f != 0; f = c) {
            c = f->mNext;
            b = (u32) f->mDestructor;
            if (f->mObject == 0 && b >= i && (u32) f->mDestructor < j || f->mObject >= i && f->mObject < j) {
                if (h != 0) {
                    h->mNext = f;
                } else {
                    g = f;
                }
                if (e == f) {
                    gGlobalDestructorChain = c;
                    e = c;
                }
                f->mNext = 0;
                h = f;
                if (d != 0) {
                    d->mNext = c;
                }
            } else {
                d = f;
            }
        }

        OS_RestoreInterrupts(k);
        if (g == 0) {
            return;
        }
        do {
            f = g->mNext;
            if (g->mDestructor != 0) {
                g->mDestructor(g->mObject);
            }
            g = f;
        } while (f != 0);
    }
}

u32 FS_UnloadOverlayImage(FSOverlayInfo *info) {
    FS_EndOverlay(info);
    return 1;
}

// Loads an overlay and starts it.
u32 FS_LoadOverlay(u32 selector, u32 index) {
    FSOverlayInfo info;

    if (LoadOverlayInfo(&info, selector, index) == 0 || LoadOverlayImage(&info) == 0) {
        return 0;
    }
    FS_StartOverlay(&info);
    return 1;
}

// Ends a loaded overlay.
u32 FS_UnloadOverlay(u32 selector, u32 index) {
    FSOverlayInfo info;

    if (LoadOverlayInfo(&info, selector, index) == 0 || FS_UnloadOverlayImage(&info) == 0) {
        return 0;
    }
    return 1;
}
