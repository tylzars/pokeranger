#include "ov015/code_021096e8.h"
#include "ov015/code_02108400.h"
#include "ov015/code_02109f88.h"
#include "ov015/code_021099b8.h"
#include "ov015/code_0210a1c0.h"
#include "ov015/code_0210a1e0.h"
#include "ov015/code_0210a4a8.h"
#include "ov015/code_0210a4ec.h"
#include "ov015/code_0210a514.h"
#include "ov015/code_0210a524.h"
#include "ov015/code_0210a5f0.h"
#include "ov015/code_0210a60c.h"
#include "ov015/code_0210a628.h"
#include "ov015/code_0210a638.h"
#include "ov015/code_0210a660.h"
#include "code_020c6fb0.h"
#include "code_020c80ec.h"
#include "callees_020ca000.h"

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

// non-matching: size: ldrb [r5, #25] once before cmp #1 and cmp #3 vs a second ldrb [r5, #25] before cmp #3; 2 bytes
// smaller
void func_ov015_0210981c(WirelessMessage *param_1) {
    Unk0210a4ec *a = func_ov015_0210a4ec();
    if (a->mUnk_1c == 0xfd) {
        func_ov015_021098c4(param_1);
        return;
    }
    if (a->mUnk_19 == 1 || a->mUnk_19 == 3) {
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
