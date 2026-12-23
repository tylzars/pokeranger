#include "overlay_load_start_and_unload.h"
#include "rom_archive_init_and_callbacks.h"
#include "cache_flush_and_invalidate.h"
#include "processor_copy_and_fill_loops.h"
#include "file_open_read_and_seek.h"
#include "global_object_destructor_registration.h"

void IC_InvalidateRange(void *startAddr, u32 nBytes);

s32 FSi_GetOverlayBinarySize(FSOverlayInfo *info) {
    if (info->mCompressedSizeAndFlags.bytes[3] & 1) {
        return info->mCompressedSizeAndFlags.f.mCompressed;
    }
    return info->mRamSize;
}

// Invalidates the caches over the overlay and zeroes its uninitialized part.
void FS_ClearOverlayImage(FSOverlayInfo *info) {
    u8 *image;
    s32 imageSize;
    s32 totalSize;

    imageSize = info->mRamSize;
    totalSize = imageSize + info->mBssSize;
    image = info->mRamAddress;
    IC_InvalidateRange(image, totalSize);
    DC_InvalidateRange(image, totalSize);
    MI_CpuFill8(image + imageSize, 0, totalSize - imageSize);
}

void FS_GetOverlayFileID(FSFileID *fileID, FSOverlayInfo *info) {
    FSFileID id;

    id.mArc = &fsi_arc_rom;
    id.mFileId = info->mFileId;
    *fileID = id;
}

u32 LoadOverlayInfoCore(FSOverlayInfo *info, u32 selector, u32 index, FSArchive *arc, u32 ovt9Offset, u32 ovt9Length,
                        u32 ovt7Offset, u32 ovt7Length) {
    u32 file[17];
    FSFileID id;
    u32 off;
    u32 v0;
    u32 v1;

    if (selector == 0) {
        v0 = ovt9Offset;
        v1 = ovt9Length;
    } else {
        v0 = ovt7Offset;
        v1 = ovt7Length;
    }
    off = index << 5;
    if (off >= v1) {
        return 0;
    }
    InitFile((FSFile *) file);
    if (OpenFileDirect((FSFile *) file, arc, v0 + off, v0 + v1, -1) == 0) {
        return 0;
    }
    if (ReadFile((FSFile *) file, info, 0x20) != 0x20) {
        FS_CloseFile((FSFile *) file);
        return 0;
    }
    FS_CloseFile((FSFile *) file);
    info->mTarget = selector;
    FS_GetOverlayFileID(&id, info);
    if (OpenFileFast((FSFile *) file, id) == 0) {
        return 0;
    }
    info->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
    info->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
    FS_CloseFile((FSFile *) file);
    return 1;
}

u32 LoadOverlayInfo(FSOverlayInfo *info, u32 selector, u32 index) {
    u32 file[17];
    FSFileID id;
    OverlayTableImage *table;
    const CARDRomRegion *ovt9Region = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable0;
    const CARDRomRegion *ovt7Region = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable1;

    if (selector == 0) {
        table = &fsi_ovt9;
    } else {
        table = &fsi_ovt7;
    }
    if (table->mData != 0) {
        if ((index << 5) >= table->mSize) {
            return 0;
        }
        MI_CpuCopy8((u8 *) table->mData + (index << 5), info, 0x20);
        info->mTarget = selector;
        InitFile((FSFile *) file);
        FS_GetOverlayFileID(&id, info);
        if (OpenFileFast((FSFile *) file, id) == 0) {
            return 0;
        }
        info->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
        info->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
        FS_CloseFile((FSFile *) file);
        return 1;
    } else {
        return LoadOverlayInfoCore(info, selector, index, &fsi_arc_rom, (u32) ovt9Region->mOffset, ovt9Region->mLength,
                                   (u32) ovt7Region->mOffset, ovt7Region->mLength);
    }
}

u32 LoadOverlayImage(FSOverlayInfo *info) {
    FSFileID fileId;
    u32 file[17];
    s32 binarySize;

    InitFile((FSFile *) file);
    FS_GetOverlayFileID(&fileId, info);
    if (OpenFileFast((FSFile *) file, fileId) == 0) {
        return 0;
    }
    binarySize = FSi_GetOverlayBinarySize(info);
    FS_ClearOverlayImage(info);
    if (binarySize != ReadFile((FSFile *) file, info->mRamAddress, binarySize)) {
        FS_CloseFile((FSFile *) file);
        return 0;
    }
    FS_CloseFile((FSFile *) file);
    return 1;
}

void DGT_Hash2CalcHmac(u8 *digest, const u8 *binPtr, u32 binLen, const u8 *keyPtr, s32 keyLen);
void OS_Terminate(void);
extern OverlayDigest SDK_OVERLAY_DIGEST_END;
extern OverlayDigest gOverlayDigests[];
void MIi_UncompressBackward(u8 *a);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);

static const u8 gOverlayDigestKey[0x40] = {0x21, 0x06, 0xc0, 0xde, 0xba, 0x98, 0xce, 0x3f, 0xa6, 0x92, 0xe3, 0x9d, 0x46,
                                           0xf2, 0xed, 0x01, 0x76, 0xe3, 0xcc, 0x08, 0x56, 0x23, 0x63, 0xfa, 0xca, 0xd4,
                                           0xec, 0xdf, 0x9a, 0x62, 0x78, 0x34, 0x8f, 0x6d, 0x63, 0x3c, 0xfe, 0x22, 0xca,
                                           0x92, 0x20, 0x88, 0x97, 0x23, 0xd2, 0xcf, 0xae, 0xc2, 0x32, 0x67, 0x8d, 0xfe,
                                           0xca, 0x83, 0x64, 0x98, 0xac, 0xfd, 0x3e, 0x37, 0x87, 0x46, 0x58, 0x24};

static const u8 *fsi_digest_key_ptr = gOverlayDigestKey;
static u32 fsi_digest_key_len = sizeof(gOverlayDigestKey);

u32 FSi_CompareDigest(const OverlayDigest *expected, const u8 *data, u32 size) {
    u8 digest[0x14];
    u8 key[0x40];
    u32 offset;
    u32 *digestWord;
    MI_CpuFill8(digest, 0, sizeof(digest));
    MI_CpuCopy8(fsi_digest_key_ptr, key, fsi_digest_key_len);
    DGT_Hash2CalcHmac(digest, data, size, key, fsi_digest_key_len);
    offset = 0;
    digestWord = (u32 *) digest;
    do {
        if (*digestWord != *((u32 *) ((u8 *) expected + offset))) {
            break;
        }
        offset = (u32) (offset + 4);
        digestWord++;
    } while (offset < 0x14);
    return offset == 0x14;
}

void FS_StartOverlay(FSOverlayInfo *info) {
    s32 binarySize;
    u32 isValid;
    void (**initFunc)(void);
    void (**initEnd)(void);

    binarySize = FSi_GetOverlayBinarySize(info);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType == 2) {
        isValid = 0;
        if (info->mCompressedSizeAndFlags.bytes[3] & 2) {
            if (info->mId < (&SDK_OVERLAY_DIGEST_END - gOverlayDigests)) {
                isValid = FSi_CompareDigest(&gOverlayDigests[info->mId], info->mRamAddress, binarySize);
            }
        }
        if (isValid == 0) {
            MI_CpuFill8(info->mRamAddress, 0, binarySize);
            OS_Terminate();
            return;
        }
    }
    if (info->mCompressedSizeAndFlags.bytes[3] & 1) {
        MIi_UncompressBackward(info->mRamAddress + binarySize);
    }
    DC_FlushRange(info->mRamAddress, info->mRamSize);
    initFunc = info->mSinitInit;
    initEnd = info->mSinitInitEnd;
    for (; initFunc < initEnd; initFunc++) {
        if (*initFunc != 0) {
            (*initFunc)();
        }
    }
}

void FS_EndOverlay(FSOverlayInfo *info) {
    DestructorEntry *prev;
    DestructorEntry *removedHead;
    DestructorEntry *removedTail;
    DestructorEntry *chainHead;
    DestructorEntry *entry;
    DestructorEntry *next;
    u32 i;
    u32 j;
    OSIntrMode k;
    u32 destructorAddr;
    while (1) {
        i = (u32) info->mRamAddress;
        j = i + (info->mRamSize + info->mBssSize);
        removedHead = 0;
        removedTail = 0;
        k = OS_DisableInterrupts();
        chainHead = gGlobalDestructorChain;
        prev = 0;
        for (entry = chainHead; entry != 0; entry = next) {
            next = entry->mNext;
            destructorAddr = (u32) entry->mDestructor;
            if (entry->mObject == 0 && destructorAddr >= i && (u32) entry->mDestructor < j ||
                entry->mObject >= i && entry->mObject < j) {
                if (removedTail != 0) {
                    removedTail->mNext = entry;
                } else {
                    removedHead = entry;
                }
                if (chainHead == entry) {
                    gGlobalDestructorChain = next;
                    chainHead = next;
                }
                entry->mNext = 0;
                removedTail = entry;
                if (prev != 0) {
                    prev->mNext = next;
                }
            } else {
                prev = entry;
            }
        }

        OS_RestoreInterrupts(k);
        if (removedHead == 0) {
            return;
        }
        do {
            entry = removedHead->mNext;
            if (removedHead->mDestructor != 0) {
                removedHead->mDestructor(removedHead->mObject);
            }
            removedHead = entry;
        } while (entry != 0);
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
