#include "ov015/code_021099b8.h"
#include "ov015/code_02108400.h"
#include "ov015/code_02109f88.h"
#include "ov015/code_0210a354.h"
#include "ov015/code_0210a494.h"
#include "ov015/code_0210a4a8.h"
#include "ov015/code_0210a4cc.h"
#include "ov015/code_0210a514.h"
#include "ov015/code_0210a524.h"
#include "ov015/code_0210a5f0.h"
#include "ov015/code_0210a60c.h"
#include "ov015/code_0210a64c.h"
#include "ov015/code_0210a660.h"
#include "code_020c6fb0.h"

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

// non-matching: size, frame: ldr r3, [sp, #8] before the loop vs ldrh r1, [r1, #2] in the loop; r6/r7 vs r1/r2 for loop
// counter and constant; 2 bytes smaller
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

// non-matching: size, frame: sub sp #28 vs #20; str at +0xc, +0x10, +0x14 vs +0x8, +0xc; ldrsh vs ldrh; r4/r5/r7 vs
// r5/r4/r7; 2 bytes larger
BOOL func_ov015_02109cf4(WirelessMessage *param_1, Unk0210a574 *param_2) {
    Unk0210a51c *a = func_ov015_0210a51c();
    Unk0210a19c b = func_ov015_0210a19c(&param_2->mUnk_04);
    Unk0210a19c c = b;
    Unk0210a188 d = func_ov015_0210a188(&param_2->mUnk_04);
    Unk0210a188 e = d;
    for (s32 i = 0; i < 8; i++) {
        Unk0210a51cB *f = &a->mUnk_00[i];
        Unk0210a51cD *g = &f->mUnk_34;
        if (f->mUnk_00 == c.mUnk_00 && g->mUnk_00 == e.mUnk_00) {
            return TRUE;
        }
        if (f->mUnk_00 == 0) {
            f->mUnk_00 = c.mUnk_00;
            f->mUnk_04 = param_2->mUnk_58;
            f->mUnk_1c = param_2->mUnk_70;
            f->mUnk_34.mUnk_00 = e.mUnk_00;
            f->mUnk_34.mUnk_02 = param_1->mAid;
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

// non-matching: size: cmp r0, #0 missing after the last bl vs present; 2 bytes smaller
void func_ov015_02109a04(WirelessMessage *param_1) {
    if (param_1->mResultCode == 0) {
        u16 a = param_1->mUnk_0a;
        for (s32 i = 1; i < 16; i++) {
            if (a & (1 << i)) {
                func_ov015_0210a134(i);
            }
        }
        func_ov015_0210a160();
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
