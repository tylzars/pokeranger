#include "main/code_0206eb08.h"
#include "main/code_0206a318.h"
#include "main/code_0206b748.h"

#pragma thumb off

void func_0206eb08(Unk0206a318C *a, s32 b) {
    func_0206ee10(a, b);
    if (a->mUnk_00 != 0) {
        SetEffectUniformScaleBySerial(a->mUnk_00->mUnk_58, a, b);
    }
}
