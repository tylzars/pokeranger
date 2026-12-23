#include "code_020d2128.h"
#include "code_020c833c.h"
#include "cpu_copy_fill.h"
#include "cartridge_slot_access.h"
#include "code_020c5e84.h"
#include "code_020c6fb0.h"

s32 OS_UnLockCartridge(u16 a);

s32 CopyCartridge16(u32 a, void *b, u32 c) {
    return CopyCartridge(0, (void *) a, b, c, 0x11);
}

s32 CopyCartridge(u32 a, void *b, void *c, u32 d, u32 e) {
    u8 *srcByte;
    u8 *dstByte;
    u32 i;

    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    LockCartridge(CTRDGi_Work[1]);
    if ((e & 1) == 0) {
        MI_StopDma(a);
        DC_FlushRange(c, d);
    }
    switch (e) {
        case 0x10:
            MI_DmaCopy16(a, b, c, d);
            break;
        case 0x20:
            MI_DmaCopy32(a, b, c, d);
            break;
        case 0x11:
            MIi_CpuCopy16(b, c, d);
            break;
        case 0x21:
            MIi_CpuCopy32(b, c, d);
            break;
        case 1:
            srcByte = (u8 *) b;
            dstByte = (u8 *) c;
            for (i = 0; i < d; i++) {
                *dstByte++ = *srcByte++;
            }
            break;
    }
    OS_UnLockCartridge(CTRDGi_Work[1]);
    return CTRDG_IsExisting() != 0;
}

s32 ReadCartridge32(u32 a, void *b) {
    return AccessCartridge(a, 0, b, 0x41);
}

s32 AccessCartridge(u32 a, u32 b, void *c, u32 d) {
    if (CTRDG_IsExisting() == 0) {
        return 0;
    }
    LockCartridge(CTRDGi_Work[1]);
    switch (d) {
        case 0x11:
            if (c != 0) {
                *(u8 *) c = *(u8 *) a;
            }
            break;
        case 0x21:
            if (c != 0) {
                *(u16 *) c = *(u16 *) a;
            }
            break;
        case 0x41:
            if (c != 0) {
                *(u32 *) c = *(u32 *) a;
            }
            break;
        case 0x10:
            *(u8 *) a = b;
            break;
        case 0x20:
            *(u16 *) a = b;
            break;
        case 0x40:
            *(u32 *) a = b;
            break;
    }
    OS_UnLockCartridge(CTRDGi_Work[1]);
    return CTRDG_IsExisting() != 0;
}
