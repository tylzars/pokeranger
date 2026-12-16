#include "main/code_02039ed8.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_020411d0.h"
#include "main/code_0203fcf4.h"

u16 func_02039ed8(UnkStruct_020346f0 *a, Vec3 *b, int c) {
    a->mUnk_6bc = func_020414fc(a);
    func_020415bc(a);
    if (func_020411d0(a) < c * 2) {
        return func_0203fcf4(a);
    }
    return 43;
}
