#include "code_020c4468.h"
#include "code_020c2540.h"
#include "cpu_copy_fill.h"
#include "code_020c2b08.h"
#include "code_020c833c.h"
#include "code_020c273c.h"
#include "code_020c26b0.h"
#include "code_020c1f28.h"

static u32 gSubObjExtPlttBank;
static u32 gSubBgExtPlttBank;
static u32 gObjExtPaletteLoadBase;
static u32 sOBJExtPltt;
static u32 gBgExtPaletteLoadBaseOffset;
static u32 gBgExtPaletteLoadBase;
static u32 sBGExtPltt;

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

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

void LoadOBJExtPltt(const void *a, u32 b, u32 c) {
    u32 d = gObjExtPaletteLoadBase + b;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, a, (void *) d, c, 0, 0);
    } else {
        MIi_CpuCopy32(a, (void *) d, c);
    }
}

void EndLoadOBJExtPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0;
    gObjExtPaletteLoadBase = 0;
}

void BeginLoadBGExtPltt(void) {
    gSubBgExtPlttBank = GX_ResetBankForSubBGExtPltt();
}

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + 0x6898000), size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + 0x6898000), size);
    }
}

void EndLoadBGExtPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubBGExtPltt(gSubBgExtPlttBank);
    gSubBgExtPlttBank = 0;
}

void BeginLoadOBJExtPltt(void) {
    gSubObjExtPlttBank = GX_ResetBankForSubOBJExtPltt();
}

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + 0x68a0000), size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + 0x68a0000), size);
    }
}

void EndLoadOBJExtPlttSub(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubOBJExtPltt(gSubObjExtPlttBank);
    gSubObjExtPlttBank = 0;
}
