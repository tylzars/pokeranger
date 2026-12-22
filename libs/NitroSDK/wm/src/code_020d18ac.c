#include "code_020d18ac.h"
#include "code_020d0988.h"

s32 WMi_CheckStateEx(s32 paramNum, ...);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));

s32 func_020d19c0(WirelessMessageCallback a, s32 c) {
    s32 d = WMi_CheckStateEx(1, 2);

    if (d != 0) {
        return d;
    }
    WMi_SetCallbackTable(8, (void (*)(void *)) a);
    d = SendWirelessCommand(8, 1, c);
    if (d == 0) {
        return 2;
    }
    return d;
}

s32 func_020d19b0(WirelessMessageCallback a) {
    return func_020d19c0(a, 1);
}

s32 func_020d18ac(WirelessMessageCallback a, void *b) {
    Unk020d18ac *c = b;
    Unk020d18acB *d;
    s32 e = WMi_CheckStateEx(3, 2, 3, 5);

    if (e != 0) {
        return e;
    }
    if (c == 0) {
        return 6;
    }
    if (c->mUnk_00 == 0) {
        return 6;
    }
    if (c->mUnk_04 < 1 || c->mUnk_04 > 14) {
        return 6;
    }
    WMi_SetCallbackTable(10, (void (*)(void *)) a);
    d = GetSystemWork()->mRequestArea;
    d->mUnk_00 = 10;
    d->mUnk_02 = c->mUnk_04;
    d->mUnk_04 = c->mUnk_00;
    d->mUnk_08 = c->mUnk_06;
    d->mUnk_0a[0] = c->mUnk_08[0];
    d->mUnk_0a[1] = c->mUnk_08[1];
    d->mUnk_0a[2] = c->mUnk_08[2];
    d->mUnk_0a[3] = c->mUnk_08[3];
    d->mUnk_0a[4] = c->mUnk_08[4];
    d->mUnk_0a[5] = c->mUnk_08[5];
    e = SendWirelessCommand(10, 0);
    if (e == 0) {
        return 2;
    }
    return e;
}
