#include "main/code_0208f8c8.h"
#include "main/code_02029ee4.h"
#include "main/code_02074ad4.h"
#include "main/code_02020470.h"
#include "main/unk_types.h"

#pragma thumb on

void Unk0208f8c8A::vfunc_00() {
    UnkStruct_0208fffc *p = mUnk_4c;
    signed char a = p->mUnk_60[1];
    signed char b = p->mUnk_60[0];
    s32 c = func_02029ef4(p);
    s32 d = func_02029eec(p);
    func_02029f10(this, mUnk_50 + (c - b), mUnk_52 + (d - a));
}

Unk0208f8c8A::~Unk0208f8c8A() {}
