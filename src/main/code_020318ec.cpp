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

void UnkStruct_020346f0::func_020318ec(Vec3 *b) {
    Vec3 c;
    Vec3 d;
    s32 e;
    c.z = 0;
    c.y = 0;
    c.x = 0;
    switch (mUnk_61a) {
        case 0:
            d = *func_02044934();
            func_020b144c(&c, &d);
            c.x = (c.x + vfunc_76()->x) / 2;
            c.z = (c.z + vfunc_76()->z) / 2;
            mUnk_688 = c.x;
            mUnk_68c = c.y;
            mUnk_690 = c.z;
            mUnk_61a = 1;
            break;
        case 1:
            e = func_020414fc();
            func_02041424(e);
            e = func_02044728(mUnk_6bc, e, 0x3243);
            if (e < 0) {
                e = -e;
            }
            if (e < 0x47) {
                func_0203a5d0();
                mUnk_61a = 2;
            }
            break;
        case 2:
            if (func_0203a618(b, func_02041324()) != 0) {
                func_0203fd6c(2);
            }
            break;
    }
}
