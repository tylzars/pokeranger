#include "code_020c5604.h"
#include "code_020c833c.h"

extern u32 GXi_DmaId;
extern u16 gTexturePaletteBaseTable[];
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void func_020c5604(s32 a, const void *b, u32 c, u32 d) {
    u32 e = gTexturePaletteBaseTable[a >> 4] << 12;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, b, (void *) (e + c), d, 0, 0);
    } else {
        MIi_CpuCopy32(b, (void *) (e + c), d);
    }
}
