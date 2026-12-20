#include "code_020d1038.h"
#include "code_020c6ad0.h"
#include "code_020d14e0.h"
#include "wireless_system_commands.h"

extern WMArm9Buf *wm9buf;
extern OSMessageQueue data_020f92d0;
extern OSMessage data_020f92e4[];
extern u8 data_020f9360[];

void func_020c9fb8(void);
s32 PXI_IsCallbackReady(s32 fifotag, s32 proc);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
void func_020d0988(u32 a, WirelessMessage *b, s32 c);

s32 func_020d1038(WMArm9Buf *a, u16 b, u32 c) {
    s32 d;
    s32 e;
    u8 *f;

    if (wmInitialized != 0) {
        return 3;
    }
    wmInitialized = 1;
    if (a == 0) {
        wmInitialized = 0;
        return 6;
    }
    if (b > 3) {
        wmInitialized = 0;
        return 6;
    }
    if (((u32) a & 0x1f) != 0) {
        wmInitialized = 0;
        return 6;
    }
    func_020c9fb8();
    if (PXI_IsCallbackReady(10, 1) == 0) {
        wmInitialized = 0;
        return 4;
    }
    DC_InvalidateRange(a, c);
    MI_DmaFill32(b, a, 0, c);
    wm9buf = a;
    a->mWM7 = (u8 *) a + 0x200;
    wm9buf->mStatusArea = (WMStatus *) ((u8 *) wm9buf->mWM7 + 0x300);
    wm9buf->mRequestArea = (u8 *) wm9buf->mStatusArea + 0x800;
    wm9buf->mMessageArea = (WirelessMessage *) ((u8 *) wm9buf->mRequestArea + 0x100);
    WmClearFifoRecvFlag();
    wm9buf->mDmaNo = b;
    for (d = 0; d < 16; d++) {
        func_020d1650(d, 0, 0);
    }
    func_020c6ce0(&data_020f92d0, data_020f92e4, 10);
    f = data_020f9360;
    for (e = 0; e < 10; e++) {
        ((WirelessMessage *) f)->mCommand = 0x8000;
        DC_StoreRange(f, 2);
        func_020c6c38(&data_020f92d0, f, 1);
        f += 0x100;
    }
    PXI_SetFifoRecvCallback(10, (void (*)(u32 a, u32 b)) func_020d0988);
    return 0;
}
