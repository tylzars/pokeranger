#include "ov009/code_020fabfc.h"
#include "main/code_020346f0.h"
#include "main/code_02001afc.h"
#include "main/code_02001af4.h"
#include "main/code_0201a5c8.h"
#include "main/code_02019218.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208eb20.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_02099b40.h"
#include "main/code_0209abc0.h"
#include "main/code_020b6714.h"
#include "main/code_020b1064.h"
#include "main/code_02098ad4.h"
#include "registers.h"
#include "main/code_02097160.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0201cf54.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001418.h"
#include "main/code_0201ce4c.h"

inline UnkStruct_020fb628::~UnkStruct_020fb628() {}

s32 UnkStruct_020fb83c::func_v2() {
    mUnk_04++;
    if (mUnk_04 > 180) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020fb8f4::func_v2() {
    if ((mUnk_08.mUnk_00->mUnk_00->mUnk_4d & 2) > 0) {
        return 1;
    }
    return 0;
}

UnkStruct_020fb83c::~UnkStruct_020fb83c() {}

UnkStruct_020fb864::~UnkStruct_020fb864() {}

UnkStruct_020fb894::~UnkStruct_020fb894() {}

UnkStruct_020fb8c4::~UnkStruct_020fb8c4() {}

UnkStruct_020fb8f4::~UnkStruct_020fb8f4() {}

// non-matching: order: the call at +0x8 reaches the base destructor of UnkStruct_0201f360 vs a call to func_020b20cc
inline UnkStruct_020fb130::~UnkStruct_020fb130() {}

UnkStruct_020fb130::UnkStruct_020fb130() {
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f114(OFFSET_PTR(Unk0201f034, this, 8), 1);
    func_0201f0f4(OFFSET_PTR(Unk0201f034, this, 8), 2);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    func_020b6674(data_020f5008, 39, 1, 0, 1);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
    reg_G2_BG1CNT = reg_G2_BG1CNT & ~3;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
}

UnkStruct_020faf60::UnkStruct_020faf60() : mUnk_34(0), mUnk_38(0) {
    void *d;
    Unk020f18ac *e;
    func_02098fac(&mUnk_78);
    mUnk_e4 = 0;
    mUnk_3c = func_020b2118(0x56e0);
    d = mUnk_3c;
    e = data_020f18ac;
    *(Unk020fb044B *) d = *(Unk020fb044B *) e;
    *(Unk020fb044C *) OFFSET_PTR(void, d, 0x260c) = *(Unk020fb044C *) OFFSET_PTR(void, e, 0x260c);
    DC_FlushRange(&mUnk_3c, 0x56e0);
    func_020202dc(this, 1);
    func_02020294(this, 1);
    func_0201ce14(data_020f18bc, 0x4000, 0x8000, 0xc000, 0x10000, 0, 0, 0, 0);
    func_0201cff4(data_020f18c0);
}

UnkStruct_020faf60::~UnkStruct_020faf60() {
    func_020b1074(1, 0);
    func_020b20cc(mUnk_3c);
    func_02098f18(&mUnk_78);
}

s32 UnkStruct_020fae84::func_ov009_020fae84() {
    u32 c;
    u8 r;
    func_0208ea0c(&mUnk_04);
    c = func_02001af4(&data_020f1878->mUnk_1c);
    if (func_0208e8bc(&mUnk_04) != 0 && (c & 0x4003) != 0) {
        r = func_0208ea70(&mUnk_04, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        if ((r == 14 && (c & 0x4000) != 0) || (c & 1) != 0) {
            mUnk_00 = 1;
            mUnk_74.func_v2(36);
            func_0208e938(&mUnk_04, 14, 6, 6, 2, 10, 5);
        } else if ((r == 15 && (c & 0x4000) != 0) || (c & 2) != 0) {
            mUnk_00 = 0;
            mUnk_74.func_v2(37);
            func_0208e938(&mUnk_04, 15, 6, 6, 2, 10, 5);
        }
    }
    if (func_0208e8e8(&mUnk_04) == 0) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020fb628::func_v2() {
    s32 r = mUnk_0c.func_ov009_020fae84();
    if (mUnk_04 == 60) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
    }
    if (mUnk_04 == 0) {
        if (r != 0) {
            mUnk_04++;
            if (mUnk_08.mUnk_00 != 0) {
                delete mUnk_08.mUnk_00;
                mUnk_08.mUnk_00 = 0;
            }
        }
    } else {
        mUnk_04++;
        if (mUnk_04 > 10) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 UnkStruct_020fb614::func_v2() {
    if (mUnk_08 == 30) {
        DC_FlushRange(mUnk_10, 0x260c);
        if (func_02001dd8(data_020f187c, mUnk_10, 0x260c, 0, 0) == 0) {
            s32 r;
            DC_FlushRange(OFFSET_PTR(void, mUnk_10, 0x260c), 0x30d4);
            r = func_02001dd8(data_020f187c, OFFSET_PTR(void, mUnk_10, 0x260c), 0x30d4, 1, 0);
            if (r != 0 && r != 6) {
                mUnk_04 = 1;
            }
        } else {
            mUnk_04 = 1;
        }
    } else if (mUnk_08 > 30) {
        if (mUnk_04 == 0) {
            if (mUnk_05 == 0) {
                u32 r = func_02001d0c(data_020f187c);
                if (r != 6) {
                    if (r != 0) {
                        mUnk_04 = 1;
                        return 1;
                    }
                    mUnk_05 = 1;
                }
            }
        } else {
            return 1;
        }
        if (mUnk_08 == 0x15e) {
            data_020f18c8->vfunc_85(0);
        }
    }
    mUnk_08++;
    if (mUnk_08 > 0x294) {
        return 1;
    }
    return 0;
}

s32 func_ov009_020facec() {
    if (data_020f18ac->mUnk_7440 == 0) {
        return 0;
    }
    if (func_0201a62c(data_020f18b0, 0x11000013) <= 1) {
        return 1;
    }
    return 0;
}

// non-matching: size, frame: of 12 bytes and push {r4, r5, r6, r7, lr} vs frame of 24 bytes and push {r4, r5, r6,
// lr}; result of the call at +0x2e in r7 vs stored to sp+8 and sp+12 and sp+16; 0xd4 bytes vs 0xd8
UnkStruct_020fb628::UnkStruct_020fb628(s32 a) : mUnk_04(0), mUnk_08(a) {
    func_0208ee58(&mUnk_0c.mUnk_04, 15, 128, 96, 30, 0);
}

s32 UnkStruct_020fb920::func_v2() {
    return 1;
}
