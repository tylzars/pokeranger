#include "main/code_020353cc.h"
#include "main/code_0203fe78.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02041724.h"
#include "main/code_02042d84.h"
#include "main/code_020441fc.h"
#include "main/code_02027080.h"
#include "main/code_02035760.h"
#include "main/code_02003260.h"
#include "main/code_02040000.h"
#include "main/code_0203f000.h"
#include "main/code_02042000.h"

#pragma thumb on
void UnkStruct_020346f0::func_020353cc(Vec3 *b) {
    switch (mUnk_61a) {
        case 0:
            mUnk_628 = 0;
            mUnk_65d = 0;
            if ((mUnk_4a8 & 0x10) == 0) {
                func_02041724(0);
            }
            func_0203fe78();
            func_0203e94c();
            mUnk_634 = 1;
            mUnk_62e = 0x1000;
            mUnk_88 = 0;
            s32 d = mUnk_3b0;
            mUnk_84 = mUnk_3a8;
            mUnk_86 = d;
            mUnk_710 = 2;
            mUnk_714 = 0;
            mUnk_61c = 90;
            mUnk_61a = 1;
            break;
        case 1:
            if (mUnk_61c == 0) {
                mUnk_88 = 0;
                mUnk_61c = 20;
                mUnk_61a = 10;
            } else {
                func_020355a4();
            }
            break;
        case 10:
            if (mUnk_61c == 0) {
                Vec3 v;
                Vec3 *w = vfunc_80();
                s32 e;
                s32 f;
                v.x = w->x;
                v.y = w->y;
                v.z = w->z;
                e = vfunc_34();
                f = vfunc_33();
                if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                    func_02027080(data_020f44bc->mUnk_6f2c->mUnk_19e8, (Unk02003260A *) this, &v, f, e);
                }
                mUnk_61a = 20;
            } else {
                mUnk_62e -= mUnk_62e / 20;
                if (mUnk_62e < 0) {
                    mUnk_62e = 0;
                }
            }
            break;
        case 20:
            mUnk_634 = 0;
            func_02042e3c(1);
            func_020441fc();
            func_0203fe8c();
            if (func_02040dfc() != 0) {
                func_02042184();
                if (mUnk_626 != 0) {
                    mUnk_65d = 1;
                }
            }
            if (vfunc_33() == 0) {
                func_0203fd6c(73);
            } else if (func_0203f354() == 0) {
                func_0203fd6c(2);
            }
            break;
    }
}
#pragma thumb off
