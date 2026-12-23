#include "code_020d2128.h"
#include "code_020c833c.h"
#include "cpu_copy_fill.h"
#include "cartridge_slot_access.h"
#include "code_020c5e84.h"
#include "code_020c6fb0.h"

s32 OS_UnLockCartridge(u16 a);

s32 CopyCartridge16(u32 src, void *dst, u32 size) {
    return CopyCartridge(0, (void *) src, dst, size, 0x11);
}

s32 CopyCartridge(u32 dmaNo, void *src, void *dst, u32 size, u32 mode) {
    u8 *srcByte;
    u8 *dstByte;
    u32 i;

    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    LockCartridge(CTRDGi_Work[1]);
    if ((mode & 1) == 0) {
        MI_StopDma(dmaNo);
        DC_FlushRange(dst, size);
    }
    switch (mode) {
        case 0x10:
            MI_DmaCopy16(dmaNo, src, dst, size);
            break;
        case 0x20:
            MI_DmaCopy32(dmaNo, src, dst, size);
            break;
        case 0x11:
            MIi_CpuCopy16(src, dst, size);
            break;
        case 0x21:
            MIi_CpuCopy32(src, dst, size);
            break;
        case 1:
            srcByte = (u8 *) src;
            dstByte = (u8 *) dst;
            for (i = 0; i < size; i++) {
                *dstByte++ = *srcByte++;
            }
            break;
    }
    OS_UnLockCartridge(CTRDGi_Work[1]);
    return CTRDG_IsExisting() != 0;
}

s32 ReadCartridge32(u32 address, void *dst) {
    return AccessCartridge(address, 0, dst, 0x41);
}

s32 AccessCartridge(u32 address, u32 value, void *dst, u32 mode) {
    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    LockCartridge(CTRDGi_Work[1]);
    switch (mode) {
        case 0x11:
            if (dst != 0) {
                *(u8 *) dst = *(u8 *) address;
            }
            break;
        case 0x21:
            if (dst != 0) {
                *(u16 *) dst = *(u16 *) address;
            }
            break;
        case 0x41:
            if (dst != 0) {
                *(u32 *) dst = *(u32 *) address;
            }
            break;
        case 0x10:
            *(u8 *) address = value;
            break;
        case 0x20:
            *(u16 *) address = value;
            break;
        case 0x40:
            *(u32 *) address = value;
            break;
    }
    OS_UnLockCartridge(CTRDGi_Work[1]);
    return CTRDG_IsExisting() != 0;
}
