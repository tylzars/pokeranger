#include "code_020c54f0.h"
#include "code_020c2678.h"
#include "code_020c26b0.h"
#include "code_020c273c.h"
#include "code_020c2910.h"
#include "code_020c2b08.h"
#include "main/unk_c_types.h"

extern u32 GXi_DmaId;
void MI_WaitDma(u32 dmaNo);
void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg);
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void func_020c54f0(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTexPltt(gTexturePaletteLoadBankMask);
    gTexturePaletteLoadBankMask = 0;
    sTexPltt = 0;
}

void func_020c5548(const void *src, u32 offset, u32 size) {
    u32 d = sTexPltt + offset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) d, size, 0, 0);
        return;
    }
    MIi_CpuCopy32(src, (void *) d, size);
}
