#include "ov015/code_02108400.h"
#include "ov015/code_0210a354.h"
#include "ov015/code_0210a660.h"
#include "code_020d0988.h"
#include "wireless_link_control.h"
#include "code_020c80ec.h"
#include "ov015/code_0210a64c.h"
#include "code_020c6fb0.h"
#include "ov015/code_0210a1c0.h"
#include "callees_020ca000.h"
#include "ov015/code_0210a350.h"
#include "code_020c8100.h"
#include "cpu_copy_fill.h"
#include "code_020d1650.h"
#include "code_020d1864.h"
#include "code_020d1a1c.h"
#include "code_020d1cf4.h"
#include "code_020d1da8.h"
#include "ov013/code_020fa3a0_ov013.h"

static void (*data_ov015_0210a824)(const char *, ...);
static Unk0210a820 *data_ov015_0210a820;

static const char *data_ov015_0210a774[10] = {"mywh_SYSSTATE_STOP",         "mywh_SYSSTATE_IDLE",
                                              "mywh_SYSSTATE_SCANNING",     "mywh_SYSSTATE_BUSY",
                                              "mywh_SYSSTATE_CONNECTED",    "mywh_SYSSTATE_DATASHARING",
                                              "mywh_SYSSTATE_KEYSHARING",   "mywh_SYSSTATE_MEASURECHANNEL",
                                              "mywh_SYSSTATE_CONNECT_FAIL", "mywh_SYSSTATE_ERROR"};

void func_ov015_0210a1ac() {
    func_ov015_0210a61c(4);
    func_ov015_02109420();
}

Unk0210a19c func_ov015_0210a19c(void *param_1) {
    Unk0210a19c a;
    a.mUnk_00 = func_ov015_0210a458(param_1);
    return a;
}

Unk0210a188 func_ov015_0210a188(void *param_1) {
    Unk0210a188 a;
    a.mUnk_00 = func_ov015_0210a438(param_1);
    return a;
}

BOOL func_ov015_0210a160() {
    if (func_ov015_0210a60c() == 12) {
        u8 *a = func_ov015_0210a638();
        if (*(u32 *) (a + 0x1c) == 0) {
            func_ov015_02109420();
            *(u32 *) (a + 0x1c) = 1;
        }
        return TRUE;
    }
    return FALSE;
}

void func_ov015_0210a134(s32 param_1) {
    Unk0210a514 *a = func_ov015_0210a514();
    for (s32 i = 0; i < 8; i++) {
        if (a->mUnk_00[i].mUnk_00 != 0 && param_1 == a->mUnk_00[i].mUnk_06) {
            a->mUnk_00[i].mUnk_08 = 0;
            a->mUnk_00[i].mUnk_0a = 0;
        }
    }
}

u32 func_ov015_0210a0c8() {
    Unk0210a514 *a = func_ov015_0210a514();
    u16 b = a->mUnk_62;
    if (b & 1) {
        a->mUnk_62 &= ~1;
        return 1;
    }
    if (b & 0x40) {
        a->mUnk_62 &= ~0x40;
        return 7;
    }
    if (b & 0x1000) {
        a->mUnk_62 &= ~0x1000;
        return 13;
    }
    return 0;
}

BOOL func_ov015_0210a084() {
    Unk0210a514 *a = func_ov015_0210a514();
    a->mUnk_60 = 1;
    a->mUnk_62 = WM_GetAllowedChannel();
    if (a->mUnk_62 == 0 || a->mUnk_62 == 0x8000) {
        return FALSE;
    }
    a->mUnk_61 = 102;
    a->mUnk_64 = 0;
    return TRUE;
}

void func_ov015_0210a06c() {
    ParentParameter *a = func_ov015_0210a640();
    a->mBeaconPeriod = WM_GetDispersionBeaconPeriod();
    a->mTgid = WM_GetNextTgid();
}

void func_ov015_0210a040() {
    Unk0210a5c4 *a = func_ov015_0210a5c4();
    a->mUnk_00 = func_ov015_0210a574();
    a->mUnk_04 = func_ov015_0210a640()->mChannel;
    a->mUnk_06 = WM_GetDispersionScanPeriod();
    a->mUnk_08 = 0xff;
    a->mUnk_09 = 0xff;
    a->mUnk_0a = 0xff;
    a->mUnk_0b = 0xff;
    a->mUnk_0c = 0xff;
    a->mUnk_0d = 0xff;
}

void func_ov015_0210a000() {
    Unk0210a5c4 *a = func_ov015_0210a5c4();
    u16 b = WM_GetAllowedChannel();
    if (b != 0) {
        for (s32 i = 0; i < 16; i++) {
            s32 c = (a->mUnk_04 + i) % 16;
            if (b & (1 << c)) {
                a->mUnk_04 = c + 1;
                break;
            }
        }
    }
}

void func_ov015_02109fe4(WirelessMessage *param_1) {
    func_ov015_0210a660(param_1->mState);
    if (param_1->mResultCode == 8) {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_02109fcc(WirelessMessage *param_1) {
    func_ov015_0210a660(param_1->mReplyState);
    if (param_1->mResultCode != 0) {
        func_ov015_0210a664(param_1->mResultCode);
    }
}

void func_ov015_02109f88(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        func_ov015_0210a61c(2);
        if (func_ov015_0210a60c() == 12) {
            func_ov015_02109638();
            func_ov015_0210a61c(2);
        } else if (!func_ov015_02109468()) {
            func_ov015_02109638();
            func_ov015_0210a61c(2);
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_02109638();
    }
}

void func_ov015_02109f48(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        if (func_ov015_0210a60c() == 12) {
            WM_Finish();
            func_ov015_0210a61c(12);
            func_ov015_0210a534(1);
        } else {
            func_ov015_0210a61c(1);
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a61c(4);
        func_020c80ec();
    }
}

void func_ov015_02109edc(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        Unk0210a514 *a = func_ov015_0210a514();
        u16 b = param_1->mUnk_0a;
        if (a->mUnk_61 > b) {
            a->mUnk_61 = b;
            a->mUnk_64 = param_1->mReplyState;
        }
        u32 c = func_ov015_0210a0c8();
        if (c) {
            if (!func_ov015_02109608(c)) {
                func_ov015_0210a1ac();
            }
        } else if (a->mUnk_61 < 0x66) {
            func_ov015_0210a06c();
            if (!func_ov015_021095c8()) {
                func_ov015_0210a1ac();
            }
        } else {
            func_ov015_0210a1ac();
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_02109eb0(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        if (!func_ov015_0210a160() && !func_ov015_021095a8()) {
            func_ov015_0210a1ac();
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_02109d98(WirelessMessage *param_1) {
    func_ov015_0210a660(param_1->mReplyState);
    if (param_1->mResultCode == 0) {
        Unk0210a514 *a = func_ov015_0210a514();
        func_ov015_0210a61c(8);
        if (func_ov015_0210a160()) {
            return;
        }
        if (a->mUnk_60 == 1) {
            a->mUnk_60 = 2;
        }
        switch (param_1->mReplyState) {
            case 0:
                if (!func_ov015_02109488()) {
                    func_ov015_0210a1ac();
                } else {
                    func_ov015_0210a568(0);
                }
                break;
            case 2:
                break;
            case 7:
                func_ov015_0210a64c(func_ov015_0210a514());
                if (a->mUnk_60 == 2) {
                    Unk0210a210B *b = (Unk0210a210B *) param_1->mPeerBytes;
                    if (b[0].mUnk_00_0 == func_ov015_0210a4bc() && b[0].mUnk_00_8 <= func_ov015_0210a4a8() &&
                        b[1].mUnk_00_16 == func_ov015_0210a498()) {
                        Unk0210a514 *c = func_ov015_0210a514();
                        Unk0210a19c d = func_ov015_0210a19c(&param_1->mUnk_0a);
                        Unk0210a188B e;
                        e.mUnk_00 = func_ov015_0210a188(&param_1->mUnk_0a).mUnk_00;
                        e.mUnk_02 = e.mUnk_00;
                        for (s32 i = 0; i < 8; i++) {
                            Unk0210a514B *g = &c->mUnk_00[i];
                            if (g->mUnk_00 == d.mUnk_00) {
                                g->mUnk_06 = param_1->mLength;
                                g->mUnk_0a = 1;
                                break;
                            }
                            if (g->mUnk_00 == 0) {
                                g->mUnk_00 = d.mUnk_00;
                                g->mUnk_04 = e.mUnk_02;
                                g->mUnk_06 = param_1->mLength;
                                g->mUnk_0a = 1;
                                break;
                            }
                        }
                    }
                }
                break;
            case 9:
                func_ov015_0210a134(param_1->mLength);
                break;
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

BOOL func_ov015_02109cf4(WirelessMessage *param_1, Unk0210a574 *param_2) {
    Unk0210a51c *a = func_ov015_0210a51c();
    Unk0210a19c c = func_ov015_0210a19c(&param_2->mUnk_04);
    Unk0210a188 e = func_ov015_0210a188(&param_2->mUnk_04);
    for (s32 i = 0; i < 8; i++) {
        Unk0210a51cB *f = &a->mUnk_00[i];
        Unk0210a51cD *g = &f->mUnk_34;
        if (f->mUnk_00 == c.mUnk_00 && g->mUnk_00 == e.mUnk_00) {
            return TRUE;
        }
        if (a->mUnk_00[i].mUnk_00 == 0) {
            a->mUnk_00[i].mUnk_00 = c.mUnk_00;
            a->mUnk_00[i].mUnk_04 = param_2->mUnk_58;
            a->mUnk_00[i].mUnk_1c = param_2->mUnk_70;
            a->mUnk_00[i].mUnk_34.mUnk_00 = e.mUnk_00;
            a->mUnk_00[i].mUnk_34.mUnk_02 = param_1->mAid;
            return TRUE;
        }
    }
    return FALSE;
}

void func_ov015_02109cdc() {
    func_ov015_0210a000();
    if (!func_ov015_02109580()) {
        func_ov015_0210a1ac();
    }
}

BOOL func_ov015_02109bf0(WirelessMessage *param_1) {
    Unk0210a574 *a = func_ov015_0210a574();
    Unk0210a51c *b = func_ov015_0210a51c();
    if (func_ov015_0210a160()) {
        return TRUE;
    }
    BOOL c = FALSE;
    for (s32 i = 0; i < 8; i++) {
        if (b->mUnk_00[i].mUnk_00 != 0) {
            c = TRUE;
            break;
        }
    }
    if (c && b->mUnk_1c0 == 0) {
        if (!func_ov015_02109560()) {
            func_ov015_0210a1ac();
        }
        return TRUE;
    }
    DC_InvalidateRange(a, 0xc0);
    func_ov015_0210a650(func_ov015_0210a51c());
    if (param_1->mGameInfoLength >= 8 && a->mUnk_44 == func_ov015_0210a4cc()) {
        Unk0210a210B *d = a->mUnk_50;
        if (d[0].mUnk_00_0 == func_ov015_0210a4bc() && d[0].mUnk_00_8 <= func_ov015_0210a4a8() &&
            d[1].mUnk_00_16 == func_ov015_0210a498()) {
            if (func_ov015_02109cf4(param_1, a)) {
                u8 *e = &func_ov015_0210a51c()->mUnk_1c2;
                *e = *e + 1;
                if (*e > 28 && !func_ov015_02109560()) {
                    func_ov015_0210a1ac();
                    return TRUE;
                }
            } else {
                if (!func_ov015_02109560()) {
                    func_ov015_0210a1ac();
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

void func_ov015_02109b78(WirelessMessage *param_1) {
    func_ov015_0210a660(param_1->mReplyState);
    if (param_1->mResultCode == 0) {
        func_ov015_0210a654(func_ov015_0210a574());
        func_ov015_0210a61c(6);
        if (func_ov015_0210a160()) {
            return;
        }
        if (func_ov015_0210a5f0() == 1) {
            func_ov015_0210a51c()->mUnk_1c3_4 = 1;
        }
        switch (param_1->mReplyState) {
            case 5:
                if (func_ov015_02109bf0(param_1)) {
                    return;
                }
            case 4:
                func_ov015_02109cdc();
                break;
            default:
                func_ov015_0210a664(param_1->mResultCode);
                func_ov015_0210a1ac();
                break;
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_02109b20(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        func_ov015_0210a61c(7);
        if (!func_ov015_0210a160() && func_ov015_0210a5f0() == 1 && func_ov015_0210a51c()->mUnk_1c3_4 == 2) {
            if (!func_ov015_0210952c()) {
                func_ov015_0210a1ac();
            } else {
                func_ov015_0210a61c(3);
            }
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_02109a98(WirelessMessage *param_1) {
    func_ov015_0210a660(param_1->mReplyState);
    if (param_1->mResultCode == 0) {
        func_ov015_0210a61c(9);
        if (!func_ov015_0210a160()) {
            switch (param_1->mReplyState) {
                case 6:
                case 8:
                    break;
                case 7:
                    func_ov015_0210a568(param_1->mUnk_0a);
                    func_ov015_0210a54c(1);
                    func_ov015_0210a540(0);
                    if (!func_ov015_02109488()) {
                        func_ov015_0210a1ac();
                    }
                    break;
                case 9:
                    if (func_ov015_0210a558()) {
                        func_ov015_0210a540(1);
                    }
                    func_ov015_0210a54c(0);
                    break;
                default:
                    func_ov015_0210a664(param_1->mResultCode);
                    func_ov015_0210a1ac();
                    break;
            }
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_02109a40() {
    u8 a = func_ov015_0210a5f0();
    if (a != 1) {
        if (a == 2) {
            if (func_ov015_0210a084() && func_ov015_02109608(func_ov015_0210a0c8())) {
                func_ov015_0210a514()->mUnk_60 = 1;
                func_ov015_0210a61c(3);
            } else {
                func_ov015_0210a1ac();
            }
        }
    } else {
        func_ov015_0210a040();
        if (!func_ov015_02109580()) {
            func_ov015_0210a1ac();
        } else {
            func_ov015_0210a61c(3);
        }
    }
}

void func_ov015_02109a04(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        u16 a = param_1->mUnk_0a;
        for (s32 i = 1; i < 16; i++) {
            if (a & (1 << i)) {
                func_ov015_0210a134(i);
            }
        }
        if (func_ov015_0210a160() == 0) {
            return;
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_021099b8(WirelessMessage *param_1) {
    func_ov015_0210a660(param_1->mState);
    if (param_1->mResultCode == 0) {
        if (param_1->mCommand == 14 && func_ov015_0210a160()) {
            return;
        }
        u8 a = func_ov015_0210a5f0();
        if (a != 1) {
            if (a == 2) {
                func_ov015_0210a61c(10);
            }
        } else {
            func_ov015_0210a61c(11);
        }
    } else if (param_1->mResultCode != 9 && param_1->mResultCode != 13 && param_1->mResultCode != 15) {
        func_ov015_0210a1ac();
    }
}

void func_ov015_0210994c(WirelessMessage *param_1) {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (a->mUnk_19 == 1) {
        Unk0210a210 *b = a->mUnk_0c;
        DC_FlushRange(param_1->mData, param_1->mLength);
        MI_CpuCopy8(param_1->mData, a->mUnk_0c, param_1->mLength);
        if (b->mUnk_00.mUnk_00_0 == func_ov015_0210a4bc() && b->mUnk_00.mUnk_00_8 <= func_ov015_0210a4a8()) {
            func_ov015_0210a1e0(a->mUnk_0c_b);
            if (b->mUnk_08 == a->mUnk_1c) {
                func_ov015_0210a648(a->mUnk_0c);
                if (func_ov015_0210a1c0(a->mUnk_0c_c) && b->mUnk_09 != 1) {
                    a->mUnk_19 = 2;
                } else {
                    a->mUnk_19 = 0;
                }
            }
        }
    }
}

void func_ov015_021098c4(WirelessMessage *param_1) {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (func_ov015_0210a5f0() == 2 && a->mUnk_19 != 2) {
        Unk0210a210 *b = a->mUnk_0c;
        DC_FlushRange(param_1->mData, param_1->mLength);
        MI_CpuCopy8(param_1->mData, a->mUnk_0c, param_1->mLength);
        if (b->mUnk_00.mUnk_00_0 == func_ov015_0210a4bc() && b->mUnk_00.mUnk_00_8 <= func_ov015_0210a4a8()) {
            func_ov015_0210a1e0(a->mUnk_0c_b);
            if (b->mUnk_08 == 0xfd) {
                Unk0210a514 *c = func_ov015_0210a514();
                s32 i;
                for (i = 0; i < 8; i++) {
                    if (param_1->mAid == c->mUnk_00[i].mUnk_06) {
                        c->mUnk_00[i].mUnk_08 = 1;
                        c->mUnk_00[i].mUnk_09 = 3;
                        a->mUnk_1a = 180;
                        a->mUnk_19 = 0;
                        break;
                    }
                }
            }
        }
    }
}

void func_ov015_0210981c(WirelessMessage *param_1) {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (a->mUnk_1c == 0xfd) {
        func_ov015_021098c4(param_1);
        return;
    }
    if (a->mUnk_19 == 1 || *(const u8 *) &a->mUnk_19 == 3) {
        if (a->mUnk_1b == 0) {
            Unk0210a210 *b = a->mUnk_0c;
            DC_FlushRange(param_1->mData, param_1->mLength);
            MI_CpuCopy8(param_1->mData, a->mUnk_0c, param_1->mLength);
            if (b->mUnk_00.mUnk_00_0 == func_ov015_0210a4bc() && b->mUnk_00.mUnk_00_8 <= func_ov015_0210a4a8()) {
                func_ov015_0210a1e0(a->mUnk_0c_b);
                if (b->mUnk_08 == a->mUnk_1c) {
                    func_ov015_0210a648(a->mUnk_0c);
                    a->mUnk_19 = 0;
                    if (func_ov015_0210a1c0(a->mUnk_0c_c)) {
                        if (b->mUnk_08 == 0xfd) {
                            func_ov015_021098c4(param_1);
                        } else {
                            MI_CpuCopy8(a->mUnk_0c_c + b->mUnk_0c_0, a->mUnk_04, b->mUnk_0c_8);
                        }
                        b->mUnk_09 = 0;
                        a->mUnk_1b = 4;
                    } else {
                        b->mUnk_09 = 1;
                    }
                }
            }
        }
    }
}

void func_ov015_02109798(WirelessMessage *param_1) {
    func_ov015_0210a660(param_1->mState);
    if (param_1->mResultCode == 0) {
        switch (param_1->mState) {
            case 21:
                switch (func_ov015_0210a628()) {
                    case 10:
                    case 11:
                        switch (func_ov015_0210a4ec()->mUnk_18) {
                            case 1:
                                func_ov015_0210994c(param_1);
                                break;
                            case 2:
                                func_ov015_0210981c(param_1);
                                break;
                        }
                        break;
                }
                break;
            case 7:
                func_ov015_0210a54c(1);
                func_ov015_0210a540(0);
                break;
            case 9:
                if (func_ov015_0210a558()) {
                    func_ov015_0210a540(1);
                }
                switch (func_ov015_0210a628()) {
                    case 10:
                        func_ov015_0210a134(param_1->mAid);
                        break;
                    case 11:
                        func_ov015_0210a54c(0);
                        break;
                }
                break;
        }
    }
}

void func_ov015_0210976c(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        if (!func_ov015_0210a160()) {
            func_ov015_02109a40();
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a61c(4);
        func_020c80ec();
    }
}

void func_ov015_02109740(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        if (!func_ov015_02109638()) {
            func_020c80ec();
        } else {
            func_ov015_0210a61c(2);
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a1ac();
    }
}

void func_ov015_021096e8(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        func_ov015_0210a568(0);
        if (func_ov015_0210a60c() == 12) {
            if (!func_ov015_021093fc()) {
                func_020c80ec();
            } else {
                func_ov015_0210a61c(3);
            }
        } else {
            if (!func_ov015_02109444()) {
                func_020c80ec();
            } else {
                func_ov015_0210a61c(3);
            }
        }
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a61c(4);
        func_020c80ec();
    }
}

void func_ov015_021096bc(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        func_ov015_0210a61c(12);
        func_ov015_0210a534(1);
    } else {
        func_ov015_0210a664(param_1->mResultCode);
        func_ov015_0210a61c(4);
        func_020c80ec();
    }
}

BOOL func_ov015_0210967c(void *param_1, u32 param_2, u16 param_3) {
    u16 b = func_ov015_0210a5d4();
    s32 a = func_020d1da8(func_ov015_02109fcc, 0, param_1, param_2, param_3, b, 2);
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_0210965c() {
    s32 a = WM_Enable(func_ov015_02109f88);
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109638() {
    s32 a = WM_Disable(func_ov015_02109f48);
    if (a != 2) {
        func_ov015_0210a664(a);
        func_020c80ec();
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109608(u32 param_1) {
    s32 a = func_020d20b0(func_ov015_02109edc, 3, 17, param_1, 30);
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_021095c8() {
    ParentParameter *a = func_ov015_0210a640();
    Unk0210a210B *b = func_ov015_0210a484();
    a->mChannel = func_ov015_0210a514()->mUnk_64;
    a->mUserGameInfo = (UserGameInfo *) b;
    a->mUserGameInfoLength = func_ov015_0210a494();
    s32 c = WM_SetParentParameter(func_ov015_02109eb0, a);
    if (c != 2) {
        func_ov015_0210a664(c);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_021095a8() {
    s32 a = func_020d19b0(func_ov015_02109d98);
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109580() {
    s32 a = func_020d18ac(func_ov015_02109b78, func_ov015_0210a5c4());
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109560() {
    s32 a = WM_EndScan(func_ov015_02109b20);
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_0210952c() {
    u8 *a = func_ov015_0210a474();
    Unk0210a574 *b = func_ov015_0210a574();
    s32 c = func_020d1794(func_ov015_02109a98, b, a, 1, 0);
    if (c != 2) {
        func_ov015_0210a664(c);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109508(u16 param_1) {
    s32 a = func_020d16f8(func_ov015_02109a04, param_1);
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109488() {
    s32 a = func_020d1650(4, func_ov015_02109798, 0);
    if (a != 0) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    BOOL b = func_ov015_0210a640()->mCsFlag == 0;
    u16 c = func_ov015_0210a5b4();
    void *d = func_ov015_0210a594();
    u16 e = func_ov015_0210a5a4();
    void *f = func_ov015_0210a584();
    s32 g = func_020d1f30(func_ov015_021099b8, f, e, d, c, b, 0, 0, 0, 0, 0);
    if (g != 2) {
        func_ov015_0210a664(g);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109468() {
    s32 a = func_020d1cac(func_ov015_0210976c);
    if (a != 2) {
        func_ov015_0210a664(a);
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109444() {
    s32 a = func_020d1c64(func_ov015_02109740);
    if (a != 2) {
        func_ov015_0210a664(a);
        func_020c80ec();
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_02109420() {
    s32 a = WM_Reset(func_ov015_021096e8);
    if (a != 2) {
        func_ov015_0210a664(a);
        func_020c80ec();
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_021093fc() {
    s32 a = WM_End(func_ov015_021096bc);
    if (a != 2) {
        func_ov015_0210a664(a);
        func_020c80ec();
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov015_021093d8() {
    s32 a = func_020d16ac(func_ov015_02109fe4);
    if (a != 0) {
        func_ov015_0210a61c(4);
        return FALSE;
    }
    return TRUE;
}

void func_ov015_021093bc() {
    switch (func_ov015_0210a628()) {
        case 0:
        case 1:
        case 2:
            func_ov015_0210965c();
            break;
    }
}

void func_ov015_02109394(Unk0210a210 *param_1, u32 param_2, u16 param_3) {
    if (param_2 <= func_ov015_0210a640()->mParentMaxSize) {
        DC_FlushRange(param_1, param_2);
        func_ov015_0210967c(param_1, param_2, param_3);
    }
}

u32 func_ov015_0210938c() {
    return 0x5c0;
}

u32 func_ov015_02109384() {
    return 0x5c0;
}

u32 func_ov015_02109360() {
    u32 a = 0xf00;
    a += func_ov015_0210938c() * 2;
    a += func_ov015_02109384() * 2;
    return a + 0x100;
}

enum Unk0210922cA {};

u16 func_ov015_0210922c(Unk0210922c *param_1, u32 param_2) {
    u8 b[8];
    func_ov015_0210a640();
    Unk0210a83c *a = (Unk0210a83c *) func_ov015_0210a638();
    u32 c = param_2 & 31;
    if (c != 0) {
        param_2 += 32 - c;
    }
    OS_GetMacAddress(b);
    a->mUnk_00 = 0;
    a->mUnk_01 = 0;
    a->mUnk_02 = 0;
    a->mUnk_03 = 4;
    a->mUnk_04 = 0x400131;
    a->mUnk_0c = 0;
    a->mUnk_34 = param_2;
    param_2 += 0xf00;
    a->mUnk_38 = param_2;
    a->mUnk_2c = func_ov015_0210938c();
    param_2 += a->mUnk_2c;
    a->mUnk_3c = param_2;
    a->mUnk_30 = func_ov015_02109384();
    param_2 += a->mUnk_30;
    a->mUnk_28 = param_2;
    a->mUnk_24 = param_2 + 0xc0;
    param_2 += 0xe0;
    WM_Init((void *) a->mUnk_34, 2);
    a->mUnk_10 = func_ov015_021093d8();
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_40[0].mUnk_00_0 = 15;
    a->mUnk_40[0].mUnk_00_8 = 1;
    a->mUnk_40[0].mUnk_00_12 = 1;
    a->mUnk_40[1].mUnk_00_0 = param_1->mUnk_00.mUnk_00_0;
    a->mUnk_40[1].mUnk_00_8 = param_1->mUnk_00.mUnk_00_8;
    a->mUnk_40[1].mUnk_00_12 = param_1->mUnk_00.mUnk_00_12;
    a->mUnk_40[1].mUnk_00_16 = param_1->mUnk_00.mUnk_00_16;
    u16 *d = param_1->mUnk_08;
    u16 *e = param_1->mUnk_04;
    u32 i = 0;
    for (; d != 0 && i < 12; i++, d++, e++) {
        a->mUnk_48[i] = *d;
        a->mUnk_60[i] = *e;
    }
    Unk0210922cA f = (Unk0210922cA) a->mUnk_40w[0];
    u32 g = a->mUnk_40w[1];
    a->mUnk_78[0] = f;
    a->mUnk_78[1] = g;
    func_ov015_0210a4dc();
    func_ov015_0210a4ec()->mUnk_08 = (Unk0210a210 *) param_2;
    param_2 += a->mUnk_2c;
    func_ov015_0210a4ec()->mUnk_0c = (Unk0210a210 *) param_2;
    return WM_GetNextTgid();
}

void func_ov015_021091cc() {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (a->mUnk_19 == 1) {
        a->mUnk_1a--;
        if (a->mUnk_1a != 0) {
            return;
        }
        a->mUnk_19 = 0;
    }
    if (a->mUnk_19 == 0) {
        u32 b = 64 - func_ov015_0210a350();
        a->mUnk_08->func_ov015_0210a210(a->mUnk_04, b, 3, a->mUnk_1c);
        func_ov015_02109394(a->mUnk_08, b + func_ov015_0210a350(), 0xffff);
        a->mUnk_19 = 1;
        a->mUnk_1a = 60;
    }
}

void func_ov015_02109110() {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (a->mUnk_19 == 0) {
        if (a->mUnk_1c == 0xfd) {
            Unk0210a514 *b = func_ov015_0210a514();
            s32 i;
            for (i = 0; i < 8; i++) {
                if (b->mUnk_00[i].mUnk_09 != 0) {
                    u16 c = 1 << b->mUnk_00[i].mUnk_06;
                    a->mUnk_08->func_ov015_0210a210(a->mUnk_04, 0, 0, 0xfd);
                    func_ov015_02109394(a->mUnk_08, func_ov015_0210a350(), c);
                    b->mUnk_00[i].mUnk_09--;
                    return;
                }
            }
            a->mUnk_1a--;
            if (a->mUnk_1a == 0) {
                a->mUnk_19 = 2;
            }
        } else {
            func_ov015_0210a350();
            func_ov015_0210938c();
            u8 d = a->mUnk_0c->mUnk_09;
            if (d == 0) {
                if (a->mUnk_1b == 0) {
                    a->mUnk_19 = 2;
                    return;
                }
                a->mUnk_1b--;
            }
            a->mUnk_08->func_ov015_0210a210(a->mUnk_04, 0, d, a->mUnk_1c);
            func_ov015_02109394(a->mUnk_08, func_ov015_0210a350(), 0xffff);
        }
    }
}

void func_ov015_021090ec() {
    switch (func_ov015_0210a4ec()->mUnk_18) {
        case 1:
            func_ov015_021091cc();
            break;
        case 2:
            func_ov015_02109110();
            break;
    }
}

void func_ov015_021090bc() {
    Unk0210a51c *a = func_ov015_0210a51c();
    switch (func_ov015_0210a628()) {
        case 6:
            if (a->mUnk_1c0 != 0) {
                a->mUnk_1c0--;
            }
            break;
        case 11:
            func_ov015_021090ec();
            break;
    }
}

void func_ov015_021090a8() {
    if (func_ov015_0210a628() == 10) {
        func_ov015_021090ec();
    }
}

void func_ov015_02109060() {
    if (func_ov015_0210a628() != 12) {
        if (func_ov015_0210a60c() == 12) {
            if (func_ov015_0210a628() == 7) {
                func_ov015_02109420();
            }
        } else {
            switch (func_ov015_0210a5f0()) {
                case 1:
                    func_ov015_021090bc();
                    break;
                case 2:
                    func_ov015_021090a8();
                    break;
                default:
                    func_ov015_0210a638();
                    func_ov015_0210a628();
                    break;
            }
        }
    }
}

void func_ov015_02109048() {
    func_ov015_0210a500();
    func_ov015_0210a5e4(2);
    func_ov015_021093bc();
}

u32 func_ov015_02109000() {
    u8 a = func_ov015_0210a5f0();
    u32 b = 0;
    if (a != 1) {
        func_020c80ec();
    }
    if (a == 1) {
        Unk0210a51c *c = func_ov015_0210a51c();
        if (c->mUnk_1c3_4 == 1) {
            u32 i;
            for (i = 0; i < 8; i++) {
                if (c->mUnk_00[i].mUnk_00 != 0) {
                    b++;
                }
            }
        }
    }
    return b;
}

u32 func_ov015_02108ff0(u32 param_1) {
    return func_ov015_0210a51c()->mUnk_00[param_1].mUnk_00;
}

u32 func_ov015_02108fa4() {
    u8 a = func_ov015_0210a5f0();
    u32 b = 0;
    if (a != 2) {
        func_020c80ec();
    }
    if (a == 2) {
        Unk0210a514 *c = func_ov015_0210a514();
        if (c->mUnk_60 == 2) {
            u32 i;
            for (i = 0; i < 8; i++) {
                if (c->mUnk_00[i].mUnk_00 != 0 && c->mUnk_00[i].mUnk_0a != 0) {
                    b++;
                }
            }
        }
    }
    return b;
}

u32 func_ov015_02108f54() {
    u8 a = func_ov015_0210a5f0();
    u32 b = 0;
    if (a != 2) {
        func_020c80ec();
    }
    if (a == 2) {
        Unk0210a514 *c = func_ov015_0210a514();
        if (c->mUnk_60 == 2) {
            u32 i;
            for (i = 0; i < 8; i++) {
                if (c->mUnk_00[i].mUnk_00 != 0 && c->mUnk_00[i].mUnk_08 != 0 && c->mUnk_00[i].mUnk_0a != 0) {
                    b++;
                }
            }
        }
    }
    return b;
}

u32 func_ov015_02108f18(u32 param_1) {
    Unk0210a514 *a = func_ov015_0210a514();
    u32 b = 0;
    u32 i;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_00[i].mUnk_00 != 0 && a->mUnk_00[i].mUnk_08 != 0 && a->mUnk_00[i].mUnk_0a != 0) {
            if (b == param_1) {
                return i;
            }
            b++;
        }
    }
    return 0;
}

u32 func_ov015_02108f08(u32 param_1) {
    return func_ov015_0210a514()->mUnk_00[param_1].mUnk_00;
}

void func_ov015_02108ec0(u32 param_1) {
    Unk0210a514 *a = func_ov015_0210a514();
    u32 i;
    u32 b = 0;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_00[i].mUnk_00 != 0 && param_1 != a->mUnk_00[i].mUnk_00 && a->mUnk_00[i].mUnk_0a != 0) {
            b |= 1 << a->mUnk_00[i].mUnk_06;
        }
    }
    if (b != 0) {
        func_ov015_02109508(b);
    }
}

s32 func_ov015_02108ea4() {
    if (*(u32 *) (func_ov015_0210a638() + 32) != 0) {
        return 0;
    }
    return func_020d140c();
}

BOOL func_ov015_02108e80() {
    switch (func_ov015_0210a5f0()) {
        case 1:
            return func_ov015_02109000();
        case 2:
            return func_ov015_02108fa4();
        default:
            return 0;
    }
}

BOOL func_ov015_02108e5c() {
    switch (func_ov015_0210a5f0()) {
        case 1:
            return 0;
        case 2:
            return func_ov015_02108f54();
        default:
            return 0;
    }
}

u32 func_ov015_02108e34(u32 param_1) {
    switch (func_ov015_0210a5f0()) {
        case 1:
            return func_ov015_02108ff0(param_1);
        case 2:
            return func_ov015_02108f08(param_1);
        default:
            return 0;
    }
}

u32 func_ov015_02108e24(s32 param_1) {
    return func_ov015_02108e34(func_ov015_02108f18(param_1));
}

void func_ov015_02108df8(void *param_1, s32 param_2, s32 param_3) {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (param_3 <= 240) {
        a->mUnk_18 = 1;
        a->mUnk_19 = 0;
        a->mUnk_00 = param_1;
        a->mUnk_04 = param_1;
        a->mUnk_10 = param_2;
        a->mUnk_14 = param_2;
        a->mUnk_1a = 120;
        a->mUnk_1b = 0;
        a->mUnk_1c = param_3;
    }
}

void func_ov015_02108dc8() {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (func_ov015_0210a5f0() == 2) {
        a->mUnk_18 = 2;
        a->mUnk_19 = 3;
        a->mUnk_00 = 0;
        a->mUnk_04 = 0;
        a->mUnk_10 = 0;
        a->mUnk_14 = 0;
        a->mUnk_1a = 120;
        a->mUnk_1b = 0;
        a->mUnk_1c = 253;
    }
}

void func_ov015_02108da0(void *param_1) {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    a->mUnk_18 = 2;
    a->mUnk_19 = 3;
    a->mUnk_00 = param_1;
    a->mUnk_04 = param_1;
    a->mUnk_10 = 48;
    a->mUnk_14 = 0;
    a->mUnk_1a = 120;
    a->mUnk_1b = 0;
    a->mUnk_1c = 254;
}

BOOL func_ov015_02108d70() {
    switch (func_ov015_0210a5f0()) {
        case 1:
        case 2:
            switch (func_ov015_0210a628()) {
                case 10:
                case 11:
                    if (func_ov015_0210a4ec()->mUnk_19 == 2) {
                        return TRUE;
                    }
                    break;
            }
            break;
    }
    return FALSE;
}

BOOL func_ov015_02108d40() {
    switch (func_ov015_0210a5f0()) {
        case 1:
        case 2:
            switch (func_ov015_0210a628()) {
                case 10:
                case 11:
                    if (func_ov015_0210a4ec()->mUnk_19 == 2) {
                        return TRUE;
                    }
                    break;
            }
            break;
    }
    return FALSE;
}

BOOL func_ov015_02108d04() {
    if (func_ov015_0210a5f0() == 2) {
        Unk0210a514 *a = func_ov015_0210a514();
        s32 i;
        for (i = 0; i < 8; i++) {
            if (a->mUnk_00[i].mUnk_00 != 0 && a->mUnk_00[i].mUnk_0a != 0) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return func_ov015_0210a558();
}

BOOL func_ov015_02108cec() {
    if (func_ov015_02108e5c()) {
        return TRUE;
    }
    return FALSE;
}

void func_ov015_02108c9c() {
    func_ov015_0210a600(12);
    switch (func_ov015_0210a628()) {
        case 0:
        case 1:
            WM_Finish();
            func_ov015_0210a534(1);
            break;
        case 8:
        case 9:
            if (func_ov015_0210a558() == 0) {
                u8 *a = func_ov015_0210a638();
                func_ov015_02109420();
                *(u32 *) (a + 28) = 1;
            }
            break;
    }
}

u32 func_ov015_02108c8c() {
    return *(u32 *) (func_ov015_0210a638() + 32);
}

void func_ov015_02108c34(u32 param_1) {
    if (data_ov015_0210a824 != 0) {
        data_ov015_0210a824("%s -> ", data_ov015_0210a774[data_ov015_0210a820->mUnk_104c]);
    }
    data_ov015_0210a820->mUnk_104c = param_1;
    if (data_ov015_0210a824 != 0) {
        data_ov015_0210a824("%s\n", data_ov015_0210a774[data_ov015_0210a820->mUnk_104c]);
    }
}

void func_ov015_02108c14(s32 param_1) {
    if (data_ov015_0210a820->mUnk_104c - 9 > 1) {
        data_ov015_0210a820->mUnk_1050 = param_1;
    }
}

BOOL func_ov015_02108b84() {
    if (data_ov015_0210a820->mUnk_104c == 4) {
        func_020c80ec();
    }
    func_ov015_02108c34(2);
    data_ov015_0210a820->mUnk_0fc8_h[2] = 0xffff;
    data_ov015_0210a820->mUnk_0fc8_h[1] = 0xffff;
    data_ov015_0210a820->mUnk_0fc8_h[0] = 0xffff;
    if (!func_ov015_02108a84()) {
        func_ov015_02108c34(9);
        if (data_ov015_0210a820->mUnk_1078 != 0) {
            data_ov015_0210a820->mUnk_1078(4);
        }
        return FALSE;
    }
    data_ov015_0210a820->mUnk_1054 = 2;
    if (data_ov015_0210a820->mUnk_1078 != 0) {
        data_ov015_0210a820->mUnk_1078(0);
    }
    return TRUE;
}

BOOL func_ov015_02108a84() {
    if (data_ov015_0210a820->mUnk_104c != 2) {
        func_020c80ec();
    }
    u16 a = WM_GetAllowedChannel();
    s32 i;
    if (a == 0x8000) {
        func_ov015_02108c14(3);
        return 0;
    }
    if (a == 0) {
        func_ov015_02108c14(22);
        return 0;
    }
    u16 *b = &data_ov015_0210a820->mUnk_1072;
    s32 c = *b;
    if ((u32) c >= 16) {
        c -= 16;
        for (i = 0; i < 13; i++) {
            c = (c + 1) % 13;
            if (a & 1 << c) {
                break;
            }
        }

        data_ov015_0210a820->mUnk_1072 = c + 16;
        data_ov015_0210a820->mUnk_0fc4 = c + 1;
    } else {
        data_ov015_0210a820->mUnk_0fc4 = c;
    }
    data_ov015_0210a820->mUnk_0fc6 = 220;
    data_ov015_0210a820->mUnk_0fc0 = data_ov015_0210a820->mUnk_0f00;
    if (data_ov015_0210a820->mUnk_1054 == 3) {
        s32 j;
        for (j = 0; j < 6; j++) {
            data_ov015_0210a820->mUnk_0fc8[j] = data_ov015_0210a820->mUnk_106c[j];
        }
    }
    s32 d = func_020d18ac(func_ov015_02108940, &data_ov015_0210a820->mUnk_0fc0);
    if (d != 2) {
        func_ov015_02108c14(d);
        return 0;
    }
    return 1;
}

void func_ov015_02108940(WirelessMessage *param_1) {
    if (param_1->mResultCode != 0) {
        func_ov015_02108c14(param_1->mResultCode);
        func_ov015_02108c34(9);
        if (data_ov015_0210a820->mUnk_1078 != 0) {
            data_ov015_0210a820->mUnk_1078(4);
        }
        return;
    }
    if (data_ov015_0210a820->mUnk_104c != 2) {
        if (!func_ov015_02108920()) {
            func_ov015_02108c34(9);
            if (data_ov015_0210a820->mUnk_1078 != 0) {
                data_ov015_0210a820->mUnk_1078(4);
            }
        }
        return;
    }
    switch (param_1->mReplyState) {
        case 3:
            return;
        case 4:
            break;
        case 5:
            DC_InvalidateRange(data_ov015_0210a820->mUnk_0f00, 0xc0);
            if (param_1->mGameInfoLength < 8 || param_1->mGameInfo.mGgid != 0x179) {
                if (data_ov015_0210a824 != 0) {
                    data_ov015_0210a824("not my parent ggid (%d != %d)\n", param_1->mGameInfo.mGgid, 0x179);
                }
            } else {
                data_ov015_0210a820->mUnk_1068 = param_1->mAid;
                if (data_ov015_0210a820->mUnk_1054 == 2) {
                    s32 i;
                    func_ov015_02108628(&param_1->mGameInfo.mUserGameInfo);
                    for (i = 0; i < 6; i++) {
                        data_ov015_0210a820->mUnk_106c[i] = param_1->mMacAddress[i];
                    }
                    data_ov015_0210a820->mUnk_1072 -= 15;
                    if (data_ov015_0210a820->mUnk_1078 != 0) {
                        data_ov015_0210a820->mUnk_1078(1);
                    }
                }
                if (func_ov015_021084e4(&param_1->mGameInfo.mUserGameInfo)) {
                    data_ov015_0210a820->mUnk_1054 = 4;
                    func_ov015_02108784();
                    return;
                }
            }
            break;
    }
    if (!func_ov015_02108a84()) {
        func_ov015_02108c34(9);
        if (data_ov015_0210a820->mUnk_1078 != 0) {
            data_ov015_0210a820->mUnk_1078(4);
        }
    }
}

BOOL func_ov015_02108920() {
    s32 a = WM_EndScan(func_ov015_02108904);
    if (a != 2) {
        func_ov015_02108c14(a);
        return FALSE;
    }
    return TRUE;
}

void func_ov015_02108904(WirelessMessage *param_1) {
    if (param_1->mResultCode != 0) {
        func_ov015_02108c14(param_1->mResultCode);
    } else {
        func_ov015_02108c34(1);
    }
}

void func_ov015_021088d0(WirelessMessage *param_1) {
    if (param_1->mResultCode != 0) {
        func_ov015_02108c34(10);
    } else {
        func_ov015_02108c34(0);
        if (data_ov015_0210a820->mUnk_1078 != 0) {
            data_ov015_0210a820->mUnk_1078(3);
        }
    }
}

BOOL func_ov015_021088a8() {
    data_ov015_0210a820->mUnk_1050 = 0;
    if (func_ov015_02108840()) {
        return TRUE;
    }
    return FALSE;
}

void func_ov015_02108878(WirelessMessage *param_1) {
    if (param_1->mResultCode == 8) {
        func_ov015_02108c34(9);
        if (data_ov015_0210a820->mUnk_1078 != 0) {
            data_ov015_0210a820->mUnk_1078(4);
        }
        func_020c80ec();
    }
}

BOOL func_ov015_02108840() {
    func_ov015_02108c34(3);
    s32 a = WM_Initialize(data_ov015_0210a820, func_ov015_02108800, 2);
    if (a != 2) {
        func_ov015_02108c14(a);
        func_ov015_02108c34(10);
        return FALSE;
    }
    return TRUE;
}

void func_ov015_02108800(WirelessMessage *param_1) {
    if (param_1->mResultCode != 0) {
        func_ov015_02108c14(param_1->mResultCode);
        func_ov015_02108c34(10);
    } else {
        s32 a = func_020d16ac(func_ov015_02108878);
        if (a != 0) {
            func_ov015_02108c14(a);
            func_ov015_02108c34(10);
        } else {
            func_ov015_02108c34(1);
            func_ov015_02108b84();
        }
    }
}

BOOL func_ov015_021087ac() {
    if (data_ov015_0210a820->mUnk_104c != 1) {
        func_020c80ec();
    }
    func_ov015_02108c34(3);
    if (WM_End(func_ov015_021088d0) != 2) {
        func_ov015_02108c34(9);
        if (data_ov015_0210a820->mUnk_1078 != 0) {
            data_ov015_0210a820->mUnk_1078(4);
        }
        return FALSE;
    }
    return TRUE;
}

void func_ov015_02108784() {
    if (data_ov015_0210a820->mUnk_104c == 1) {
        func_ov015_021087ac();
    } else {
        func_ov015_0210875c();
    }
}

BOOL func_ov015_0210875c() {
    func_ov015_02108c34(3);
    s32 a = WM_Reset(func_ov015_02108720);
    if (a != 2) {
        func_ov015_02108c14(a);
        return FALSE;
    }
    return TRUE;
}

void func_ov015_02108720(WirelessMessage *param_1) {
    if (param_1->mResultCode != 0) {
        func_ov015_02108c34(9);
        func_ov015_02108c14(param_1->mResultCode);
        if (data_ov015_0210a820->mUnk_1078 != 0) {
            data_ov015_0210a820->mUnk_1078(4);
        }
    } else {
        func_ov015_02108c34(1);
        func_ov015_021087ac();
    }
}

BOOL func_ov015_021086a8(u8 *param_1, void (*param_2)(u32), u32 param_3) {
    Unk0210a820 *a = (Unk0210a820 *) ((param_3 + 31) & ~31);
    data_ov015_0210a820 = a;
    a->mUnk_104c = 0;
    data_ov015_0210a820->mUnk_1054 = 1;
    data_ov015_0210a820->mUnk_1074 = param_1;
    data_ov015_0210a820->mUnk_1058 = 0;
    data_ov015_0210a820->mUnk_105a = 0;
    data_ov015_0210a820->mUnk_1078 = param_2;
    data_ov015_0210a820->mUnk_1072 = 16;
    data_ov015_0210a820->mUnk_1048 = 0;
    data_ov015_0210a820->mUnk_1068 = -1;
    return func_ov015_021088a8();
}

void func_ov015_02108628(UserGameInfo *param_1) {
    data_ov015_0210a820->mUnk_1048 = 0;
    data_ov015_0210a820->mUnk_1054 = 3;
    data_ov015_0210a820->mUnk_1056 = param_1->mUnk_00_h;
    data_ov015_0210a820->mUnk_105c = param_1->mUnk_04_w;
    Unk0210a820 *a = data_ov015_0210a820;
    a->mUnk_1058 = (a->mUnk_105c - 1) / 104 + 1;
    data_ov015_0210a820->mUnk_105a = 0;
    data_ov015_0210a820->mUnk_1060 = 0;
    s32 i;
    for (i = 0; i < data_ov015_0210a820->mUnk_1058; i++) {
        data_ov015_0210a820->mUnk_107c[i] = 0;
    }
}

BOOL func_ov015_021084e4(UserGameInfo *param_1) {
    Unk0210a820 *a = data_ov015_0210a820;
    if (a->mUnk_1056 != param_1->mUnk_00_h || a->mUnk_105c != param_1->mUnk_04_w) {
        u32 b = a->mUnk_1060++;
        if (b >= 16) {
            func_ov015_02108628(param_1);
            if (data_ov015_0210a820->mUnk_1078 != 0) {
                data_ov015_0210a820->mUnk_1078(5);
            }
        } else {
            return FALSE;
        }
    }
    u32 c = param_1->mUnk_02_h;
    if (c == 0xffff) {
        MIi_CpuCopy32(param_1->mUnk_08_b, data_ov015_0210a820->mUnk_0fe0, 104);
        data_ov015_0210a820->mUnk_1048 = 1;
    } else {
        data_ov015_0210a820->mUnk_1064 = c;
        a = data_ov015_0210a820;
        if (param_1->mUnk_02_h >= a->mUnk_1058) {
            if (a->mUnk_1078 != 0) {
                a->mUnk_1078(4);
            }
            func_ov015_02108c34(9);
        }
        a = data_ov015_0210a820;
        u8 *q = a->mUnk_107c;
        if (q[param_1->mUnk_02_h] == 0) {
            q[param_1->mUnk_02_h] = 1;
            a = data_ov015_0210a820;
            c = param_1->mUnk_02_h;
            if (c == a->mUnk_1058 - 1) {
                c *= 104;
                MIi_CpuCopy32(param_1->mUnk_08_b, a->mUnk_1074 + c, a->mUnk_105c - c);
            } else {
                MIi_CpuCopy32(param_1->mUnk_08_b, a->mUnk_1074 + c * 104, 104);
            }
            data_ov015_0210a820->mUnk_105a++;
            a = data_ov015_0210a820;
            if (a->mUnk_105a == a->mUnk_1058) {
                if (a->mUnk_1078 != 0) {
                    a->mUnk_1078(2);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

u16 func_ov015_021084b8(u16 *param_1, u32 param_2) {
    u16 a = 0;
    u16 i = 0;
    u32 n = param_2 >> 1;
    for (; i < n; i++) {
        a += param_1[i];
        a = (a << 1) | (a >> 15);
    }
    return a;
}

u16 func_ov015_021084a4() {
    return data_ov015_0210a820->mUnk_105a;
}

u16 func_ov015_02108490() {
    return data_ov015_0210a820->mUnk_1058;
}

u32 func_ov015_0210847c() {
    return data_ov015_0210a820->mUnk_105c;
}

BOOL func_ov015_02108440() {
    u16 a = func_ov015_021084b8((u16 *) data_ov015_0210a820->mUnk_1074, data_ov015_0210a820->mUnk_105c);
    return data_ov015_0210a820->mUnk_1056 == a;
}

s32 func_ov015_0210842c() {
    return data_ov015_0210a820->mUnk_1068;
}

u32 func_ov015_02108424() {
    return 0x1300;
}

u8 *func_ov015_02108400() {
    if (data_ov015_0210a820->mUnk_1048 != 0) {
        return data_ov015_0210a820->mUnk_0fe0;
    }
    return 0;
}
