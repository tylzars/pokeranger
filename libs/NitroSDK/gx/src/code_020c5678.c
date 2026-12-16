#include "code_020c5678.h"
#include "code_020c2540.h"

extern u32 sTexLCDCBlk1;
extern u32 sTexLCDCBlk2;
extern Unk020c5678 gTextureBlockTable[16];
extern u32 sTex;
extern u32 gTextureLoadBankMask;
void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg);
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);
void MI_WaitDma(u32 dmaNo);
void GX_SetBankForTex(s32 tex);

void GX_BeginLoadTex(void) {
    s32 r = GX_ResetBankForTex();

    gTextureLoadBankMask = r;
    sTexLCDCBlk1 = gTextureBlockTable[r].mUnk_00 << 12;
    sTex = gTextureBlockTable[r].mUnk_02 << 12;
    sTexLCDCBlk2 = gTextureBlockTable[r].mUnk_04 << 12;
}

void GX_LoadTex(const void *src, u32 offset, u32 size) {
    u32 e;
    u32 f;
    u8 *d = (u8 *) sTex;

    if (d == 0) {
        f = sTexLCDCBlk1 + offset;
    } else {
        e = sTexLCDCBlk2;
        if (offset + size < e) {
            f = sTexLCDCBlk1 + offset;
        } else if (offset >= e) {
            f = (u32) d + offset - e;
        } else {
            u32 n = e - offset;

            f = sTexLCDCBlk1 + offset;
            if (GXi_DmaId != -1 && n > 0x30) {
                MI_DmaCopy32(GXi_DmaId, src, (void *) f, n);
            } else {
                MIi_CpuCopy32(src, (void *) f, n);
            }
            if (GXi_DmaId != -1) {
                MI_DmaCopy32Async(GXi_DmaId, src + n, d, size - n, 0, 0);
            } else {
                MIi_CpuCopy32(src + n, d, size - n);
            }
            return;
        }
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) f, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) f, size);
    }
}

void GX_EndLoadTex(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTex(gTextureLoadBankMask);
    sTexLCDCBlk2 = 0;
    sTex = 0;
    sTexLCDCBlk1 = 0;
    gTextureLoadBankMask = 0;
}
