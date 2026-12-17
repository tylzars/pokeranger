#include "main/code_02063260.h"
#include "main/code_02029ee4.h"

void func_02063260(Unk02063384 *a) {
    u32 i;
    if (a->mUnk_058 == 0) {
        return;
    }
    func_02029f10(a->mUnk_058, -10, -17);
    func_02029f10(a->mUnk_05c, -16, -15);
    func_02029f10(a->mUnk_070, -16, -16);
    if (func_0202a140(a->mUnk_060[0]) != 1) {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], i * 10 - 21, -19);
        }
    } else {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_060[i], i * 36 - 52, -19);
        }
    }
    if (func_0202a140(a->mUnk_068[0]) != 11) {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], i * 6 - 16, -5);
        }
    } else {
        for (i = 0; i < 2; i++) {
            func_02029f10(a->mUnk_068[i], i * 40 - 52, -5);
        }
    }
    for (i = 0; i < 15; i++) {
        func_02029f10(a->mUnk_074[i], i * 12 + 14, -26);
        func_02029f10(a->mUnk_0b0[i], i * 12 + 14, -26);
    }
    for (i = 0; i < 5; i++) {
        func_02029f10(a->mUnk_0ec[i], i * 36 + 21, -8);
    }
}
