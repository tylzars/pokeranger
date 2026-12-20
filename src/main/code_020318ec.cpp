#include "main/code_020318ec.h"
#include "main/code_0203a618.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203041c.h"
#include "main/code_020414fc.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_020b132c.h"
#include "main/code_020413f0.h"

#pragma thumb on

void func_020318ec(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 c;
    Vec3 d;
    s32 e;
    c.z = 0;
    c.y = 0;
    c.x = 0;
    switch (a->mUnk_61a) {
        case 0:
            d = *func_02044934();
            func_020b144c(&c, &d);
            c.x = (c.x + a->vfunc_76()->x) / 2;
            c.z = (c.z + a->vfunc_76()->z) / 2;
            a->mUnk_688 = c.x;
            a->mUnk_68c = c.y;
            a->mUnk_690 = c.z;
            a->mUnk_61a = 1;
            break;
        case 1:
            e = func_020414fc(a);
            func_02041424(a, e);
            e = func_02044728(a->mUnk_6bc, e, 0x3243);
            if (e < 0) {
                e = -e;
            }
            if (e < 0x47) {
                func_0203a5d0(a);
                a->mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(a, b, func_02041324(a)) != 0) {
                func_0203fd6c(a, 2);
            }
            break;
    }
}
