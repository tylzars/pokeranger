#include "main/code_0208fc40.h"
#include "main/code_0208fcd0.h"
#include "main/code_02074ad4.h"
#include "main/code_02029ee4.h"

#pragma thumb on

TouchObj::TouchObj(u8 a, s32 b, s32 c, s32 d, s32 e, u32 g) : Obj(g) {
    mUnk_5c = 0;
    mUnk_5e = 0;
    mUnk_60 = 0;
    mUnk_61 = 0;
    mUnk_62 = 0;
    mUnk_63 = 0;
    mUnk_64 = 0;
    mUnk_65 = 0;
    mUnk_66 = 0;
    mUnk_67 = 0;
    mUnk_68 = 0;
    mUnk_69 = 0;
    mUnk_6a = 0;
    func_0208fdb4(this, a, b, c, d, e);
}

TouchObj::TouchObj(TouchObj &a) : Obj(a) {
    mUnk_4c = a.mUnk_4c;
    mUnk_50 = a.mUnk_50;
    mUnk_54 = a.mUnk_54;
    mUnk_58 = a.mUnk_58;
    mUnk_5c = a.mUnk_5c;
    mUnk_5e = a.mUnk_5e;
    mUnk_60 = a.mUnk_60;
    mUnk_61 = a.mUnk_61;
    mUnk_62 = a.mUnk_62;
    mUnk_63 = a.mUnk_63;
    mUnk_64 = a.mUnk_64;
    mUnk_65 = a.mUnk_65;
    mUnk_66 = a.mUnk_66;
    mUnk_67 = a.mUnk_67;
    mUnk_68 = a.mUnk_68;
    mUnk_69 = a.mUnk_69;
    mUnk_6a = a.mUnk_6a;
}

void TouchObj::vfunc_08() {
    if (mUnk_64 != 0) {
        if (mUnk_6a == 0 || mUnk_64 > mUnk_65) {
            mUnk_64--;
        }
        if (mUnk_62 != 0 || mUnk_63 != 0) {
            s32 v = mUnk_64;
            if (v == 0) {
                mUnk_60 = 0;
                mUnk_61 = 0;
            } else {
                s32 x = 0;
                s32 y = 0;
                if (v >= mUnk_65) {
                    x = mUnk_62;
                    y = mUnk_63;
                }
                if (mUnk_60 < x) {
                    mUnk_60 = mUnk_60 + 1;
                } else if (mUnk_60 > x) {
                    mUnk_60 = mUnk_60 - 1;
                }
                if (mUnk_61 < y) {
                    mUnk_61 = mUnk_61 + 1;
                } else if (mUnk_61 > y) {
                    mUnk_61 = mUnk_61 - 1;
                }
            }
            func_02029f10(this, mUnk_5c + mUnk_60, mUnk_5e + mUnk_61);
        }
    }
    if (mUnk_66 != 0) {
        mUnk_66 = mUnk_66 - 1;
        if (mUnk_66 == 0) {
            mUnk_2d = mUnk_67;
        }
    }
}
