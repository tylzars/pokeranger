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
void func_020353cc(UnkStruct_020346f0 *a, Vec3 *b) {
    switch (a->mUnk_61a) {
        case 0:
            a->mUnk_628 = 0;
            a->mUnk_65d = 0;
            if ((a->mUnk_4a8 & 0x10) == 0) {
                func_02041724(a, 0);
            }
            func_0203fe78(a);
            func_0203e94c(a);
            a->mUnk_634 = 1;
            a->mUnk_62e = 0x1000;
            a->mUnk_88 = 0;
            s32 d = a->mUnk_3b0;
            a->mUnk_84 = a->mUnk_3a8;
            a->mUnk_86 = d;
            a->mUnk_710 = 2;
            a->mUnk_714 = 0;
            a->mUnk_61c = 90;
            a->mUnk_61a = 1;
            break;
        case 1:
            if (a->mUnk_61c == 0) {
                a->mUnk_88 = 0;
                a->mUnk_61c = 20;
                a->mUnk_61a = 10;
            } else {
                func_020355a4(a);
            }
            break;
        case 10:
            if (a->mUnk_61c == 0) {
                Vec3 v;
                Vec3 *w = a->vfunc_80();
                s32 e;
                s32 f;
                v.x = w->x;
                v.y = w->y;
                v.z = w->z;
                e = a->vfunc_34();
                f = a->vfunc_33();
                if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                    func_02027080(data_020f44bc->mUnk_6f2c->mUnk_19e8, (Unk02003260A *) a, &v, f, e);
                }
                a->mUnk_61a = 20;
            } else {
                a->mUnk_62e -= a->mUnk_62e / 20;
                if (a->mUnk_62e < 0) {
                    a->mUnk_62e = 0;
                }
            }
            break;
        case 20:
            a->mUnk_634 = 0;
            func_02042e3c(a, 1);
            func_020441fc(a);
            func_0203fe8c(a);
            if (func_02040dfc(a) != 0) {
                func_02042184(a);
                if (a->mUnk_626 != 0) {
                    a->mUnk_65d = 1;
                }
            }
            if (a->vfunc_33() == 0) {
                func_0203fd6c(a, 73);
            } else if (func_0203f354(a) == 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
}
#pragma thumb off
