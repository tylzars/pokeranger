#include "code_020d1218.h"

void OS_GetMacAddress(void *macAddress);
extern u32 tgid_bak;
s32 func_020cf2f4(void *time);
void RTC_Init(void);
s32 func_020d1038(void *wmSysBuf, u16 dmaNo, u32 bufSize);
extern WMArm9Buf *wm9buf;

u16 WM_GetDispersionBeaconPeriod(void) {
    u8 address[6];
    s32 index;
    u16 sum;

    OS_GetMacAddress(address);
    for (index = 0, sum = 0; index < 6; index++) {
        sum = sum + address[index];
    }
    sum = sum + SYSTEM_WORK_PTR->mVblankCount;
    sum = sum * 7;
    return sum % 20 + 200;
}

u16 WM_GetDispersionScanPeriod(void) {
    u8 address[6];
    s32 index;
    u16 sum;

    OS_GetMacAddress(address);
    for (index = 0, sum = 0; index < 6; index++) {
        sum = sum + address[index];
    }
    sum = sum + SYSTEM_WORK_PTR->mVblankCount;
    sum = sum * 13;
    return sum % 10 + 30;
}

u16 WM_GetNextTgid(void) {
    u32 b[3];
    u32 c;

    if (tgid_bak == 0x10000) {
        RTC_Init();
        if (func_020cf2f4(b) == 0) {
            tgid_bak = (u16) (b[2] + (b[1] << 8));
        }
    }
    c = (u16) (tgid_bak + 1);
    tgid_bak = c;
    return c;
}

// Sets up the system buffer for the DMA channel dmaNo and clears WMArm9Buf.mScanOnlyFlag.
s32 WM_Init(void *wmSysBuf, u16 dmaNo) {
    s32 result;

    result = func_020d1038(wmSysBuf, dmaNo, 0xf00);
    if (result == 0) {
        wm9buf->mScanOnlyFlag = 0;
    }
    return result;
}
