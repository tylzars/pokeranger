#include "code_020c4468.h"
#include "code_020c2540.h"
#include "cpu_copy_fill.h"
#include "code_020c2b08.h"
#include "code_020c833c.h"
#include "code_020c273c.h"
#include "code_020c26b0.h"

static u32 sBGExtPltt;
static u32 gBgExtPaletteLoadBaseOffset;
static u32 gBgExtPaletteLoadBase;
extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);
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

extern u32 GXi_DmaId;
extern u32 gObjExtPaletteLoadBase;
extern u32 sOBJExtPltt;

void func_020c4688(const void *a, u32 b, u32 c) {
    u32 d = gObjExtPaletteLoadBase + b;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, a, (void *) d, c, 0, 0);
    } else {
        MIi_CpuCopy32(a, (void *) d, c);
    }
}

void func_020c4630(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0;
    gObjExtPaletteLoadBase = 0;
}

void func_020c460c(void) {
    data_020f68ec = GX_ResetBankForSubBGExtPltt();
}

extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + 0x6898000), size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + 0x6898000), size);
    }
}

extern u32 GXi_DmaId;

void func_020c454c(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubBGExtPltt(data_020f68ec);
    data_020f68ec = 0;
}

void func_020c4528(void) {
    data_020f6904 = GX_ResetBankForSubOBJExtPltt();
}

extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + 0x68a0000), size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + 0x68a0000), size);
    }
}

extern u32 GXi_DmaId;

void func_020c4468(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubOBJExtPltt(data_020f6904);
    data_020f6904 = 0;
}
