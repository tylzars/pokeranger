#include "code_020d0e48.h"
#include "code_020c6ad0.h"

extern WMArm9Buf *wm9buf;

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);

WMArm9Buf *func_020d0e48(void) {
    return wm9buf;
}

s32 func_020d0e58(u32 id, u16 paramNum, ...) {
    Unk020d0e58 *e;
    char *b;
    s32 c;
    s32 d;

    if (func_020c6b8c(&data_020f92d0, (OSMessage *) &e, 0) == 0) {
        return 8;
    }
    DC_InvalidateRange(e, 2);
    if ((e->mUnk_00 & 0x8000) == 0) {
        func_020c6ad8(&data_020f92d0, e, 1);
        return 8;
    }
    if (paramNum == 0) {
        DC_StoreRange(wm9buf->mRequestArea, 0x100);
        DC_InvalidateRange(e, 0x100);
        MI_DmaCopy32(wm9buf->mDmaNo, wm9buf->mRequestArea, e, 0x100);
    }
    e->mUnk_00 = id;
    b = (char *) (((u32) (&paramNum) & ~3) + 4);
    d = 0;
    if ((s32) paramNum > 0) {
        do {
            e->mUnk_04[d] = *((u32 *) ((b += 4) - 4));
            d++;
        } while (d < paramNum);
    }
    DC_StoreRange(e, 0x100);
    c = PXI_SendWordByFifo(10, (u32) e, 0);
    func_020c6c38(&data_020f92d0, e, 1);
    if (c < 0) {
        return 8;
    }
    return 2;
}
