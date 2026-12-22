#include "ov009/code_020fa3a0_ov009.h"
#include "main/code_020346f0.h"
#include "main/code_02001afc.h"
#include "main/code_02001af4.h"
#include "main/code_0201a5c8.h"
#include "main/code_02019218.h"
#include "main/code_0206fd84.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_02098a3c.h"
#include "main/code_0209abc0.h"
#include "main/code_020b6508.h"
#include "main/code_020b1064.h"
#include "registers.h"
#include "main/code_02096af4.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0201cf54.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001418.h"
#include "main/code_0201ce4c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"

inline SaveDialog::~SaveDialog() {}

inline s32 Error::func_v2() {
    mUnk_04++;
    if (mUnk_04 > 180) {
        return 1;
    }
    return 0;
}

inline s32 RengerNet::func_v2() {
    if ((mUnk_08.mUnk_00->mUnk_00->mUnk_4d & 2) > 0) {
        return 1;
    }
    return 0;
}

inline Error::~Error() {}

inline SaveDialog2::~SaveDialog2() {}

inline SaveDialog1::~SaveDialog1() {}

inline SaveDialog0::~SaveDialog0() {}

inline RengerNet::~RengerNet() {}

inline ModeSaveCompleteInit::~ModeSaveCompleteInit() {}

ModeSaveCompleteInit::ModeSaveCompleteInit() {
    func_0201ef40(&(ModeBank &) *this);
    func_0201f114(OFFSET_PTR(ModeBank, this, 8), 1);
    func_0201f0f4(OFFSET_PTR(ModeBank, this, 8), 2);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    func_020b6674(data_020f5008, 39, 1, 0, 1);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
    reg_G2_BG1CNT = reg_G2_BG1CNT & ~3;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
}

ModeSaveComplete::ModeSaveComplete() : mUnk_34(0), mUnk_38(0) {
    void *d;
    Unk020f18ac *e;
    func_02098fac(&mUnk_78);
    mUnk_e4 = 0;
    mUnk_3c = ::operator new(0x56e0);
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

ModeSaveComplete::~ModeSaveComplete() {
    func_020b1074(1, 0);
    ::operator delete(mUnk_3c);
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

s32 SaveDialog::func_v2() {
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

s32 Saving::func_v2() {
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

SaveDialog::SaveDialog(s32 a) : mUnk_04(0), mUnk_08(a) {}

inline s32 State::func_v2() {
    return 1;
}

static inline void func_ov009_020fa558_inline(Unk020fa3a0 *t, s32 a) {
    t->mUnk_00 = 0;
    {
        Unk020fa3a0D h(func_0209ac38(1, a, 0, 0, 0, 0));
        t->func_reset(h.func_release());
    }
    func_02099b40(t->mUnk_00, 1);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1300;
    t->mUnk_00->mUnk_4d = t->mUnk_00->mUnk_4d & ~8;
}

inline Saving::Saving(void *a) : mUnk_04(0), mUnk_05(0), mUnk_08(0) {
    Unk020fa3a0 *t = &mUnk_0c;
    func_ov009_020fa558_inline(t, 0x012e0003);
    mUnk_10 = a;
    data_020f18c8->vfunc_84(0x0031104f, 0);
}

inline Error::Error(s32 a) : mUnk_04(0) {
    Unk020fa3a0 *t = &mUnk_08;
    func_ov009_020fa558_inline(t, a);
}

inline RengerNet::RengerNet() : mUnk_04(0), mUnk_08(0x012e008c) {}

inline SaveDialog2::SaveDialog2(s32 a) : SaveDialog(a) {}

inline SaveDialog1::SaveDialog1(s32 a) : SaveDialog(a) {}

inline SaveDialog0::SaveDialog0(s32 a) : SaveDialog(a) {}

FactoryBase *ModeSaveComplete::func_v118() {
    func_02098b48(data_020f4754);
    if (mUnk_e4B == 0) {
        if (func_02015338(data_020f18ac) == 0) {
            mUnk_e4B = new RengerNet();
            func_0201544c(data_020f18ac, 0x103a);
            func_02015320(data_020f18ac, 1);
            Unk020f18ac *s = data_020f18ac;
            u8 *d = (u8 *) mUnk_3c;
            *(Unk020fb044B *) d = *(Unk020fb044B *) s;
            *(Unk020fb044C *) (d + 0x260c) = *(Unk020fb044C *) s->pad_260c;
        } else if (func_ov009_020facec() != 0) {
            mUnk_e4B = new SaveDialog0(0x012e001d);
        } else {
            mUnk_e4B = new Saving(mUnk_3c);
        }
    }
    if (mUnk_e4B->func_v2() != 0) {
        if (dynamic_cast<RengerNet *>(mUnk_e4B) != 0) {
            delete mUnk_e4B;
            if (func_ov009_020facec() != 0) {
                mUnk_e4B = new SaveDialog0(0x012e001d);
            } else {
                mUnk_e4B = new Saving(mUnk_3c);
            }
        } else if (dynamic_cast<SaveDialog0 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<SaveDialog0 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new SaveDialog1(0x012e008e);
            } else {
                mUnk_e4B = new SaveDialog2(0x012e008f);
            }
        } else if (dynamic_cast<SaveDialog1 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<SaveDialog1 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new Saving(mUnk_3c);
            } else {
                mUnk_e4B = new SaveDialog2(0x012e008f);
            }
        } else if (dynamic_cast<SaveDialog2 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<SaveDialog2 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                return data_020f18fc;
            }
            mUnk_e4B = new SaveDialog0(0x012e001d);
        } else if (dynamic_cast<Saving *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<Saving *>(mUnk_e4B)->mUnk_04;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new Error(0x012e0069);
            } else {
                return data_020f18fc;
            }
        } else if (dynamic_cast<Error *>(mUnk_e4B) != 0) {
            delete mUnk_e4B;
            return data_020f18fc;
        }
    }
    return 0;
}

void ModeSaveComplete::func_v119() {
    reg_G3_POLYGON_ATTR = 0x1f00c0;
    reg_G3_COLOR = 0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_VTX_16 = 0xf000f000;
    reg_G3_VTX_16 = 0;
    reg_G3_VTX_XY = 0xf0001000;
    reg_G3_VTX_XY = 0x10001000;
    reg_G3_VTX_XY = 0x1000f000;
    reg_G3_END_VTXS = 0;
}

inline Saving::~Saving() {
    data_020f18c8->vfunc_85(0);
}
