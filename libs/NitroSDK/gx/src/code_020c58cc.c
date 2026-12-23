#include "code_020c58cc.h"
#include "code_020c52ec.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"
#include "cpu_copy_fill.h"

void LoadTexToBank(s32 a, const void *b, u32 c, u32 d) {
    u32 firstBlock = gTextureBlockTable[a].mFirstBlock << 12;
    u32 secondBlock = gTextureBlockTable[a].mSecondBlock << 12;
    u32 firstSize = gTextureBlockTable[a].mFirstSize << 12;
    u32 dest;
    u32 headSize;

    if (secondBlock == 0) {
        dest = firstBlock + c;
    } else if (c + d < firstSize) {
        dest = firstBlock + c;
    } else if (c >= firstSize) {
        dest = secondBlock + c - firstSize;
    } else {
        headSize = firstSize - c;
        dest = firstBlock + c;
        if (GXi_DmaId != -1 && headSize > 0x30) {
            MI_DmaCopy32(GXi_DmaId, b, (void *) dest, headSize);
        } else {
            MIi_CpuCopy32(b, (void *) dest, headSize);
        }
        if (GXi_DmaId != -1) {
            MI_DmaCopy32Async(GXi_DmaId, b + headSize, (void *) secondBlock, d - headSize, 0, 0);
        } else {
            MIi_CpuCopy32(b + headSize, (void *) secondBlock, d - headSize);
        }
        return;
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, b, (void *) dest, d, 0, 0);
    } else {
        MIi_CpuCopy32(b, (void *) dest, d);
    }
}
