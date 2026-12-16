#include "main/code_0203a54c.h"
#include "main/code_02041714.h"

void func_0203a54c(UnkStruct_020346f0 *a) {
    switch (func_02041714(a)) {
        case 8:
            func_02041724(a, 3);
            break;
        case 3:
            if (a->mUnk_4a4 == 36 && a->mUnk_4dc != 0) {
                func_02041724(a, 8);
            }
            break;
        default:
            if (a->mUnk_4dc != 0) {
                func_02041724(a, 8);
            } else {
                func_02041724(a, 3);
            }
            break;
    }
}
