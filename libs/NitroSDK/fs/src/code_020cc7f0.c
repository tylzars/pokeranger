#include "code_020cc7f0.h"

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void MI_CpuFill8(void *dstp, u32 b, u32 c);
void IC_InvalidateRange(void *startAddr, u32 nBytes);
extern FSArchive fsi_arc_rom;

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
