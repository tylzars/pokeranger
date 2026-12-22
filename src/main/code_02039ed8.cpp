#include "main/code_02039ed8.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_020411d0.h"
#include "main/code_0203fcf4.h"

u16 UnkStruct_020346f0::func_02039ed8(Vec3 *b, int c) {
    mUnk_6bc = func_020414fc();
    func_020415bc();
    if (func_020411d0() < c * 2) {
        return func_0203fcf4();
    }
    return 43;
}
