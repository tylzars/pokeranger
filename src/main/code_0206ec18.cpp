#include "main/code_0206ec18.h"
#include "main/code_0206eefc.h"
#include "main/code_0206b8cc.h"

#pragma thumb off

void func_0206ec18(Unk0206a318C *a, Vec3 *b) {
    func_0206eefc(a, b);
    if (a->mUnk_00 != 0) {
        SetEffectPosBySerial(a->mUnk_00->mUnk_58, a, b);
    }
}
