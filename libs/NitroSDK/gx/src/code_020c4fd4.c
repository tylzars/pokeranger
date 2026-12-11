#include "code_020c4fd4.h"

void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GXS_LoadOBJ(const void *src, u32 offset, u32 size) {
    enum { SUB_OBJ_BASE_ADDRESS_TYPE } base = 0x6600000;

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (base + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (base + offset), size);
    }
}
