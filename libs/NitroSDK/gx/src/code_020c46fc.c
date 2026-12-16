#include "code_020c46fc.h"
#include "code_020c2540.h"

extern u32 gBgExtPaletteLoadBaseOffset;
extern u32 sBGExtPltt;
extern u32 gBgExtPaletteLoadBase;
void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg);
extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);
void MI_WaitDma(u32 dmaNo);
void GX_SetBankForBGExtPltt(s32 bgExtPltt);
extern u32 sOBJExtPltt;
extern u32 gObjExtPaletteLoadBase;

void GX_BeginLoadBGExtPltt(void) {
    s32 r = GX_ResetBankForBGExtPltt();

    sBGExtPltt = r;
    switch (r) {
    case 0:
        break;
    case 16:
        gBgExtPaletteLoadBase = 0x06880000;
        gBgExtPaletteLoadBaseOffset = 0;
        break;
    case 64:
        gBgExtPaletteLoadBase = 0x06894000;
        gBgExtPaletteLoadBaseOffset = 0x4000;
        break;
    case 32:
    case 96:
        gBgExtPaletteLoadBase = 0x06890000;
        gBgExtPaletteLoadBaseOffset = 0;
        break;
    }
}

void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    u32 d = gBgExtPaletteLoadBase + offset - gBgExtPaletteLoadBaseOffset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) d, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) d, size);
    }
}

void GX_EndLoadBGExtPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForBGExtPltt(sBGExtPltt);
    sBGExtPltt = 0;
    gBgExtPaletteLoadBase = 0;
    gBgExtPaletteLoadBaseOffset = 0;
}

void GX_BeginLoadOBJExtPltt(void) {
    s32 r = GX_ResetBankForOBJExtPltt();

    sOBJExtPltt = r;
    if (r == 0) {
        return;
    }
    switch (r) {
    case 32:
        gObjExtPaletteLoadBase = 0x06890000;
        break;
    case 64:
        gObjExtPaletteLoadBase = 0x06894000;
        break;
    }
}
