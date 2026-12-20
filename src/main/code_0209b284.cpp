#include "main/code_0209b284.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209b108.h"
#include "main/code_0209b118.h"
#include "main/code_02003260.h"
#include "code_020c80ec.h"
#include "main/code_02007818.h"

#pragma thumb on

Unk0209b244B *func_0209b2a4(Unk0209b1a4 *a, s32 b, Unk02003260A *c, u32 d) {
    Unk0209b244B *p = (Unk0209b244B *) func_0209b0fc(a, &a->mUnk_0c);
    if (p != 0) {
        func_02007830(&p->mUnk_154, c);
        p->mUnk_0c = d;
        func_0209b244(a, p, b);
        func_0209b108(a, a, (Unk0209b118 *) p);
    } else {
        func_020c80ec();
    }
    return p;
}

void func_0209b284(Unk0209b1a4 *a, Unk0209b118 *b) {
    func_0209b118(a, a, b);
    func_0209b108(a, &a->mUnk_0c, b);
}
