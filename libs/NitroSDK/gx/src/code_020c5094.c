#include "code_020c5094.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GX_LoadBGPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000000 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000000 + offset), size);
    }
}

void GXS_LoadBGPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000400 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000400 + offset), size);
    }
}

void GX_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000200 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000200 + offset), size);
    }
}

void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000600 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000600 + offset), size);
    }
}

void GX_LoadOAM(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (0x7000000 + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (0x7000000 + offset), size);
    }
}

void GXS_LoadOAM(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (0x7000400 + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (0x7000400 + offset), size);
    }
}
