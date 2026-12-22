#include "code_020c58cc.h"
#include "code_020c52ec.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void LoadTexToBank(s32 a, const void *b, u32 c, u32 d) {
    u32 e = gTextureBlockTable[a].mFirstBlock << 12;
    u32 f = gTextureBlockTable[a].mSecondBlock << 12;
    u32 g = gTextureBlockTable[a].mFirstSize << 12;
    u32 h;
    u32 n;

    if (f == 0) {
        h = e + c;
    } else if (c + d < g) {
        h = e + c;
    } else if (c >= g) {
        h = f + c - g;
    } else {
        n = g - c;
        h = e + c;
        if (GXi_DmaId != -1 && n > 0x30) {
            MI_DmaCopy32(GXi_DmaId, b, (void *) h, n);
        } else {
            MIi_CpuCopy32(b, (void *) h, n);
        }
        if (GXi_DmaId != -1) {
            MI_DmaCopy32Async(GXi_DmaId, b + n, (void *) f, d - n, 0, 0);
        } else {
            MIi_CpuCopy32(b + n, (void *) f, d - n);
        }
        return;
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, b, (void *) h, d, 0, 0);
    } else {
        MIi_CpuCopy32(b, (void *) h, d);
    }
}
