#include "code_020c5034.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GX_LoadOBJ(const void *src, u32 offset, u32 size) {
    enum { OBJ_VRAM_BASE_NONE } base = 0x6400000;

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (base + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (base + offset), size);
    }
}
