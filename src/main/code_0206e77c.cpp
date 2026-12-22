#include "main/code_0206e77c.h"
#include "main/code_02067a20.h"
#include "main/code_02066ea4.h"
#include "main/code_02067d10.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e838.h"
#include "main/code_0206f614.h"
#include "main/code_0206f9cc.h"

#pragma thumb off

void func_0206e77c(Unk0206e77c *a) {
    if (a->mUnk_00 > 0x18c) {
        if (a->mUnk_04 != 0) {
            func_0206f614(a->mUnk_04, 0);
            a->mUnk_04 = 0;
        }
    } else if (func_0206e848(a->mUnk_00) != 0) {
        PolygonEffect *b = func_02066ea4((PolygonEffect *) data_020f46b0, a->mUnk_10);
        if (b != 0) {
            func_02067d10((Unk02068fa4 *) b);
            if (a->mUnk_48 != 0) {
                func_0206f9cc(data_020f4720, a->mUnk_48, 0);
            }
        }
    }
    a->mUnk_00 = 0;
}
