#include "main/code_02017a88.h"
#include "main/code_02017adc.h"
#include "main/code_02017b34.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

void func_02017a88(Unk02017a30 *a) {
    u32 i;
    s32 f = 0;
    for (i = 0; i < a->mUnk_20; i++) {
        UnkStruct_02007bc4 *o = func_02017b74(a, i);
        if (o != 0) {
            if (i != o->vfunc_18c()) {
                o->vfunc_190(i);
                f = 1;
            }
        }
    }
    if (f != 0) {
        func_02017adc((Unk02017adc *) a);
    }
}
