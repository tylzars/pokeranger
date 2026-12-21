#include "ov009/code_020fa558.h"
#include "main/code_02098ad4.h"
#include "main/code_020147d4.h"
#include "main/code_0209abc0.h"
#include "main/code_02099b40.h"
#include "main/code_020346f0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "registers.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02098a8c.h"
#include "main/code_02088c34.h"
#include "ov009/code_020fa3a0_ov009.h"
#include "ov009/code_020fabfc.h"
#include "main/code_02001afc.h"
#include "main/code_02097160.h"

#pragma thumb on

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

inline SaveDialog0::SaveDialog0(s32 a) : SaveDialog(a) {}

inline SaveDialog2::SaveDialog2(s32 a) : SaveDialog(a) {}

inline UnkStruct_020fb8c4::UnkStruct_020fb8c4(s32 a) : SaveDialog(a) {}

UnkStruct_0201e8d0B *ModeSaveComplete::func_v118() {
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
            mUnk_e4B = new UnkStruct_020fb8c4(0x012e001d);
        } else {
            mUnk_e4B = new Saving(mUnk_3c);
        }
    }
    if (mUnk_e4B->func_v2() != 0) {
        if (dynamic_cast<RengerNet *>(mUnk_e4B) != 0) {
            delete mUnk_e4B;
            if (func_ov009_020facec() != 0) {
                mUnk_e4B = new UnkStruct_020fb8c4(0x012e001d);
            } else {
                mUnk_e4B = new Saving(mUnk_3c);
            }
        } else if (dynamic_cast<UnkStruct_020fb8c4 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<UnkStruct_020fb8c4 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new SaveDialog2(0x012e008e);
            } else {
                mUnk_e4B = new SaveDialog0(0x012e008f);
            }
        } else if (dynamic_cast<SaveDialog2 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<SaveDialog2 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new Saving(mUnk_3c);
            } else {
                mUnk_e4B = new SaveDialog0(0x012e008f);
            }
        } else if (dynamic_cast<SaveDialog0 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<SaveDialog0 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                return data_020f18fc;
            }
            mUnk_e4B = new UnkStruct_020fb8c4(0x012e001d);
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
