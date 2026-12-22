#include "main/code_02017a88.h"
#include "main/code_02017adc.h"
#include "main/code_02017b34.h"
#include "main/code_02007bc4.h"
#include "main/code_0206549c.h"

#pragma thumb on

void Unk02017a30::AssignMemberIndices() {
    u32 i;
    s32 changed = 0;
    for (i = 0; i < mUnk_20; i++) {
        UnkStruct_02007bc4 *o = func_02017b74(this, i);
        if (o != 0) {
            if (i != o->vfunc_18c()) {
                o->vfunc_190(i);
                changed = 1;
            }
        }
    }
    if (changed != 0) {
        ClampStillFrames((Unk02017adc *) this);
    }
}
