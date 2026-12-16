#include "main/code_0203a4dc.h"
#include "main/code_02041714.h"
#include "main/code_020415d8.h"
#include "main/code_020375f0.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eca8.h"

void func_0203a4dc(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 11) {
        if (func_02041714(a) == 3 && a->mUnk_6da == a->mUnk_4b8->mUnk_28->mUnk_02) {
            if (func_0206efd8(&a->mUnk_564) == 0 || func_0206eca8(&a->mUnk_564) == 0) {
                func_020375f0(a, &a->mUnk_564, func_020415d8(a), 0, 0);
            }
        }
        a->mUnk_6da++;
    }
}
