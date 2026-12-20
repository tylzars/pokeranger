#include "ov015/code_02109f88.h"
#include "ov015/code_02108400.h"
#include "ov015/code_0210a354.h"
#include "ov015/code_0210a514.h"
#include "ov015/code_0210a524.h"
#include "ov015/code_0210a5c4.h"
#include "ov015/code_0210a60c.h"
#include "ov015/code_0210a638.h"
#include "ov015/code_0210a660.h"
#include "code_020d1218.h"
#include "wireless_link_control.h"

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
