#include "code_020c58cc.h"
#include "code_020c52ec.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"
#include "cpu_copy_fill.h"

void LoadTexToBank(s32 bankMask, const void *src, u32 offset, u32 size) {
    u32 firstBlock = gTextureBlockTable[bankMask].mFirstBlock << 12;
    u32 secondBlock = gTextureBlockTable[bankMask].mSecondBlock << 12;
    u32 firstSize = gTextureBlockTable[bankMask].mFirstSize << 12;
    u32 dest;
    u32 headSize;

    if (secondBlock == 0) {
        dest = firstBlock + offset;
    } else if (offset + size < firstSize) {
        dest = firstBlock + offset;
    } else if (offset >= firstSize) {
        dest = secondBlock + offset - firstSize;
    } else {
        headSize = firstSize - offset;
        dest = firstBlock + offset;
        if (GXi_DmaId != -1 && headSize > 0x30) {
            MI_DmaCopy32(GXi_DmaId, src, (void *) dest, headSize);
        } else {
            MIi_CpuCopy32(src, (void *) dest, headSize);
        }
        if (GXi_DmaId != -1) {
            MI_DmaCopy32Async(GXi_DmaId, src + headSize, (void *) secondBlock, size - headSize, 0, 0);
        } else {
            MIi_CpuCopy32(src + headSize, (void *) secondBlock, size - headSize);
        }
        return;
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) dest, size);
    }
}
