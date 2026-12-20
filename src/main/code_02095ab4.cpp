#include "main/code_02095ab4.h"
#include "main/code_02095958.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0205a898.h"

#pragma thumb on

void func_02095ab4(void *a) {}

u8 *func_02095ab8(u8 *a) {
    data_020f4738 = 0;
    func_020daa10(a, 128, 16, func_02095ab4);
    return a;
}

u8 *func_02095ad8(u8 *a) {
    func_020dab14(a, 128, 16, func_02095b04, func_02095ab4);
    data_020f4738 = (Unk020f4738 *) a;
    return a;
}

void func_02095b04(void *a) {
    Unk02095958A *p = (Unk02095958A *) a;
    p->mUnk_00 = 0;
    p->mUnk_02 = -1;
    p->mUnk_04 = 0;
    p->mUnk_08 = 0;
    p->mUnk_0c = -1;
}
