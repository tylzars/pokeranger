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

inline Unk020fa3a0::Unk020fa3a0(s32 a) {
    mUnk_00 = 0;
    {
        Unk020fa3a0D t(func_0209ac38(1, a, 0, 0, 0, 0));
        func_reset(t.func_release());
    }
    func_02099b40(mUnk_00, 1);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1300;
    mUnk_00->mUnk_4d = mUnk_00->mUnk_4d & ~8;
}

inline UnkStruct_020fb614::UnkStruct_020fb614(void *a) : mUnk_04(0), mUnk_05(0), mUnk_08(0), mUnk_0c(0x012e0003) {
    mUnk_10 = a;
    data_020f18c8->vfunc_84(0x0031104f, 0);
}

inline UnkStruct_020fb83c::UnkStruct_020fb83c(s32 a) : mUnk_04(0), mUnk_08(a) {}

inline UnkStruct_020fb8f4::UnkStruct_020fb8f4() : mUnk_04(0), mUnk_08(0x012e008c) {}

inline UnkStruct_020fb864::UnkStruct_020fb864(s32 a) : UnkStruct_020fb628(a) {}

inline UnkStruct_020fb894::UnkStruct_020fb894(s32 a) : UnkStruct_020fb628(a) {}

inline UnkStruct_020fb8c4::UnkStruct_020fb8c4(s32 a) : UnkStruct_020fb628(a) {}

// non-matching: size, frame: sub sp #44 vs #84; the str at +0x5e: sp+20 vs sp+36; the str at +0x64: sp+24 vs sp+56; the
// str at +0x160: sp+28 vs sp+20; 0x684 vs 0x6a4; 276 words differ (first +0x2)
UnkStruct_0201e8d0B *UnkStruct_020faf60::func_v118() {
    func_02098b48(data_020f4754);
    if (mUnk_e4B == 0) {
        if (func_02015338(data_020f18ac) == 0) {
            mUnk_e4B = new UnkStruct_020fb8f4();
            func_0201544c(data_020f18ac, 0x103a);
            func_02015320(data_020f18ac, 1);
            Unk020f18ac *s = data_020f18ac;
            u8 *d = (u8 *) mUnk_3c;
            *(Unk020fb044B *) d = *(Unk020fb044B *) s;
            *(Unk020fb044C *) (d + 0x260c) = *(Unk020fb044C *) s->pad_260c;
        } else if (func_ov009_020facec() != 0) {
            mUnk_e4B = new UnkStruct_020fb8c4(0x012e001d);
        } else {
            mUnk_e4B = new UnkStruct_020fb614(mUnk_3c);
        }
    }
    if (mUnk_e4B->func_v2() != 0) {
        if (dynamic_cast<UnkStruct_020fb8f4 *>(mUnk_e4B) != 0) {
            delete mUnk_e4B;
            if (func_ov009_020facec() != 0) {
                mUnk_e4B = new UnkStruct_020fb8c4(0x012e001d);
            } else {
                mUnk_e4B = new UnkStruct_020fb614(mUnk_3c);
            }
        } else if (dynamic_cast<UnkStruct_020fb8c4 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<UnkStruct_020fb8c4 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new UnkStruct_020fb894(0x012e008e);
            } else {
                mUnk_e4B = new UnkStruct_020fb864(0x012e008f);
            }
        } else if (dynamic_cast<UnkStruct_020fb894 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<UnkStruct_020fb894 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new UnkStruct_020fb614(mUnk_3c);
            } else {
                mUnk_e4B = new UnkStruct_020fb864(0x012e008f);
            }
        } else if (dynamic_cast<UnkStruct_020fb864 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<UnkStruct_020fb864 *>(mUnk_e4B)->mUnk_0c.mUnk_00;
            delete mUnk_e4B;
            if (b != 0) {
                return data_020f18fc;
            }
            mUnk_e4B = new UnkStruct_020fb8c4(0x012e001d);
        } else if (dynamic_cast<UnkStruct_020fb614 *>(mUnk_e4B) != 0) {
            u8 b = dynamic_cast<UnkStruct_020fb614 *>(mUnk_e4B)->mUnk_04;
            delete mUnk_e4B;
            if (b != 0) {
                mUnk_e4B = new UnkStruct_020fb83c(0x012e0069);
            } else {
                return data_020f18fc;
            }
        } else if (dynamic_cast<UnkStruct_020fb83c *>(mUnk_e4B) != 0) {
            delete mUnk_e4B;
            return data_020f18fc;
        }
    }
    return 0;
}
